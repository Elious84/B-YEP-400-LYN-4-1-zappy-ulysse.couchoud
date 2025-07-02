use tokio::net::TcpStream;
use tokio::io::{AsyncBufReadExt, AsyncReadExt, AsyncWriteExt, BufReader};
use anyhow::Result;
use crate::vision::Vision;
use crate::{broadcast};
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

pub async fn wait_for_ok(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    
    if response.trim() != "ok" {
        // if response.trim() == "Elevation underway" {
        //     game_state.following_broadcast.action = false;
        //     game_state.following_broadcast.action_id = 0;
        //     game_state.level += 1;
        //     return Ok(());
        // }
        if !broadcast::find_broadcast(reader.get_mut(), response.trim(), game_state).await {
            println!("Warning: Expected 'ok' or valid broadcast but got: {}", response.trim());
        }
    }
    Ok(())
}

pub async fn forward(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    if game_state.following_broadcast.action == false {
        stream.write_all(b"Forward\n").await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(());
    }
    Ok(())
}

pub async fn right(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    if game_state.following_broadcast.action == false {
        stream.write_all(b"Right\n").await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(())
    }
    Ok(())
}

pub async fn left(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    if game_state.following_broadcast.action == false {
        stream.write_all(b"Left\n").await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(())
    }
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
    if game_state.following_broadcast.action == false {
        stream.write_all(format!("Broadcast {}\n", message).as_bytes()).await?;
        wait_for_ok_atomic(stream).await?;
        return Ok(())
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
    if game_state.following_broadcast.action == false {
        stream.write_all(b"Fork\n").await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(())
    }
    Ok(())
}

pub async fn eject(stream: &mut TcpStream, game_state: &mut GameState) -> Result<()> {
    if game_state.following_broadcast.action == false {
        stream.write_all(b"Eject\n").await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(())
    }
    Ok(())
}

pub async fn take(stream: &mut TcpStream, object: &str, game_state: &mut GameState) -> Result<()> {
    if game_state.following_broadcast.action == false {
        stream.write_all(format!("Take {}\n", object).as_bytes()).await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(())
    }
    Ok(())
}

pub async fn set(stream: &mut TcpStream, object: &str, game_state: &mut GameState) -> Result<()> {
    if game_state.following_broadcast.action == false {
        stream.write_all(format!("Set {}\n", object).as_bytes()).await?;
        wait_for_ok(stream, game_state).await?;
        return Ok(())
    }
    Ok(())
}

pub async fn incantation(stream: &mut TcpStream, game_state: &mut GameState) -> Result<bool> {
    stream.write_all(b"Incantation\n").await?;
    
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    
    let response = response.trim();
    
    if response == "ko" {
        println!("Error: Incantation failed to start. Received: ko");
        game_state.following_broadcast.action = false;
        return Ok(false);
    } else if response != "Elevation underway" {
        println!("Error: Incantation failed to start. Received: {}", response);
        game_state.following_broadcast.action = false;
        return Ok(false);
    }
    
    println!("Incantation started successfully");
    
    let mut final_response = String::new();
    reader.read_line(&mut final_response).await?;
    
    let final_response = final_response.trim();
    
    if final_response.starts_with("Current level:") {
        println!("Successful incantation: {}", final_response);
        game_state.following_broadcast.action = false;
        // Update level after successful incantation
        game_state.level += 1;
        return Ok(true);
    } else {
        println!("Incantation failed: {}", final_response);
        game_state.following_broadcast.action = false;
        return Ok(false);
    }
}