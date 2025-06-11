use tokio::net::TcpStream;
use tokio::io::{AsyncBufReadExt, AsyncReadExt, AsyncWriteExt, BufReader};
use anyhow::Result;
use crate::vision::Vision;
use crate::{broadcast, Orientation};
use crate::GameState;

//
// Commands to send to the server
//

async fn wait_for_ok_atomic(stream: &mut TcpStream) -> Result<()> {
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    
    if response.trim() != "ok" {
        println!("Warning: Expected 'ok' but got: {} (ignoring during atomic operation)", response.trim());
    }
    Ok(())
}

// Fonction pour les opérations normales
async fn wait_for_ok(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    
    if response.trim() != "ok" {
        // Ne traiter les broadcasts QUE si on n'est pas busy
        if !game_state.is_busy {
            let action = broadcast::find_broadcast_simple(response.trim(), game_state).await;
            if let Some((direction, should_go)) = action {
                if should_go {
                    game_state.pending_broadcast_action = Some(direction);
                }
            }
        } else {
            println!("Warning: Expected 'ok' but got: {} (ignoring - busy)", response.trim());
        }
    }
    Ok(())
}

pub fn change_orientation(game_state: &mut GameState, direction: &str) {
    if direction == "Right" {
        if game_state.orientation == Orientation::North {
            game_state.orientation = Orientation::East;
        } else if game_state.orientation == Orientation::East {
            game_state.orientation = Orientation::South;
        } else if game_state.orientation == Orientation::South {
            game_state.orientation = Orientation::West;
        } else if game_state.orientation == Orientation::West {
            game_state.orientation = Orientation::North;
        }
    } else if direction == "Left" {
        if game_state.orientation == Orientation::North {
            game_state.orientation = Orientation::West;
        } else if game_state.orientation == Orientation::East {
            game_state.orientation = Orientation::North;
        } else if game_state.orientation == Orientation::South {
            game_state.orientation = Orientation::East;
        } else if game_state.orientation == Orientation::West {
            game_state.orientation = Orientation::South;
        }
    } else {
        println!("Invalid direction: {}", direction);
    }
}

pub async fn forward(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    stream.write_all(b"Forward\n").await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    Ok(())
}

pub async fn right(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    stream.write_all(b"Right\n").await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    change_orientation(game_state, "Right");
    Ok(())
}

pub async fn left(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    stream.write_all(b"Left\n").await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    change_orientation(game_state, "Left");
    Ok(())
}

pub async fn look(stream: &mut TcpStream, game_state: &mut GameState) -> Result<String> {
    stream.write_all(b"Look\n").await?;

    // Read response from server
    let mut response = String::new();
    let mut reader = BufReader::new(stream);
    reader.read_line(&mut response).await?;
    // println!("Called Look, server responded with: {}", response);

    while !response.trim().starts_with("[") {
        broadcast::find_broadcast(reader.get_mut(), response.trim(), game_state).await;
        let mut next_response = String::new();
        reader.read_line(&mut next_response).await?;
        response = next_response;
    }
    // Parse the response into a Vision struct
    let vision = Vision::new(&response);
    for (i, tile) in vision.tiles.iter().enumerate() {
        println!("tile {} : {}", i, tile);
    }

    Ok(response.trim().to_string())
}

pub async fn inventory(stream: &mut TcpStream, game_state: &GameState) -> Result<String> {
    stream.write_all(b"Inventory\n").await?;
    let mut response = String::new();
    let mut reader = BufReader::new(stream);
    reader.read_line(&mut response).await?;
    Ok(response.trim().to_string())
}

pub async fn broadcast(stream: &mut TcpStream, message: &str, game_state: &mut GameState) -> Result<()> {
    stream.write_all(format!("Broadcast {}\n", message).as_bytes()).await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    Ok(())
}

pub async fn connect_nbr(stream: &mut TcpStream, game_state: &GameState) -> Result<String> {
    stream.write_all(b"Connect_nbr\n").await?;
    let mut response = String::new();
    let mut reader = BufReader::new(stream);
    reader.read_line(&mut response).await?;
    Ok(response.trim().to_string())
}

pub async fn fork(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    stream.write_all(b"Fork\n").await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    Ok(())
}

pub async fn eject(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    stream.write_all(b"Eject\n").await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    Ok(())
}

pub async fn take(stream: &mut TcpStream, object: &str, game_state: &mut GameState) -> Result<()> {
    stream.write_all(format!("Take {}\n", object).as_bytes()).await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    Ok(())
}

pub async fn set(stream: &mut TcpStream, object: &str, game_state: &mut GameState) -> Result<()> {
    stream.write_all(format!("Set {}\n", object).as_bytes()).await?;
    if game_state.is_busy {
        wait_for_ok_atomic(stream).await?;
    } else {
        wait_for_ok(stream, game_state).await?;
    }
    Ok(())
}

// pub async fn incantation(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
//     let mut response = String::new();
//     let mut reader = BufReader::new(&mut *stream);

//     // Send incantation command
//     reader.get_mut().write_all(b"Incantation\n").await?;

//     // Read first response ("elevation underway")
//     reader.read_line(&mut response).await?;
//     if response.trim() != "Elevation underway" {
//         if broadcast::find_broadcast(reader.get_mut(), response.trim(), game_state).await == false {
//             return Err(anyhow::anyhow!("Incantation failed to start. Received: {}", response.trim()));
//         }
//     }

//     // Read second response ("Current level: x")
//     response.clear();
//     reader.read_line(&mut response).await?;
//     if !response.trim().starts_with("Current level: ") {
//         if broadcast::find_broadcast(reader.get_mut(), response.trim(), game_state).await == false {
//             return Err(anyhow::anyhow!("Incantation failed to start. Received: {}", response.trim()));
//         }
//     }

//     Ok(())
// }

// Nouvelle fonction pour l'incantation avec vérifications
pub async fn incantation(stream: &mut TcpStream, game_state: &mut GameState) -> Result<bool> {
    // Vérifier qu'on n'est pas déjà busy
    if game_state.is_busy {
        println!("Cannot start incantation: already busy");
        return Ok(false);
    }
    
    // Marquer comme busy AVANT d'envoyer la commande
    game_state.is_busy = true;
    
    stream.write_all(b"Incantation\n").await?;
    
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    
    let response = response.trim();
    
    if response == "ko" {
        println!("Error: Incantation failed to start. Received: ko");
        game_state.is_busy = false;
        return Ok(false);
    } else if response != "Elevation underway" {
        println!("Error: Incantation failed to start. Received: {}", response);
        game_state.is_busy = false;
        return Ok(false);
    }
    
    println!("Incantation started successfully");
    
    // Attendre le résultat de l'incantation
    let mut final_response = String::new();
    reader.read_line(&mut final_response).await?;
    
    let final_response = final_response.trim();
    
    if final_response.starts_with("Current level:") {
        println!("Incantation successful: {}", final_response);
        game_state.is_busy = false;
        return Ok(true);
    } else {
        println!("Incantation failed: {}", final_response);
        game_state.is_busy = false;
        return Ok(false);
    }
}