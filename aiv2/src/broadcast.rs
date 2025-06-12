use std::u32;

use tokio::net::TcpStream;
use anyhow::Result;
use regex::Regex;
use tokio::io::{AsyncWriteExt, AsyncBufReadExt, BufReader};

use crate::Orientation;
use crate::commands::change_orientation;
use crate::GameState;
use crate::commands;

fn get_absolute_direction(player_orientation: Orientation, broadcast_direction: u8) -> u8 {
    let rotated = match player_orientation {
        Orientation::North => [0,1,2,3,4,5,6,7,8],
        Orientation::East  => [0,3,4,5,6,7,8,1,2],
        Orientation::South => [0,5,6,7,8,1,2,3,4],
        Orientation::West  => [0,7,8,1,2,3,4,5,6],
    };
    rotated[broadcast_direction as usize]
}

pub async fn go_to_broadcast_atomic(stream: &mut TcpStream, direction: u8, game_state: &mut GameState) -> Result<()> {    
    let was_busy = game_state.is_busy;
    game_state.is_busy = true;

    let real_direction = get_absolute_direction(game_state.orientation, direction);
    println!(
        "-------Going to direction {} (corrected to {})-------",
        direction, real_direction
    );
    
    match direction {
        0 => {
            println!("WTF: Direction 0 means the broadcast comes from the same tile - ignoring");
        },
        1 => send_command_atomic(stream, "Forward").await?,
        2 => { 
            send_command_atomic(stream, "Forward").await?; 
            send_command_atomic(stream, "Left").await?; 
            send_command_atomic(stream, "Forward").await?; 
        },
        3 => { 
            send_command_atomic(stream, "Left").await?; 
            send_command_atomic(stream, "Forward").await?; 
        },
        4 => { 
            send_command_atomic(stream, "Left").await?; 
            send_command_atomic(stream, "Forward").await?; 
            send_command_atomic(stream, "Left").await?; 
            send_command_atomic(stream, "Forward").await?; 
        },
        5 => { 
            send_command_atomic(stream, "Left").await?; 
            send_command_atomic(stream, "Left").await?; 
            send_command_atomic(stream, "Forward").await?; 
        },
        6 => { 
            send_command_atomic(stream, "Right").await?; 
            send_command_atomic(stream, "Forward").await?; 
            send_command_atomic(stream, "Right").await?; 
            send_command_atomic(stream, "Forward").await?; 
        },
        7 => { 
            send_command_atomic(stream, "Right").await?; 
            send_command_atomic(stream, "Forward").await?; 
        },
        8 => { 
            send_command_atomic(stream, "Forward").await?; 
            send_command_atomic(stream, "Right").await?; 
            send_command_atomic(stream, "Forward").await?;  
        },
        _ => {
            println!("Invalid direction {}", direction);
        }
    }
    
    game_state.is_busy = was_busy;
    Ok(())
}

async fn send_command_atomic(stream: &mut TcpStream, command: &str) -> Result<()> {
    stream.write_all(format!("{}\n", command).as_bytes()).await?;
    
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    
    if response.trim() != "ok" {
        println!("Warning: Expected 'ok' but got: {} (ignoring during broadcast movement)", response.trim());
    }
    
    Ok(())
}

pub async fn find_broadcast_simple(message: &str, game_state: &GameState) -> Option<(u8, bool)> {
    let re = Regex::new(r"message (\d+), \[BROADCAST\]:\s*(.*)").unwrap();

    if let Some(caps) = re.captures(message) {
        let direction = caps.get(1).unwrap().as_str().parse::<u8>().unwrap();
        let payload_str = caps.get(2).unwrap().as_str().to_string();

        println!("[BROADCAST] Direction: {}, Payload: {}", direction, payload_str);
        
        if direction == 0 {
            println!("Ignoring broadcast from same tile");
            return Some((direction, false));
        }
        
        if game_state.is_busy {
            println!("Ignoring broadcast - currently busy");
            return Some((direction, false));
        }
        
        match payload_str.as_str() {
            "level_2" => {
                if game_state.level == 2 {
                    println!("A player can go to level 3, and I'm level {}", game_state.level);
                    return Some((direction, true));
                }
            },
            "level_3" => {
                if game_state.level == 3 {
                    println!("A player can go to level 4, and I'm level {}", game_state.level);
                    return Some((direction, true));
                }
            },
            "level_4" => {
                if game_state.level == 4 {
                    println!("A player can go to level 5, and I'm level {}", game_state.level);
                    return Some((direction, true));
                }
            },
            "level_5" => {
                if game_state.level == 5 {
                    println!("A player can go to level 6, and I'm level {}", game_state.level);
                    return Some((direction, true));
                }
            },
            "level_6" => {
                if game_state.level == 6 {
                    println!("A player can go to level 7, and I'm level {}", game_state.level);
                    return Some((direction, true));
                }
            },
            "level_7" => {
                if game_state.level == 7 {
                    println!("A player can go to level 8, and I'm level {}", game_state.level);
                    return Some((direction, true));
                }
            },
            _ => {
                println!("Unknown broadcast payload: {}", payload_str);
                return None;
            }
        }
        return Some((direction, false));
    }
    None
}

pub async fn find_broadcast(stream: &mut TcpStream, message: &str, game_state: &mut GameState) -> bool {
    if let Some((direction, should_go)) = find_broadcast_simple(message, game_state).await {
        if should_go && !game_state.is_busy {
            println!("Going to broadcast direction {} immediately", direction);
            if let Err(e) = go_to_broadcast_atomic(stream, direction, game_state).await {
                println!("Error in go_to_broadcast_atomic: {}", e);
            }
        }
        true
    } else {
        false
    }
}

// pub async fn process_pending_broadcast(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
//     if let Some(direction) = game_state.pending_broadcast_action.take() {
//         if !game_state.is_busy {
//             println!("Processing pending broadcast action: direction {}", direction);
//             go_to_broadcast_atomic(stream, direction, game_state).await?;
//         } else {
//             // Remettre l'action en attente si on est toujours busy
//             game_state.pending_broadcast_action = Some(direction);
//         }
//     }
//     Ok(())
// }