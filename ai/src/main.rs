//! Main entry point for the Zappy AI client
//! This file contains the core AI logic and coordinates all components:
//! - Network communication with the server
//! - Movement and pathfinding
//! - Strategy and decision making
//! - Logging and state tracking

use anyhow::Result;
use clap::Parser;
use log::info;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::time::Duration;
use tokio::time::sleep;

use zappy_ai::{
    networking::NetworkManager,
    movement::{MovementManager, Position},
    logger::Logger,
    strategy::{StrategyManager, Inventory},
};

/// Command line arguments for the AI
/// These are parsed from the command line when starting the AI
#[derive(Parser, Debug)]
#[command(author, version, about, long_about = None)]
struct Args {
    /// Port number to connect to the server
    #[arg(short, long, default_value = "4242")]
    port: u16,

    /// Host address of the server
    #[arg(short, long, default_value = "localhost")]
    host: String,

    /// Team name to join
    #[arg(short, long, default_value = "Team1")]
    name: String,
}

/// Global counter to track the number of active AI instances
/// Used for team coordination and role assignment
static ACTIVE_INSTANCES: AtomicUsize = AtomicUsize::new(0);

/// Main AI structure that coordinates all components
/// This is the central structure that manages the AI's behavior
pub struct ZappyAI {
    /// Handles network communication with the server
    network: NetworkManager,
    /// Manages movement and pathfinding
    movement: MovementManager,
    /// Handles logging of AI actions and state
    logger: Logger,
    /// Manages strategy and decision making
    strategy: StrategyManager,
    /// Current state of the AI player
    player: Player,
}

/// Represents the current state of the AI player
/// Tracks the player's level, inventory, position, and direction
#[derive(Debug)]
struct Player {
    /// Current level of the player
    level: u8,
    /// Current inventory of resources
    inventory: Inventory,
    /// Current position in the world
    position: Position,
    /// Current facing direction
    direction: Direction,
}

/// Represents the four possible directions the AI can face
/// Used for movement and orientation calculations
#[derive(Debug, PartialEq)]
enum Direction {
    North,
    East,
    South,
    West,
}

impl Direction {
    /// Returns the direction after turning left
    /// Used for navigation and path following
    fn turn_left(&self) -> Self {
        match self {
            Direction::North => Direction::West,
            Direction::West => Direction::South,
            Direction::South => Direction::East,
            Direction::East => Direction::North,
        }
    }

    /// Returns the direction after turning right
    /// Used for navigation and path following
    fn turn_right(&self) -> Self {
        match self {
            Direction::North => Direction::East,
            Direction::East => Direction::South,
            Direction::South => Direction::West,
            Direction::West => Direction::North,
        }
    }
}

impl ZappyAI {
    /// Creates a new AI instance with the given connection parameters
    /// Initializes all components and establishes connection to the server
    pub async fn new(host: &str, port: u16, team_name: &str) -> Result<Self> {
        // Create log file with timestamp
        let log_file = format!("logs/ai_{}_{}.log", team_name, chrono::Local::now().timestamp());
        std::fs::create_dir_all("logs")?;

        // Initialize all components
        let network = NetworkManager::new(host, port, team_name, &log_file).await?;
        let movement = MovementManager::new(network.world_size);
        let logger = Logger::new()?;
        let strategy = StrategyManager::new();
        let player = Player {
            level: 1,
            inventory: Inventory::default(),
            position: Position { x: 0, y: 0 },
            direction: Direction::North,
        };

        Ok(Self {
            network,
            movement,
            logger,
            strategy,
            player,
        })
    }

