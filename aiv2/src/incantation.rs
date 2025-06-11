use crate::inventory::Inventory;
use crate::{commands, GameState};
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

pub fn enough_player_to_level_up(level: u32, current_players: u32) -> bool {
    if let Some(requirements) = get_requirements_for_level(level) {
        if current_players <= requirements.players {
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

pub async fn can_level_up(_stream: &mut TcpStream, inventory: &Inventory, level: u32) -> Result<bool> {
    if let Some(requirements) = get_requirements_for_level(level) {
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


pub async fn drop_required_stones(stream: &mut TcpStream, level: u32, game_state: &mut GameState) -> Result<()> {
    if let Some(requirements) = get_requirements_for_level(level) {
        // Drop linemate
        for _ in 0..requirements.linemate {
            if game_state.inventory.linemate > 0 {
                commands::set(stream, "linemate", game_state).await?;
            }
        }
        // Drop deraumere
        for _ in 0..requirements.deraumere {
            if game_state.inventory.deraumere > 0 {
                commands::set(stream, "deraumere", game_state).await?;
            }
        }
        // Drop sibur
        for _ in 0..requirements.sibur {
            if game_state.inventory.sibur > 0 {
                commands::set(stream, "sibur", game_state).await?;
            }
        }
        // Drop mendiane
        for _ in 0..requirements.mendiane {
            if game_state.inventory.mendiane > 0 {
                commands::set(stream, "mendiane", game_state).await?;
            }
        }
        // Drop phiras
        for _ in 0..requirements.phiras {
            if game_state.inventory.phiras > 0 {
                commands::set(stream, "phiras", game_state).await?;
            }
        }
        // Drop thystame
        for _ in 0..requirements.thystame {
            if game_state.inventory.thystame > 0 {
                commands::set(stream, "thystame", game_state).await?;
            }
        }
    }
    Ok(())
}