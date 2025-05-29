//! Strategy and decision making module for the Zappy AI
//! Handles all strategic decisions, including:
//! - Role assignment
//! - Resource prioritization
//! - Level up requirements
//! - Team coordination

/// Defines the possible roles for an AI player
/// Each role has different priorities and behaviors
#[derive(Debug, PartialEq)]
pub enum PlayerRole {
    /// Focuses on gathering food and basic resources
    /// Prioritizes survival and basic resource collection
    Gatherer,
    /// Focuses on collecting rare resources
    /// Prioritizes items needed for leveling up
    Collector,
    /// Focuses on exploration and information sharing
    /// Prioritizes discovering and sharing resource locations
    Scout,
}

/// Represents the player's inventory
/// Tracks quantities of all possible resources
#[derive(Debug, Default)]
pub struct Inventory {
    /// Amount of food (for survival)
    pub food: u32,
    /// Amount of linemate (for leveling)
    pub linemate: u32,
    /// Amount of deraumere (for leveling)
    pub deraumere: u32,
    /// Amount of sibur (for leveling)
    pub sibur: u32,
    /// Amount of mendiane (for leveling)
    pub mendiane: u32,
    /// Amount of phiras (for leveling)
    pub phiras: u32,
    /// Amount of thystame (for leveling)
    pub thystame: u32,
}

/// Manages the AI's strategy and decision making
/// Handles role assignment, resource prioritization, and level up planning
pub struct StrategyManager {
    /// Current role of the AI player
    role: PlayerRole,
    /// Recently discovered resource locations
    last_resource_locations: Vec<(i32, i32, String)>,
    /// Recently discovered food locations
    last_food_locations: Vec<(i32, i32)>,
    /// Player's inventory
    inventory: Inventory,
    /// Number of ticks since last food decay
    ticks_since_last_decay: u32,
    /// Time units used by each action
    action_ticks: u32,
}

impl StrategyManager {
    /// Creates a new StrategyManager with default values
    pub fn new() -> Self {
        Self {
            role: PlayerRole::Gatherer,
            last_resource_locations: Vec::new(),
            last_food_locations: Vec::new(),
            inventory: Inventory::default(),
            ticks_since_last_decay: 0,
            action_ticks: 0,
        }
    }

    /// Updates the tick counter and handles food decay
    /// Returns true if food was decayed
    pub fn update_tick(&mut self, action: &str) -> bool {
        // Add time units based on action
        let action_ticks = match action {
            "Forward" | "Right" | "Left" | "Take" | "Set" | "Broadcast" | "Eject" | "Look" => 7,
            "Inventory" => 1,
            "Incantation" => 300,
            "Fork" => 42,
            _ => 0,
        };

        // Add the action ticks to our total
        self.action_ticks += action_ticks;

        // Check if we've accumulated enough ticks for food decay
        let mut food_decayed = false;
        while self.action_ticks >= 126 {
            self.action_ticks -= 126;
            if self.inventory.food > 0 {
                self.inventory.food = self.inventory.food.saturating_sub(1);
                food_decayed = true;
            }
        }
        food_decayed
    }

    /// Gets the current food level
    pub fn get_food_level(&self) -> u32 {
        self.inventory.food
    }

    /// Gets the ticks until next food decay
    pub fn get_ticks_until_decay(&self) -> u32 {
        126 - self.ticks_since_last_decay
    }

    /// Gets the accumulated action ticks
    pub fn get_action_ticks(&self) -> u32 {
        self.action_ticks
    }

    /// Adjusts the player's role based on current inventory and team size
    /// Makes strategic decisions about role assignment
    pub fn adjust_role(&mut self, inventory: &Inventory, team_size: i32) {
        // Adjust role based on inventory and team size
        if inventory.food < 5 {
            self.role = PlayerRole::Gatherer;
        } else if team_size < 3 {
            self.role = PlayerRole::Scout;
        } else if inventory.linemate > 0 || inventory.deraumere > 0 {
            self.role = PlayerRole::Collector;
        }
    }