    /// Looks around the current position and returns the visible tiles
    /// Used to gather information about nearby resources and players
    async fn look(&mut self) -> Result<Vec<String>> {
        let response = self.network.send_command("Look\n").await?;
        if self.strategy.update_tick("Look") {
            self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
        }
        
        // Log the raw response for debugging
        self.logger.log_debug(&format!("Raw look response: {}", response))?;
        self.logger.log_recv(&format!("Look response: {}", response))?;
        
        // Handle empty responses or "ok" responses (which are from Forward commands)
        if response.trim().is_empty() || response.trim() == "ok" {
            return Ok(vec![]);
        }

        // Parse the response into tiles
        // Remove the outer brackets and split by comma
        let tiles: Vec<String> = response
            .trim_matches(|c| c == '[' || c == ']')
            .split(',')
            .map(|s| s.trim().to_string())
            .collect();
            
        Ok(tiles)
    }

    /// Updates the player's inventory with current items
    /// Called only after spawn, incantations, and fork
    async fn inventory(&mut self) -> Result<()> {
        let response = self.network.send_command("Inventory\n").await?;
        if self.strategy.update_tick("Inventory") {
            self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
        }
        self.logger.log_debug(&format!("Raw inventory response: {}", response))?;

        // Check if this is a level up response
        if response.contains("Current level:") {
            self.logger.log_info(&format!("Level up response received: {}", response))?;
            // After level up, immediately look for food
            let tiles = self.look().await?;
            if let Some((_, resource, _)) = self.strategy.find_best_target(&tiles, |i| i as i32) {
                if resource == "food" {
                    self.take_object(&resource).await?;
                    self.logger.log_send(&format!("Take {}", resource))?;
                    self.logger.log_info(&format!("Collected food after level up"))?;
                    self.player.inventory.food += 1;
                    self.strategy.increment_resource("food");
                }
            }
            return Ok(());
        }

        // Check if we're dead
        if response.contains("dead") {
            self.logger.log_info("Player died, resetting inventory")?;
            self.player.inventory = Inventory::default();
            self.strategy.reset_inventory();
            return Ok(());
        }

        let items: Vec<&str> = response
            .trim_matches(|c| c == '[' || c == ']')
            .split(',')
            .map(|s| s.trim())
            .collect();

        for item in items {
            let parts: Vec<&str> = item.split_whitespace().collect();
            if parts.len() == 2 {
                if let Ok(count) = parts[1].parse::<u32>() {
                    match parts[0] {
                        "food" => {
                            self.player.inventory.food = count;
                            self.strategy.set_resource("food", count);
                        }
                        "linemate" => {
                            self.player.inventory.linemate = count;
                            self.strategy.set_resource("linemate", count);
                        }
                        "deraumere" => {
                            self.player.inventory.deraumere = count;
                            self.strategy.set_resource("deraumere", count);
                        }
                        "sibur" => {
                            self.player.inventory.sibur = count;
                            self.strategy.set_resource("sibur", count);
                        }
                        "mendiane" => {
                            self.player.inventory.mendiane = count;
                            self.strategy.set_resource("mendiane", count);
                        }
                        "phiras" => {
                            self.player.inventory.phiras = count;
                            self.strategy.set_resource("phiras", count);
                        }
                        "thystame" => {
                            self.player.inventory.thystame = count;
                            self.strategy.set_resource("thystame", count);
                        }
                        _ => {}
                    }
                }
            }
        }
        self.logger.log_debug(&format!("Updated inventory: {:?}", self.player.inventory))?;
        Ok(())
    }

    /// Moves the player forward in their current direction
    /// Updates position and handles world wrapping
    async fn forward(&mut self) -> Result<()> {
        self.network.send_command("Forward\n").await?;
        // Only update position based on current direction
        match self.player.direction {
            Direction::North => {
                self.player.position.y = (self.player.position.y + 1).rem_euclid(self.movement.world_size.1);
            }
            Direction::South => {
                self.player.position.y = (self.player.position.y - 1).rem_euclid(self.movement.world_size.1);
            }
            Direction::East => {
                self.player.position.x = (self.player.position.x + 1).rem_euclid(self.movement.world_size.0);
            }
            Direction::West => {
                self.player.position.x = (self.player.position.x - 1).rem_euclid(self.movement.world_size.0);
            }
        }
        Ok(())
    }

