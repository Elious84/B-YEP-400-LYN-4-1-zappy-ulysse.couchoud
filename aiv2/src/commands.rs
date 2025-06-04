use tokio::net::TcpStream;
use tokio::io::{AsyncBufReadExt, AsyncReadExt, AsyncWriteExt, BufReader};
use anyhow::Result;
use crate::vision::Vision;
use crate::broadcast;

//
// Commands to send to the server
//

async fn wait_for_ok(stream: &mut TcpStream) -> Result<()> {
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);
    reader.read_line(&mut response).await?;
    if response.trim() != "ok" {
        if broadcast::find_broadcast(stream, response.trim()) == false {
            println!("Warning: Expected 'ok' or valid broadcast but got: {}", response.trim());
        }
    }
    Ok(())
}

pub async fn forward(stream: &mut TcpStream) -> Result<()> {
    stream.write_all(b"Forward\n").await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn right(stream: &mut TcpStream) -> Result<()> {
    stream.write_all(b"Right\n").await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn left(stream: &mut TcpStream) -> Result<()> {
    stream.write_all(b"Left\n").await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn look(stream: &mut TcpStream) -> Result<String> {
    stream.write_all(b"Look\n").await?;

    // Read response from server
    let mut response = String::new();
    let mut reader = BufReader::new(stream);
    reader.read_line(&mut response).await?;
    // println!("Called Look, server responded with: {}", response);

    while !response.trim().starts_with("[") {
        broadcast::find_broadcast(reader.get_mut(), response.trim());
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

pub async fn inventory(stream: &mut TcpStream) -> Result<String> {
    stream.write_all(b"Inventory\n").await?;
    let mut response = String::new();
    let mut reader = BufReader::new(stream);
    reader.read_line(&mut response).await?;
    Ok(response.trim().to_string())
}

pub async fn broadcast(stream: &mut TcpStream, message: &str) -> Result<()> {
    stream.write_all(format!("Broadcast {}\n", message).as_bytes()).await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn connect_nbr(stream: &mut TcpStream) -> Result<String> {
    stream.write_all(b"Connect_nbr\n").await?;
    let mut response = String::new();
    let mut reader = BufReader::new(stream);
    reader.read_line(&mut response).await?;
    Ok(response.trim().to_string())
}

pub async fn fork(stream: &mut TcpStream) -> Result<()> {
    stream.write_all(b"Fork\n").await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn eject(stream: &mut TcpStream) -> Result<()> {
    stream.write_all(b"Eject\n").await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn take(stream: &mut TcpStream, object: &str) -> Result<()> {
    stream.write_all(format!("Take {}\n", object).as_bytes()).await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn set(stream: &mut TcpStream, object: &str) -> Result<()> {
    stream.write_all(format!("Set {}\n", object).as_bytes()).await?;
    wait_for_ok(stream).await?;
    Ok(())
}

pub async fn incantation(stream: &mut TcpStream) -> Result<()> {
    let mut response = String::new();
    let mut reader = BufReader::new(&mut *stream);

    // Send incantation command
    reader.get_mut().write_all(b"Incantation\n").await?;

    // Read first response ("elevation underway")
    reader.read_line(&mut response).await?;
    if response.trim() != "Elevation underway" {
        if broadcast::find_broadcast(reader.get_mut(), response.trim()) == false {
            return Err(anyhow::anyhow!("Incantation failed to start. Received: {}", response.trim()));
        }
    }

    // Read second response ("Current level: x")
    response.clear();
    reader.read_line(&mut response).await?;
    if !response.trim().starts_with("Current level: ") {
        if broadcast::find_broadcast(reader.get_mut(), response.trim()) == false {
            return Err(anyhow::anyhow!("Incantation failed to start. Received: {}", response.trim()));
        }
    }

    Ok(())
}