//! Movement and pathfinding module for the Zappy AI
//! Handles all movement-related functionality, including:
//! - Position tracking
//! - Pathfinding using A* algorithm
//! - World wrapping
//! - Distance calculations
//! - Systematic grid search pattern

use std::collections::{BinaryHeap, HashMap, HashSet};

/// Represents a position in the game world
/// Uses x,y coordinates with wrapping at world boundaries
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
pub struct Position {
    /// X coordinate in the world
    pub x: i32,
    /// Y coordinate in the world
    pub y: i32,
}

/// Node in the pathfinding algorithm
/// Contains position and cost information for A* pathfinding
#[derive(Debug, Clone)]
struct PathNode {
    /// Current position in the world
    pos: Position,
    /// Cost from start to current position
    g_cost: f32,  // Cost from start to current
    /// Estimated cost from current to goal position
    h_cost: f32,  // Estimated cost from current to goal
}

impl PathNode {
    /// Calculates the total cost (f = g + h) for A* pathfinding
    fn f_cost(&self) -> f32 {
        self.g_cost + self.h_cost
    }
}

/// Implementation of ordering for PathNode
/// Used by BinaryHeap to prioritize nodes with lower f_cost
impl std::cmp::Ord for PathNode {
    fn cmp(&self, other: &Self) -> std::cmp::Ordering {
        other.f_cost().partial_cmp(&self.f_cost()).unwrap()
    }
}

impl std::cmp::PartialOrd for PathNode {
    fn partial_cmp(&self, other: &Self) -> Option<std::cmp::Ordering> {
        Some(self.cmp(other))
    }
}

impl std::cmp::Eq for PathNode {}

impl std::cmp::PartialEq for PathNode {
    fn eq(&self, other: &Self) -> bool {
        self.pos == other.pos
    }
}

/// Manages movement and pathfinding in the game world
/// Handles position calculations and path finding
pub struct MovementManager {
    /// Dimensions of the game world (width, height)
    pub world_size: (i32, i32),
    /// Current search position in the grid pattern
    search_position: Position,
}

impl MovementManager {
    /// Creates a new MovementManager with the given world size
    pub fn new(world_size: (i32, i32)) -> Self {
        Self {
            world_size,
            search_position: Position { x: 0, y: 0 },
        }
    }

    /// Returns the current world size
    pub fn get_world_size(&self) -> (i32, i32) {
        self.world_size
    }

    /// Gets all valid neighboring positions from a given position
    /// Handles world wrapping at boundaries
    pub fn get_neighbors(&self, pos: Position) -> Vec<Position> {
        let mut neighbors = Vec::new();
        let directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]; // N, E, S, W

        for (dx, dy) in directions.iter() {
            let new_x = (pos.x + dx).rem_euclid(self.world_size.0);
            let new_y = (pos.y + dy).rem_euclid(self.world_size.1);
            neighbors.push(Position { x: new_x, y: new_y });
        }

