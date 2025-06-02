use crate::inventory::Inventory;
use crate::commands;
use tokio::net::TcpStream;
use anyhow::Result;

#[derive(Debug)]
pub struct LevelRequirement {
    pub players: u32,
    pub linemate: u32,
    pub deraumere: u32,
    pub sibur: u32,
    pub mendiane: u32,
    pub phiras: u32,
    pub thystame: u32,
}

impl LevelRequirement {
    pub fn new(players: u32, linemate: u32, deraumere: u32, sibur: u32, mendiane: u32, phiras: u32, thystame: u32) -> Self {
        Self {
            players,
            linemate,
            deraumere,
            sibur,
            mendiane,
            phiras,
            thystame,
        }
    }
}

pub fn get_requirements_for_level(level: u32) -> Option<LevelRequirement> {
    match level {
        1 => Some(LevelRequirement::new(1, 1, 1, 0, 0, 0, 0)),
        2 => Some(LevelRequirement::new(2, 1, 1, 1, 0, 0, 0)),
        3 => Some(LevelRequirement::new(2, 2, 0, 1, 0, 2, 0)),
        4 => Some(LevelRequirement::new(4, 1, 1, 2, 0, 1, 0)),
        5 => Some(LevelRequirement::new(4, 1, 2, 1, 3, 0, 0)),
        6 => Some(LevelRequirement::new(6, 1, 2, 3, 0, 1, 0)),
        7 => Some(LevelRequirement::new(6, 2, 2, 2, 2, 2, 1)),
        _ => None,
    }
}

pub fn missing_players(level: u32, current_players: u32) -> bool {
    if let Some(requirements) = get_requirements_for_level(level) {
        current_players < requirements.players
    } else {
        false
    }
}

pub fn should_fork(inventory: &Inventory, level: u32, current_players: u32) -> bool {
    missing_players(level, current_players) && inventory.food >= 10
}

pub async fn can_level_up(stream: &mut TcpStream, inventory: &Inventory, level: u32, current_players: u32) -> Result<bool> {
    if let Some(requirements) = get_requirements_for_level(level) {
        if current_players < requirements.players {
            // Fork if we need more players
            commands::fork(stream).await?;
            return Ok(false);
        }
        Ok(inventory.linemate >= requirements.linemate &&
            inventory.deraumere >= requirements.deraumere &&
            inventory.sibur >= requirements.sibur &&
            inventory.mendiane >= requirements.mendiane &&
            inventory.phiras >= requirements.phiras &&
            inventory.thystame >= requirements.thystame)
    } else {
        Ok(false)
    }
}

pub fn get_missing_resources(inventory: &Inventory, level: u32) -> Vec<(&'static str, u32)> {
    let mut missing = Vec::new();

    if let Some(requirements) = get_requirements_for_level(level) {
        if inventory.linemate < requirements.linemate {
            missing.push(("linemate", requirements.linemate - inventory.linemate));
        }
        if inventory.deraumere < requirements.deraumere {
            missing.push(("deraumere", requirements.deraumere - inventory.deraumere));
        }
        if inventory.sibur < requirements.sibur {
            missing.push(("sibur", requirements.sibur - inventory.sibur));
        }
        if inventory.mendiane < requirements.mendiane {
            missing.push(("mendiane", requirements.mendiane - inventory.mendiane));
        }
        if inventory.phiras < requirements.phiras {
            missing.push(("phiras", requirements.phiras - inventory.phiras));
        }
        if inventory.thystame < requirements.thystame {
            missing.push(("thystame", requirements.thystame - inventory.thystame));
        }
    }

    missing
}

pub async fn drop_required_stones(stream: &mut TcpStream, inventory: &Inventory, level: u32) -> Result<()> {
    if let Some(requirements) = get_requirements_for_level(level) {
        // Drop linemate
        for _ in 0..requirements.linemate {
            if inventory.linemate > 0 {
                commands::set(stream, "linemate").await?;
            }
        }
        // Drop deraumere
        for _ in 0..requirements.deraumere {
            if inventory.deraumere > 0 {
                commands::set(stream, "deraumere").await?;
            }
        }
        // Drop sibur
        for _ in 0..requirements.sibur {
            if inventory.sibur > 0 {
                commands::set(stream, "sibur").await?;
            }
        }
        // Drop mendiane
        for _ in 0..requirements.mendiane {
            if inventory.mendiane > 0 {
                commands::set(stream, "mendiane").await?;
            }
        }
        // Drop phiras
        for _ in 0..requirements.phiras {
            if inventory.phiras > 0 {
                commands::set(stream, "phiras").await?;
            }
        }
        // Drop thystame
        for _ in 0..requirements.thystame {
            if inventory.thystame > 0 {
                commands::set(stream, "thystame").await?;
            }
        }
    }
    Ok(())
}