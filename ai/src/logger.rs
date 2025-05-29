//! Logging module for the Zappy AI
//! Handles all logging functionality, including:
//! - Action logging
//! - State tracking
//! - Error reporting
//! - Information logging
//! - Colored console output

use anyhow::Result;
use std::fs::OpenOptions;
use std::io::Write;
use chrono::Local;

/// Different types of log messages with their colors
#[derive(Debug)]
pub enum LogType {
    /// Commands sent to server (Blue)
    Send,
    /// Responses received from server (Green)
    Recv,
    /// Current AI objective (Yellow)
    Priority,
    /// Important game events (Cyan)
    Info,
    /// Debug information (Magenta)
    Debug,
}

impl LogType {
    /// Returns the color code for the log type
    fn color_code(&self) -> &'static str {
        match self {
            LogType::Send => "\x1b[34m", // Blue
            LogType::Recv => "\x1b[32m", // Green
            LogType::Priority => "\x1b[33m", // Yellow
            LogType::Info => "\x1b[36m", // Cyan
            LogType::Debug => "\x1b[35m", // Magenta
        }
    }

    /// Returns the tag for the log type
    fn tag(&self) -> &'static str {
        match self {
            LogType::Send => "SEND",
            LogType::Recv => "RECV",
            LogType::Priority => "PRIO",
            LogType::Info => "INFO",
            LogType::Debug => "DEBG",
        }
    }
}

/// Manages logging functionality for the AI
/// Handles writing logs to files with timestamps
pub struct Logger {
    /// Path to the log file
    log_file: String,
}

impl Logger {
    /// Creates a new Logger instance
    /// Initializes the log file with a timestamp
    pub fn new() -> Result<Self> {
        // Create log file with timestamp
        let log_file = format!("logs/ai_{}.log", chrono::Local::now().timestamp());
        std::fs::create_dir_all("logs")?;

        // Initialize log file with header
        let mut file = OpenOptions::new()
            .write(true)
            .create(true)
            .append(true)
            .open(&log_file)?;

        writeln!(file, "\n=== New Log Session {} ===", Local::now())?;

        Ok(Self {
            log_file,
        })
    }

    /// Logs a message to both console and file with color and tag
    pub fn log(&self, log_type: LogType, message: &str) -> Result<()> {
        // Console output with color only on the tag
        println!("[{}{}\x1b[0m] {}", 
            log_type.color_code(),
            log_type.tag(),
            message
        );

        // File output without color
        let mut file = OpenOptions::new()
            .write(true)
            .append(true)
            .open(&self.log_file)?;

        writeln!(file, "{} [{}] {}", 
            Local::now().format("%Y-%m-%d %H:%M:%S"),
            log_type.tag(),
            message
        )?;
        Ok(())
    }

    /// Logs a command sent to the server
    pub fn log_send(&self, command: &str) -> Result<()> {
        self.log(LogType::Send, command)
    }

    /// Logs a response received from the server
    pub fn log_recv(&self, response: &str) -> Result<()> {
        self.log(LogType::Recv, response)
    }

    /// Logs the current AI priority
    pub fn log_priority(&self, priority: &str) -> Result<()> {
        self.log(LogType::Priority, priority)
    }

    /// Logs important game information
    pub fn log_info(&self, info: &str) -> Result<()> {
        self.log(LogType::Info, info)
    }

    /// Logs debug information
    pub fn log_debug(&self, debug: &str) -> Result<()> {
        self.log(LogType::Debug, debug)
    }
}