use tokio::net::TcpStream;
use anyhow::Result;
use regex::Regex;
use crate::GameState;

pub fn go_to_broadcast() {
    
}

pub fn find_broadcast(stream: &mut TcpStream, message: &str, game_state: &GameState) -> bool {
    let re = Regex::new(r"message (\d+), \[BROADCAST\]:\s*(.*)").unwrap();

    if let Some(caps) = re.captures(message) {

        let direction = caps.get(1).unwrap().as_str().parse::<u8>().unwrap();
        let payload_str = caps.get(2).unwrap().as_str().to_string();

        println!("[BROADCAST] Direction: {}, Payload: {}", direction, payload_str);
        match payload_str.as_str() {
            "level_2" => {
                if game_state.level == 2 {
                    println!("A player can go to level 3, and I'm level {}", game_state.level);
                    go_to_broadcast();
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
