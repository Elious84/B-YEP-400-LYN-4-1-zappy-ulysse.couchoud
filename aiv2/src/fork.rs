use tokio::net::TcpStream;
use anyhow::{Result, Context};
use crate::Args;
use nix::unistd::{fork, ForkResult, execv};
use std::ffi::CString;

pub async fn create_fork(_stream: &mut TcpStream, args: &Args) -> Result<()> {
    match unsafe { fork() }? {
        ForkResult::Parent { .. } => {
            // Parent process: return immediately
            Ok(())
        }
        ForkResult::Child => {
            // Child process: exec the binary with the same arguments
            let bin_path = CString::new("target/debug/aiv2").unwrap();
            let port_arg = CString::new(format!("-p")).unwrap();
            let port_val = CString::new(args.port.to_string()).unwrap();
            let name_arg = CString::new("-n").unwrap();
            let name_val = CString::new(args.name.clone()).unwrap();
            let host_arg = CString::new("-h").unwrap();
            let host_val = CString::new(args.host.clone()).unwrap();
            let nodup_arg = CString::new("--nodup").unwrap();

            let argv = vec![
                bin_path.clone(),
                port_arg,
                port_val,
                name_arg,
                name_val,
                host_arg,
                host_val,
                nodup_arg,
            ];

            execv(&bin_path, &argv).with_context(|| "Failed to exec child process")?;
            // If execv returns, it's an error
            Err(anyhow::anyhow!("execv failed"))
        }
    }
}