        neighbors
    }

    /// Calculates the heuristic distance between two positions
    /// Uses Manhattan distance with world wrapping
    pub fn heuristic(&self, a: Position, b: Position) -> f32 {
        let dx = (a.x - b.x).abs();
        let dy = (a.y - b.y).abs();
        let dx_wrapped = dx.min(self.world_size.0 - dx);
        let dy_wrapped = dy.min(self.world_size.1 - dy);
        (dx_wrapped + dy_wrapped) as f32
    }

    /// Finds a path from start to goal using A* pathfinding
    /// Returns None if no path exists
    pub fn find_path(&self, start: Position, goal: Position) -> Option<Vec<Position>> {
        let mut open_set = BinaryHeap::new();
        let mut closed_set = HashSet::new();
        let mut came_from = HashMap::new();
        let mut g_score = HashMap::new();
        let mut f_score = HashMap::new();

        // Initialize start node
        let start_node = PathNode {
            pos: start,
            g_cost: 0.0,
            h_cost: self.heuristic(start, goal),
        };

        open_set.push(start_node);
        g_score.insert(start, 0.0);
        f_score.insert(start, self.heuristic(start, goal));

        // Main A* loop
        while let Some(current) = open_set.pop() {
            if current.pos == goal {
                // Reconstruct path
                let mut path = Vec::new();
                let mut current_pos = current.pos;
                while let Some(pos) = came_from.get(&current_pos) {
                    path.push(*pos);
                    current_pos = *pos;
                }
                path.reverse();
                path.push(goal);
                return Some(path);
            }

            closed_set.insert(current.pos);

            // Check all neighbors
            for neighbor in self.get_neighbors(current.pos) {
                if closed_set.contains(&neighbor) {
                    continue;
                }

                let tentative_g_score = g_score[&current.pos] + 1.0;

                if !g_score.contains_key(&neighbor) || tentative_g_score < g_score[&neighbor] {
                    came_from.insert(neighbor, current.pos);
                    g_score.insert(neighbor, tentative_g_score);
                    let f = tentative_g_score + self.heuristic(neighbor, goal);
                    f_score.insert(neighbor, f);

                    let neighbor_node = PathNode {
                        pos: neighbor,
                        g_cost: tentative_g_score,
                        h_cost: self.heuristic(neighbor, goal),
                    };

                    open_set.push(neighbor_node);
                }
            }
        }

        None
    }

    /// Converts a tile index to a position in the world
    /// Handles the spiral pattern of tile indices
    pub fn get_tile_position(&self, tile_index: usize) -> Position {
        let mut x = 0;
        let mut y = 0;
        let mut remaining = tile_index;
        let mut ring = 0;

        // Calculate position based on spiral pattern
        while remaining > 0 {
            ring += 1;
            let ring_size = 8 * ring;
            if remaining >= ring_size {
                remaining -= ring_size;
                x += 1;
                y += 1;
            } else {
                let side = remaining / (2 * ring);
                let offset = remaining % (2 * ring);
                match side {
                    0 => { x += offset; y -= ring; }
                    1 => { x += ring; y += offset - ring; }
                    2 => { x += ring - offset; y += ring; }
                    _ => { x -= ring; y += ring - offset; }
                }
                remaining = 0;
            }
        }

        // Apply world wrapping
        Position {
            x: ((x as i32 % self.world_size.0) + self.world_size.0) % self.world_size.0,
            y: ((y as i32 % self.world_size.1) + self.world_size.1) % self.world_size.1,
        }
    }

    /// Calculates the distance of a tile from the center of the world
    /// Used for prioritizing closer resources
    pub fn get_tile_distance(&self, tile_index: usize) -> i32 {
        let pos = self.get_tile_position(tile_index);
        let center = Position { x: 0, y: 0 };
        let dx = (pos.x - center.x).abs();
        let dy = (pos.y - center.y).abs();
        let dx_wrapped = dx.min(self.world_size.0 - dx);
        let dy_wrapped = dy.min(self.world_size.1 - dy);
        dx_wrapped + dy_wrapped
    }

    /// Gets the next position in the systematic search pattern
    /// Returns the next position and whether a turn is needed
    pub fn get_next_search_position(&mut self) -> (Position, bool) {
        let current_pos = self.search_position;
        let mut needs_turn = false;

        // Move horizontally first
        if current_pos.x < self.world_size.0 - 1 {
            self.search_position.x += 1;
        } else {
            // If we've reached the end of the row, move to the next row
            self.search_position.x = 0;
            self.search_position.y = (self.search_position.y + 1) % self.world_size.1;
            needs_turn = true;
        }

        // Update the current search position
        self.search_position = Position {
            x: self.search_position.x,
            y: self.search_position.y,
        };

        (self.search_position, needs_turn)
    }

    /// Resets the search pattern to start from the beginning
    pub fn reset_search(&mut self) {
        self.search_position = Position { x: 0, y: 0 };
    }
}