    /// Calculates a score for a resource based on its type and distance
    /// Used for prioritizing which resources to collect
    pub fn calculate_resource_score(&self, resource: &str, distance: i32) -> f32 {
        // Base value for each resource type
        let base_value = match resource {
            "food" => 1.0,
            "linemate" => 2.0,
            "deraumere" => 1.5,
            "sibur" => 1.5,
            "mendiane" => 1.5,
            "phiras" => 2.0,
            "thystame" => 3.0,
            _ => 0.0,
        };

        // Adjust score based on current role
        let role_multiplier = match self.role {
            PlayerRole::Gatherer => if resource == "food" { 2.0 } else { 0.5 },
            PlayerRole::Collector => if resource != "food" { 2.0 } else { 0.5 },
            PlayerRole::Scout => 1.0,
        };

        base_value * role_multiplier / (distance as f32 + 1.0)
    }

    /// Finds the best target resource from the visible tiles
    /// Uses scoring system to prioritize resources
    pub fn find_best_target(&self, tiles: &[String], distance_fn: impl Fn(usize) -> i32) -> Option<(i32, String, i32)> {
        let mut best_target: Option<(i32, String, i32)> = None;
        let mut best_score = i32::MIN;

        // Always check for food if we have less than 20
        if self.inventory.food < 20 {
            for (i, tile) in tiles.iter().enumerate() {
                if tile.contains("food") {
                    let count = tile.matches("food").count() as i32;
                    let distance = distance_fn(i);
                    // Prioritize food more when food is low
                    let food_priority = if self.inventory.food < 10 { 20 } else { 10 };
                    let score = count * food_priority - distance;
                    if score > best_score {
                        best_score = score;
                        best_target = Some((distance, "food".to_string(), count));
                    }
                }
            }
            // If we have less than 10 food, ONLY look for food and skip all other checks
            if self.inventory.food < 10 {
                return best_target;
            }
        }

        // Only check for other resources if we have enough food
        if self.inventory.food >= 10 {
            for (i, tile) in tiles.iter().enumerate() {
                let distance = distance_fn(i);
                for resource in ["linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"].iter() {
                    if tile.contains(resource) {
                        let count = tile.matches(resource).count() as i32;
                        let required = self.get_required_resources(resource);
                        let current = self.get_current_resources(resource);
                        if current < required {
                            let score = count * 5 - distance;
                            if score > best_score {
                                best_score = score;
                                best_target = Some((distance, resource.to_string(), count));
                            }
                        }
                    }
                }
            }
        }

        best_target
    }

    /// Returns the resource requirements for a given level
    /// Used for planning level up strategies
    pub fn get_level_requirements(&self, level: u8) -> Vec<(String, u32)> {
        match level {
            1 => vec![("linemate".to_string(), 1), ("deraumere".to_string(), 0), ("sibur".to_string(), 0), ("mendiane".to_string(), 0), ("phiras".to_string(), 0), ("thystame".to_string(), 0)],
            2 => vec![("linemate".to_string(), 1), ("deraumere".to_string(), 1), ("sibur".to_string(), 1), ("mendiane".to_string(), 0), ("phiras".to_string(), 0), ("thystame".to_string(), 0)],
            3 => vec![("linemate".to_string(), 2), ("deraumere".to_string(), 0), ("sibur".to_string(), 1), ("mendiane".to_string(), 0), ("phiras".to_string(), 2), ("thystame".to_string(), 0)],
            4 => vec![("linemate".to_string(), 1), ("deraumere".to_string(), 1), ("sibur".to_string(), 2), ("mendiane".to_string(), 0), ("phiras".to_string(), 1), ("thystame".to_string(), 0)],
            5 => vec![("linemate".to_string(), 1), ("deraumere".to_string(), 2), ("sibur".to_string(), 1), ("mendiane".to_string(), 3), ("phiras".to_string(), 0), ("thystame".to_string(), 0)],
            6 => vec![("linemate".to_string(), 1), ("deraumere".to_string(), 2), ("sibur".to_string(), 3), ("mendiane".to_string(), 0), ("phiras".to_string(), 1), ("thystame".to_string(), 0)],
            7 => vec![("linemate".to_string(), 2), ("deraumere".to_string(), 2), ("sibur".to_string(), 2), ("mendiane".to_string(), 2), ("phiras".to_string(), 2), ("thystame".to_string(), 1)],
            _ => vec![],
        }
    }

