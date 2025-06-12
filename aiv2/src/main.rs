use std::num::NonZero;

use clap::builder::FalseyValueParser;
use clap::Parser;
use tokio::net::TcpStream;
use tokio::io::{AsyncWriteExt, BufReader, AsyncBufReadExt};
use anyhow::{Result, Context};

mod mainloop;
mod vision;
mod commands;
mod inventory;
mod incantation;
mod fork;
mod broadcast;

#[derive(Parser, Debug)]
#[command(author, version, about, long_about = None, disable_help_flag = true)]
struct Args {
    /// Port number
    #[arg(short = 'p', long)]
    port: u16,

    /// Name of the team
    #[arg(short = 'n', long)]
    name: String,

    /// Name of the machine (localhost by default)
    #[arg(short = 'h', long, default_value = "localhost")]
    host: String,

    /// Print help information
    #[arg(long)]
    help: bool,

    /// Disable forking functionality
    #[arg(long)]
    nodup: bool,
}

#[derive(Copy, Clone, Debug, PartialEq, Eq)]
pub enum Orientation {
    North,
    East,
    South,
    West,
}

#[derive(Debug)]
pub struct GameState {
    pub client_number: i32,
    pub world_width: i32,
    pub world_height: i32,
    pub level: u32,
    pub is_busy: bool,
    pub orientation: Orientation,
    pub pending_broadcast_action: Option<u8>, //Should be useless but idk
    pub following_broadcast: bool,
    pub inventory: inventory::Inventory,
}

impl GameState {
    pub fn new(client_number: i32, world_width: i32, world_height: i32) -> Self {
        Self {
            client_number,
            world_width,
            world_height,
            level: 1,
            is_busy: false,
            orientation: Orientation::North,
            pending_broadcast_action: None,
            following_broadcast: false,
            inventory: inventory::Inventory::new(),
        }
    }
}

fn parse_args() -> Args {
    Args::parse()
}

async fn connect(args: &Args) -> Result<TcpStream> {
    let addr = format!("{}:{}", args.host, args.port);
    let stream = TcpStream::connect(&addr)
        .await
        .with_context(|| format!("Failed to connect to {}", addr))?;

    println!("Connected to server at {}", addr);
    Ok(stream)
}

async fn handshake(stream: &mut TcpStream, team_name: &str) -> Result<GameState> {
    // Split the stream into reader and writer
    let (reader, writer) = stream.split();
    let mut reader = BufReader::new(reader);
    let mut writer = writer;

    // Read welcome message
    let mut welcome = String::new();
    reader.read_line(&mut welcome).await?;
    println!("Server welcome: {}", welcome.trim());

    // Send team name
    writer.write_all(format!("{}\n", team_name).as_bytes()).await?;

    // Read client number
    let mut client_num = String::new();
    reader.read_line(&mut client_num).await?;
    let client_number = client_num.trim().parse::<i32>()?;
    println!("Client number: {}", client_number);

    // Read world size
    let mut world_size = String::new();
    reader.read_line(&mut world_size).await?;
    let size_parts: Vec<&str> = world_size.trim().split_whitespace().collect();
    let world_width = size_parts[0].parse::<i32>()?;
    let world_height = size_parts[1].parse::<i32>()?;
    println!("World size: {} {}", world_width, world_height);

    Ok(GameState::new(client_number, world_width, world_height))
}

#[tokio::main]
async fn main() -> Result<()> {
    let args = parse_args();
    println!("Port: {}", args.port);
    println!("Team name: {}", args.name);
    println!("Host: {}", args.host);

    let mut stream = connect(&args).await?;
    let game_state = handshake(&mut stream, &args.name).await?;
    println!("Game state: {:?}", game_state);

    mainloop::main_loop(&mut stream, game_state, &args).await?;

    Ok(())
}
