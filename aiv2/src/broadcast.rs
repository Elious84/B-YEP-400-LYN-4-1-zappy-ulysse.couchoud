use std::thread::sleep;
use std::u32;

use clap::builder::FalseyValueParser;
use tokio::net::TcpStream;
use anyhow::Result;
use regex::Regex;
use tokio::io::{AsyncWriteExt, AsyncBufReadExt, BufReader};

use crate::GameState;
use crate::commands;

pub async fn go_to_broadcast_atomic(stream: &mut TcpStream, direction: u8, game_state: &mut GameState) -> Result<()> {
    let was_busy = game_state.is_busy;
    game_state.is_busy = true;

    game_state.following_broadcast.action = true;

    match direction {
        0 => {
            println!("Direction 0 - waiting for incantation");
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

pub async fn find_broadcast_simple(message: &str, game_state: &mut GameState) -> Option<(u8, bool)> {
    let re = Regex::new(r"message (\d+), \[BROADCAST\]:\s*(.*)").unwrap();

    if let Some(caps) = re.captures(message) {
        let direction = caps.get(1).unwrap().as_str().parse::<u8>().unwrap();
        let payload_str = caps.get(2).unwrap().as_str().to_string();

        println!("[BROADCAST] Direction: {}, Payload: {}", direction, payload_str);
        
        // Parse l'action_id depuis le payload
        let action_re = Regex::new(r"level_(\d+)\|action=(\d+)").unwrap();
        let incantation_re = Regex::new(r"incantation_done\|action=(\d+)").unwrap();
        
        let mut action_id: Option<u32> = None;
        let mut level: Option<u32> = None;
        let mut is_incantation_done = false;
        
        if let Some(action_caps) = action_re.captures(&payload_str) {
            level = Some(action_caps.get(1).unwrap().as_str().parse::<u32>().unwrap());
            action_id = Some(action_caps.get(2).unwrap().as_str().parse::<u32>().unwrap());
            println!("[BROADCAST] Level: {}, Action ID: {}", level.unwrap(), action_id.unwrap());
        } else if let Some(incantation_caps) = incantation_re.captures(&payload_str) {
            action_id = Some(incantation_caps.get(1).unwrap().as_str().parse::<u32>().unwrap());
            is_incantation_done = true;
            println!("[BROADCAST] Incantation done, Action ID: {}", action_id.unwrap());
        }

        if is_incantation_done {
            if action_id == Some(game_state.following_broadcast.action_id) {
                println!("Incantation is starting, im now stopping following the broadcast signal");
                game_state.following_broadcast.action = false;
                game_state.is_busy = false;
                return Some((direction, false));
            }
        }

        if game_state.is_busy {
            println!("Ignoring broadcast - currently busy");
            return Some((direction, false));
        }

        if direction == 0 {
            println!("Ignoring broadcast from same tile");
            return Some((direction, false));
        }

        if let Some(lvl) = level {
            match lvl {
                2 => {
                    if game_state.level == 2 {
                        println!("A player can go to level 3, and I'm level {}", game_state.level);
                        game_state.following_broadcast.action_id = action_id.unwrap();
                        return Some((direction, true));
                    }
                },
                3 => {
                    if game_state.level == 3 {
                        println!("A player can go to level 4, and I'm level {}", game_state.level);
                        game_state.following_broadcast.action_id = action_id.unwrap();
                        return Some((direction, true));
                    }
                },
                4 => {
                    if game_state.level == 4 {
                        println!("A player can go to level 5, and I'm level {}", game_state.level);
                        game_state.following_broadcast.action_id = action_id.unwrap();
                        return Some((direction, true));
                    }
                },
                5 => {
                    if game_state.level == 5 {
                        println!("A player can go to level 6, and I'm level {}", game_state.level);
                        game_state.following_broadcast.action_id = action_id.unwrap();
                        return Some((direction, true));
                    }
                },
                6 => {
                    if game_state.level == 6 {
                        println!("A player can go to level 7, and I'm level {}", game_state.level);
                        game_state.following_broadcast.action_id = action_id.unwrap();
                        return Some((direction, true));
                    }
                },
                7 => {
                    if game_state.level == 7 {
                        println!("A player can go to level 8, and I'm level {}", game_state.level);
                        game_state.following_broadcast.action_id = action_id.unwrap();
                        return Some((direction, true));
                    }
                },
                _ => {
                    println!("Unknown level: {}", lvl);
                }
            }
        } else {
            match payload_str.as_str() {
                // "incantation_done" => {
                //     println!("Incantation is starting, im now stopping following the broadcast signal");
                //     game_state.following_broadcast.action = false;
                //     return Some((direction, false));
                // }
                _ => {
                    println!("Unknown broadcast payload: {}", payload_str);
                    return Some((direction, false));
                }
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
