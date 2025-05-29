//! Network communication module for the Zappy AI
//! Handles all communication with the game server, including:
//! - Connection establishment
//! - Command sending and response receiving
//! - World size information
//! - Logging of network interactions

use anyhow::Result;
use tokio::io::{AsyncBufReadExt, AsyncWriteExt, BufReader as AsyncBufReader};
use tokio::net::TcpStream;
use std::fs::OpenOptions;
use std::io::Write;
use log::info;

/// Manages network communication with the game server
/// Handles connection, command sending, and response processing
pub struct NetworkManager {
    /// Buffered reader for receiving server responses
    reader: AsyncBufReader<tokio::net::tcp::OwnedReadHalf>,
    /// Writer for sending commands to the server
    writer: tokio::net::tcp::OwnedWriteHalf,
    /// Path to the log file for network operations
    log_file: String,
    /// Dimensions of the game world (width, height)
    pub world_size: (i32, i32),
}

impl NetworkManager {
    /// Creates a new NetworkManager instance
    /// Establishes connection to the server and performs initial handshake
    pub async fn new(host: &str, port: u16, team_name: &str, log_file: &str) -> Result<Self> {
        // Connect to the server
        let stream = TcpStream::connect(format!("{}:{}", host, port)).await?;
        let (reader, writer) = stream.into_split();
        let reader = AsyncBufReader::new(reader);
        
        // Initialize log file
        let mut file = OpenOptions::new()
            .write(true)
            .create(true)
            .append(true)
            .open(log_file)?;
        writeln!(file, "=== New AI Session ===")?;
        writeln!(file, "Team: {}", team_name)?;
        writeln!(file, "Connected to {}:{}", host, port)?;
        
        let mut manager = Self {
            reader,
            writer,
            log_file: log_file.to_string(),
            world_size: (0, 0),
        };

        // Read welcome message from server
        let mut welcome = String::new();
        manager.reader.read_line(&mut welcome).await?;
        info!("Server welcome: {}", welcome.trim());
        writeln!(file, "Server welcome: {}", welcome.trim())?;

        // Send team name to server
        manager.writer.write_all(format!("{}\n", team_name).as_bytes()).await?;
        manager.writer.flush().await?;
        writeln!(file, "Sent team name: {}", team_name)?;

        // Read client number from server
        let mut client_num = String::new();
        manager.reader.read_line(&mut client_num).await?;
        info!("Client number: {}", client_num.trim());
        writeln!(file, "Client number: {}", client_num.trim())?;

        // Read world size from server
        let mut world_size = String::new();
        manager.reader.read_line(&mut world_size).await?;
        let size: Vec<i32> = world_size
            .trim()
            .split_whitespace()
            .map(|s| s.parse().unwrap())
            .collect();
        manager.world_size = (size[0], size[1]);
        info!("World size: {}x{}", size[0], size[1]);
        writeln!(file, "World size: {}x{}", size[0], size[1])?;

        Ok(manager)
    }

    /// Sends a command to the server and returns the response
    /// Handles command formatting and response parsing
    pub async fn send_command(&mut self, command: &str) -> Result<String> {
        // Send command to server
        self.writer.write_all(command.as_bytes()).await?;
        self.writer.flush().await?;

        // Read response from server
        let mut response = String::new();
        self.reader.read_line(&mut response).await?;
        self.log_action(&format!("Command: {} -> Response: {}", command, response.trim()))?;
        Ok(response.trim().to_string())
    }

    /// Logs a network action to the log file
    /// Records command and response for debugging and analysis
    fn log_action(&self, action: &str) -> Result<()> {
        let mut file = OpenOptions::new()
            .write(true)
            .append(true)
            .open(&self.log_file)?;
        writeln!(file, "[{}] Action: {}", 
            chrono::Local::now().format("%Y-%m-%d %H:%M:%S"),
            action)?;
        Ok(())
    }
} 