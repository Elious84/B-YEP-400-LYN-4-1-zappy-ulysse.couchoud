use tokio::net::TcpStream;
use anyhow::Result;
use crate::Args;

pub async fn create_fork(_stream: &mut TcpStream, args: &Args) -> Result<()> {
    std::process::Command::new("cargo")
        .arg("run")
        .arg("--")
        .arg("-p")
        .arg(args.port.to_string())
        .arg("-n")
        .arg(&args.name)
        .arg("-h")
        .arg(&args.host)
        .arg("--nodup")
        .spawn()?;
    Ok(())
}