    /// Turns the player left
    /// Updates direction and sends command to server
    async fn turn_left(&mut self) -> Result<()> {
        self.network.send_command("Left\n").await?;
        self.player.direction = self.player.direction.turn_left();
        Ok(())
    }

    /// Turns the player right
    /// Updates direction and sends command to server
    async fn turn_right(&mut self) -> Result<()> {
        self.network.send_command("Right\n").await?;
        self.player.direction = self.player.direction.turn_right();
        Ok(())
    }

    /// Takes an object from the current tile
    /// Used for resource collection
    async fn take_object(&mut self, object: &str) -> Result<()> {
        self.network.send_command(&format!("Take {}\n", object)).await?;
        // Update local inventory
        match object {
            "food" => {
                self.player.inventory.food += 1;
                self.strategy.increment_resource("food");
            }
            "linemate" => {
                self.player.inventory.linemate += 1;
                self.strategy.increment_resource("linemate");
            }
            "deraumere" => {
                self.player.inventory.deraumere += 1;
                self.strategy.increment_resource("deraumere");
            }
            "sibur" => {
                self.player.inventory.sibur += 1;
                self.strategy.increment_resource("sibur");
            }
            "mendiane" => {
                self.player.inventory.mendiane += 1;
                self.strategy.increment_resource("mendiane");
            }
            "phiras" => {
                self.player.inventory.phiras += 1;
                self.strategy.increment_resource("phiras");
            }
            "thystame" => {
                self.player.inventory.thystame += 1;
                self.strategy.increment_resource("thystame");
            }
            _ => {}
        }
        Ok(())
    }

    /// Performs an incantation to level up
    /// Called when requirements for next level are met
    async fn incantation(&mut self) -> Result<()> {
        // Check if we're in a safe position (no other players around)
        let tiles = self.look().await?;
        let empty = String::new();
        let current_tile = tiles.first().unwrap_or(&empty);
        if current_tile.contains("player") && current_tile.matches("player").count() > 1 {
            self.logger.log_info(&format!("Not safe to incant - other players nearby: {}", current_tile))?;
            return Ok(());
        }

        // Check if we have enough food (at least 10)
        if self.player.inventory.food < 10 {
            self.logger.log_info(&format!("Not enough food to incant (have: {}, need: 10)", self.player.inventory.food))?;
            return Ok(());
        }

        self.network.send_command("Incantation\n").await?;
        self.logger.log_info("Starting incantation")?;

        // Wait for the elevation response
        let response = self.network.send_command("Inventory\n").await?;
        if response.contains("Current level:") {
            // Parse the new level from the response
            if let Some(level_str) = response.split("Current level:").nth(1) {
                if let Ok(new_level) = level_str.trim().parse::<u8>() {
                    self.player.level = new_level;
                    self.logger.log_info(&format!("Successfully leveled up to {}", new_level))?;
                }
            }
        } else {
            self.logger.log_info("Incantation failed or was interrupted")?;
        }

        Ok(())
    }

    /// Broadcasts a message to all players
    /// Used for team communication and coordination
    async fn broadcast(&mut self, message: &str) -> Result<()> {
        self.network.send_command(&format!("Broadcast {}\n", message)).await?;
        Ok(())
    }

    /// Moves to the next row using a simple left-forward-right sequence
    async fn next_row(&mut self) -> Result<()> {
        // Turn left to face south
        self.turn_left().await?;
        self.logger.log_send("Left")?;
        sleep(Duration::from_millis(7)).await;

        // Move forward (south)
        self.forward().await?;
        self.logger.log_send("Forward")?;
        sleep(Duration::from_millis(7)).await;

        // Turn right to face east
        self.turn_right().await?;
        self.logger.log_send("Right")?;
        sleep(Duration::from_millis(7)).await;

        // Update position
        self.player.position.y = (self.player.position.y + 1) % self.movement.world_size.1;
        self.logger.log_debug(&format!("Moved to next row, position: {:?}", self.player.position))?;
        Ok(())
    }

