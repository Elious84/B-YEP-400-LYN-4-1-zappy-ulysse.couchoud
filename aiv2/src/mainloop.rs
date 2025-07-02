use std::thread::sleep;

use tokio::net::TcpStream;
use tokio::io::BufReader;
use anyhow::Result;

use crate::commands;
use crate::vision::Vision;
use crate::GameState;
use crate::Args;

use crate::broadcast;
use crate::commands::wait_for_ok;
use rand::Rng;

fn count_players_in_tile(tile: &str) -> u32 {
    tile.split_whitespace()
        .filter(|item| item.contains("player"))
        .count() as u32
}

async fn broadcast_level_up(stream: &mut TcpStream, level: u32, game_state: &mut GameState, action_id: u32) -> Result<()> {
    commands::broadcast(
        stream,
        &format!("[BROADCAST]:level_{}|action={}", level, action_id),
        game_state,
    ).await?;
    Ok(())
}

async fn broadcast_level_done(stream: &mut TcpStream, game_state: &mut GameState, action_id: u32) -> Result<()> {
    commands::broadcast(
        stream, 
        &format!("[BROADCAST]:incantation_done|action={}", action_id),
        game_state
    ).await?;
    Ok(())
}

async fn get_resource(stream: &mut TcpStream, vision: &Vision, resource: &str, game_state: &mut GameState) -> Result<()> {
    if vision.tiles[0].contains(resource) {
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[1].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[2].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[3].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[4].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[5].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[6].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[7].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[8].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[9].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[10].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[11].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[12].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[13].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[14].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[15].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[16].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[17].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[18].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[19].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[20].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[21].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[22].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[23].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[24].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[25].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[26].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[27].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[28].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[29].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[30].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[31].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[32].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[33].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[34].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[35].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[36].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[37].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[38].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[39].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[40].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[41].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[42].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[43].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[44].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[45].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[46].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[47].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[48].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[49].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[50].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[51].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[52].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[53].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[54].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[55].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[56].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[57].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[58].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[59].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[60].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[61].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[62].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[63].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[64].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[65].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[66].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[67].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[68].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[69].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[70].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[71].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::left(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[72].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[73].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[74].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[75].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[76].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[77].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[78].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[79].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    } else if vision.tiles[80].contains(resource) {
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::right(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::forward(stream, game_state).await?;
        commands::take(stream, resource, game_state).await?;
    }
    Ok(())
}

pub async fn main_loop(stream: &mut TcpStream, mut game_state: GameState, args: &Args) -> Result<()> {
    // Fork and create a fork if nodup is not set
    if !args.nodup {
        for _ in 0..3 {
            commands::fork(stream, &mut game_state).await?;
            crate::fork::create_fork(stream, args).await?;
        }
    }
    loop {
        // Look around
        let response = commands::look(stream, &mut game_state).await?;
        let vision = Vision::new(&response);

        // Update inventory
        let inventory_response = commands::inventory(stream, &game_state).await?;
        //println!("Inventory: {}", inventory_response);
        game_state.inventory = crate::inventory::Inventory::parse(&inventory_response)?;

        // Count players in current tile
        let mut players_in_tile = count_players_in_tile(&vision.tiles[0]);

        // let mut reader = BufReader::new(&mut *stream);
        // if !broadcast::find_broadcast(reader.get_mut(), response.trim(), &mut game_state).await {
        //     println!("EXPECTED BROADCAST BUT GOT: {}", response.trim());
        // }

        if game_state.following_broadcast.action {
            println!("I AM NOW FOLLOWING A BROADCAST 1");
            wait_for_ok(stream, &mut game_state).await?;
            println!("I AM NOW FOLLOWING A BROADCAST 2");
            // Check if we need food
        } else if game_state.inventory.food < 15 && vision.tiles.iter().any(|tile| tile.contains("food")) {
            get_resource(stream, &vision, "food", &mut game_state).await?;
        // Check if we can level up
        } else if crate::incantation::can_level_up(stream, &game_state.inventory, game_state.level).await? {
            let action_id: u32 = rand::rng().random();
            while !crate::incantation::enough_player_to_level_up(game_state.level, players_in_tile) {
                // Look around
                let response = commands::look(stream, &mut game_state).await?;
                let vision = Vision::new(&response);

                // Update inventory
                let inventory_response = commands::inventory(stream, &game_state).await?;
                //println!("Inventory: {}", inventory_response);
                game_state.inventory = crate::inventory::Inventory::parse(&inventory_response)?;

                // Count players in current tile
                players_in_tile = count_players_in_tile(&vision.tiles[0]);
                println!("Waiting for someone to level up with me... Im level {} and there is {} players", game_state.level, players_in_tile);
                broadcast_level_up(stream, game_state.level, &mut game_state, action_id).await?;
                sleep(std::time::Duration::from_millis(500));
            }
            // Drop required stones for incantation
            crate::incantation::drop_required_stones(stream, game_state.level, &mut game_state).await?;
            // Start incantation
            commands::incantation(stream, &mut game_state).await?;
            //Say that the incantation is done so IA are not stuck
            if game_state.level > 2 {
                broadcast_level_done(stream, &mut game_state, action_id).await?;
                //broadcast_level_done(stream, &mut game_state, action_id).await?;
            }
        } else if game_state.inventory.linemate < 3 && vision.tiles.iter().any(|tile| tile.contains("linemate")){
            get_resource(stream, &vision, "linemate", &mut game_state).await?;
        } else if game_state.inventory.deraumere < 3 && vision.tiles.iter().any(|tile| tile.contains("deraumere")){
            get_resource(stream, &vision, "deraumere", &mut game_state).await?;
        } else if game_state.inventory.sibur < 3 && vision.tiles.iter().any(|tile| tile.contains("sibur")){
            get_resource(stream, &vision, "sibur", &mut game_state).await?;
        } else if game_state.inventory.mendiane < 3 && vision.tiles.iter().any(|tile| tile.contains("mendiane")){
            get_resource(stream, &vision, "mendiane", &mut game_state).await?;
        } else if game_state.inventory.phiras < 3 && vision.tiles.iter().any(|tile| tile.contains("phiras")){
            get_resource(stream, &vision, "phiras", &mut game_state).await?;
        } else if game_state.inventory.thystame < 3 && vision.tiles.iter().any(|tile| tile.contains("thystame")){
            get_resource(stream, &vision, "thystame", &mut game_state).await?;
        } else {
            commands::forward(stream, &mut game_state).await?;
        }
    }
}
