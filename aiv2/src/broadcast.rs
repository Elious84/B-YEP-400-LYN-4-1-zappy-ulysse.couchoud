use std::u32;

use tokio::net::TcpStream;
use anyhow::Result;
use regex::Regex;

use crate::GameState;
use crate::commands;

pub async fn go_to_broadcast(stream: &mut TcpStream, direction: u8, game_state: &mut GameState) -> Result<()>{
    match direction {
        1 => commands::forward(stream, game_state).await?,
        2 => { commands::right(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        3 => { commands::right(stream, game_state).await?; commands::right(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        4 => { commands::right(stream, game_state).await?; commands::right(stream, game_state).await?; commands::right(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        5 => { commands::left(stream, game_state).await?; commands::left(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        6 => { commands::left(stream, game_state).await?; commands::left(stream, game_state).await?; commands::left(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        7 => { commands::left(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        8 => { commands::left(stream, game_state).await?; commands::left(stream, game_state).await?; commands::forward(stream, game_state).await?; },
        _ => println!("Invalid direction {}", direction),
    }
    Ok(())
}

pub async fn find_broadcast(stream: &mut TcpStream, message: &str, game_state: &mut GameState) -> bool {
    let re = Regex::new(r"message (\d+), \[BROADCAST\]:\s*(.*)").unwrap();

    if let Some(caps) = re.captures(message) {

        let direction = caps.get(1).unwrap().as_str().parse::<u8>().unwrap();
        let payload_str = caps.get(2).unwrap().as_str().to_string();

        println!("[BROADCAST] Direction: {}, Payload: {}", direction, payload_str);
        match payload_str.as_str() {
            "level_2" => {
                if game_state.level == 2 {
                    println!("A player can go to level 3, and I'm level {}", game_state.level);
                    game_state.is_busy = true;
                    go_to_broadcast(stream, direction as u8, game_state).await;
                    game_state.is_busy = false;
                }
            },
            "level_3" => println!("A player can go to level 4"),
            "level_4" => println!("A player can go to level 5"),
            "level_5" => println!("A player can go to level 6"),
            "level_6" => println!("A player can go to level 7"),
            "level_7" => println!("A player can go to level 8"),
            _ => return false,
        }
    }
    return true;
}
