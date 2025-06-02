use anyhow::{Result, Context};

#[derive(Debug, Default)]
pub struct Inventory {
    pub food: u32,
    pub linemate: u32,
    pub deraumere: u32,
    pub sibur: u32,
    pub mendiane: u32,
    pub phiras: u32,
    pub thystame: u32,
}

impl Inventory {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn parse(response: &str) -> Result<Self> {
        let mut inventory = Self::new();

        // Remove brackets if present
        let response = response.trim_start_matches('[').trim_end_matches(']');

        // Split by comma and parse each item
        for item in response.split(',') {
            let parts: Vec<&str> = item.trim().split_whitespace().collect();
            if parts.len() != 2 {
                continue;
            }

            let count = parts[1].parse::<u32>()
                .context(format!("Failed to parse count for {}", parts[0]))?;

            match parts[0] {
                "food" => inventory.food = count,
                "linemate" => inventory.linemate = count,
                "deraumere" => inventory.deraumere = count,
                "sibur" => inventory.sibur = count,
                "mendiane" => inventory.mendiane = count,
                "phiras" => inventory.phiras = count,
                "thystame" => inventory.thystame = count,
                _ => println!("Unknown resource: {}", parts[0]),
            }
        }

        Ok(inventory)
    }
}