    /// Checks if the player can level up based on current inventory
    /// Compares inventory against level requirements
    pub fn can_level_up(&self, inventory: &Inventory, level: u8) -> bool {
        let requirements = self.get_level_requirements(level);
        requirements.iter().all(|(resource, amount)| {
            match resource.as_str() {
                "linemate" => inventory.linemate >= *amount,
                "deraumere" => inventory.deraumere >= *amount,
                "sibur" => inventory.sibur >= *amount,
                "mendiane" => inventory.mendiane >= *amount,
                "phiras" => inventory.phiras >= *amount,
                "thystame" => inventory.thystame >= *amount,
                _ => false,
            }
        })
    }

    /// Shares a resource location with the team
    /// Used for team coordination
    pub fn share_resource_location(&mut self, x: i32, y: i32, resource: &str) {
        self.last_resource_locations.push((x, y, resource.to_string()));
        if resource == "food" {
            self.last_food_locations.push((x, y));
        }
    }

    pub fn share_food_location(&mut self, x: i32, y: i32) {
        self.last_food_locations.push((x, y));
    }

    /// Gets the required amount of a resource for the current level
    fn get_required_resources(&self, resource: &str) -> u32 {
        let requirements = self.get_level_requirements(1); // For now, always check level 1 requirements
        requirements.iter()
            .find(|(r, _)| r == resource)
            .map(|(_, amount)| *amount)
            .unwrap_or(0)
    }

    /// Gets the current amount of a resource in the inventory
    fn get_current_resources(&self, resource: &str) -> u32 {
        match resource {
            "linemate" => self.inventory.linemate,
            "deraumere" => self.inventory.deraumere,
            "sibur" => self.inventory.sibur,
            "mendiane" => self.inventory.mendiane,
            "phiras" => self.inventory.phiras,
            "thystame" => self.inventory.thystame,
            _ => 0,
        }
    }

    /// Updates the inventory with new values
    pub fn update_inventory(&mut self, inventory: Inventory) {
        self.inventory = inventory;
    }

    /// Resets the inventory to default values
    pub fn reset_inventory(&mut self) {
        self.inventory = Inventory::default();
    }

    /// Increments a specific resource in the inventory
    pub fn increment_resource(&mut self, resource: &str) {
        match resource {
            "food" => self.inventory.food += 1,
            "linemate" => self.inventory.linemate += 1,
            "deraumere" => self.inventory.deraumere += 1,
            "sibur" => self.inventory.sibur += 1,
            "mendiane" => self.inventory.mendiane += 1,
            "phiras" => self.inventory.phiras += 1,
            "thystame" => self.inventory.thystame += 1,
            _ => {}
        }
    }

    /// Sets a specific resource count in the inventory
    pub fn set_resource(&mut self, resource: &str, count: u32) {
        match resource {
            "food" => self.inventory.food = count,
            "linemate" => self.inventory.linemate = count,
            "deraumere" => self.inventory.deraumere = count,
            "sibur" => self.inventory.sibur = count,
            "mendiane" => self.inventory.mendiane = count,
            "phiras" => self.inventory.phiras = count,
            "thystame" => self.inventory.thystame = count,
            _ => {}
        }
    }

    /// Checks if a rock is required for the current level
    pub fn is_rock_required(&self, resource: &str, level: u8) -> bool {
        match resource {
            "linemate" => level == 1 || level == 2 || level == 3 || level == 4 || level == 5 || level == 6 || level == 7,
            "deraumere" => level == 2 || level == 3 || level == 4 || level == 5 || level == 6 || level == 7,
            "sibur" => level == 2 || level == 3 || level == 4 || level == 5 || level == 6 || level == 7,
            "mendiane" => level == 3 || level == 4 || level == 5 || level == 6 || level == 7,
            "phiras" => level == 4 || level == 5 || level == 6 || level == 7,
            "thystame" => level == 6 || level == 7,
            _ => false,
        }
    }

    /// Returns the number of players required for the current level
    pub fn get_required_players(&self, level: u8) -> usize {
        match level {
            1 => 1,
            2 => 2,
            3 => 2,
            4 => 4,
            5 => 4,
            6 => 6,
            7 => 6,
            8 => 6,
            _ => 1,
        }
    }
}