    /// Main AI loop that handles decision making and actions
    /// This is the core loop that drives the AI's behavior
    pub async fn run(&mut self) -> Result<()> {
        self.logger.log_info("Starting AI main loop")?;

        // Get initial inventory after spawn
        self.inventory().await?;

        loop {
            // Update inventory state
            self.inventory().await?;
            if self.strategy.update_tick("Inventory") {
                self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
            }
            self.logger.log_info(&format!("Current inventory - Level: {}, Food: {}", 
                self.player.level, self.player.inventory.food))?;

            // Look around and gather information
            let tiles = self.look().await?;
            self.logger.log_debug(&format!("Looked around: {:?}", tiles))?;

            // Decision making based on visible resources
            let mut took_action = false;

            // First priority: Check for food if we need it
            if self.player.inventory.food < 10 {
                // Only check the first tile (current cell) for food
                if let Some(current_tile) = tiles.first() {
                    if current_tile.contains("food") {
                        self.take_object("food").await?;
                        self.logger.log_send("Take food")?;
                        self.logger.log_info("Collected food")?;
                        if self.strategy.update_tick("Take") {
                            self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
                        }
                        took_action = true;
                    }
                }
            }

            // Second priority: Check for required rocks if we have enough food
            if !took_action && self.player.inventory.food >= 10 {
                if let Some((_, resource, _)) = self.strategy.find_best_target(&tiles, |i| i as i32) {
                    if self.strategy.is_rock_required(&resource, self.player.level) {
                        self.take_object(&resource).await?;
                        self.logger.log_send(&format!("Take {}", resource))?;
                        self.logger.log_info(&format!("Collected resource: {}", resource))?;
                        if self.strategy.update_tick("Take") {
                            self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
                        }
                        took_action = true;
                    }
                }
            }

            // If no useful resources found, move forward to explore
            if !took_action {
                self.forward().await?;
                self.logger.log_send("Forward")?;
                if self.strategy.update_tick("Forward") {
                    self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
                }
            }

            // Check for level up opportunity
            if self.player.inventory.food >= 10 && self.strategy.can_level_up(&self.player.inventory, self.player.level) {
                // Check if we have all required players
                let tiles = self.look().await?;
                let player_count = tiles.iter()
                    .filter(|tile| tile.contains("player"))
                    .count();

                if player_count >= self.strategy.get_required_players(self.player.level) {
                    self.logger.log_info("Starting incantation - all conditions met")?;
                    self.incantation().await?;
                    if self.strategy.update_tick("Incantation") {
                        self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
                    }
                } else {
                    self.logger.log_info("Not enough players for incantation, forking")?;
                    self.network.send_command("Fork\n").await?;
                    if self.strategy.update_tick("Fork") {
                        self.logger.log_info(&format!("Food decayed, current food: {}", self.strategy.get_food_level()))?;
                    }
                }
            }

            // Small delay between iterations
            sleep(Duration::from_millis(7)).await;
        }
    }
}

/// Main entry point that initializes and runs the AI
/// Handles command line arguments and starts the AI instance
#[tokio::main]
async fn main() -> Result<()> {
    // Initialize logging
    env_logger::init();

    // Parse command line arguments
    let args = Args::parse();
    let mut ai = ZappyAI::new(&args.host, args.port, &args.name).await?;

    // Update active instances counter
    ACTIVE_INSTANCES.fetch_add(1, Ordering::Relaxed);
    info!("Starting AI instance for team {}", args.name);

    // Run the AI
    ai.run().await?;
    
    // Clean up when done
    ACTIVE_INSTANCES.fetch_sub(1, Ordering::Relaxed);
    Ok(())
} 