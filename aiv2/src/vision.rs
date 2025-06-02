#[derive(Debug)]
pub struct Vision {
    pub tiles: Vec<String>,
}

impl Vision {
    // Creates a new Vision struct from a server response string
    // The response string is expected to be comma-separated values
    // Each value represents a tile in the game world
    // Example: "[player,food,empty]" would create a Vision with 3 tiles
    pub fn new(look_response: &str) -> Self {
        // Remove the outer brackets and split by commas
        let clean_response = look_response
            .trim()
            .trim_start_matches('[')
            .trim_end_matches(']')
            .trim();

        // Split the response string by commas and convert each part to a String
        // trim() removes any whitespace around each value
        let tiles: Vec<String> = clean_response
            .split(',')
            .map(|s| s.trim().to_string())
            .collect();

        // Create and return a new Vision struct containing the parsed tiles
        Vision { tiles }
    }
}