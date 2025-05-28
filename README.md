# Zappy Project

## How to Run

### 1. Start the Server

```sh
./zappy_server -p 4242 -x 20 -y 20 -n Team1 Team2 -c 3 -f 100
```
- `-p 4242` : Port number (change as needed)
- `-x 20`   : Map width
- `-y 20`   : Map height
- `-n Team1 Team2` : Team names (add as many as you want, up to the limit)
- `-c 3`    : Clients per team
- `-f 100`  : Frequency (game tick rate)

### 2. Start an AI Client

```sh
./zappy_ai -p 4242 -n Team1 -h localhost
```
- `-p 4242` : Port number (must match the server)
- `-n Team1`: Team name (must match one of the server's teams)
- `-h localhost`: Server address (use the server's IP if running on another machine)

### 3. (If you have a GUI executable)

```sh
./zappy_gui -p 4242 -h localhost
```
- (Adjust options as needed for your GUI, if implemented.)

**Tip:**
- Always start the server first, then the AI clients (and GUI if you have one).
- If you get "Address already in use", make sure no other server is running on that port.

## Components

The project consists of three main components:

1. **Server** (C)
   - Handles game logic and client connections
   - Manages the game world and resources
   - Processes client commands

2. **GUI** (C++)
   - Visual representation of the game world
   - Real-time updates of player positions and resources
   - Uses SFML for graphics

3. **AI** (Rust)
   - Autonomous client that controls a player
   - Implements basic resource gathering and elevation strategies
   - Communicates with the server via TCP sockets

## Dependencies

- C compiler (gcc)
- C++ compiler (g++)
- Rust compiler (rustc)
- SFML library
- Make

## Building

1. Install dependencies:
   ```bash
   # Arch Linux
   sudo pacman -S gcc g++ rust sfml make

   # Ubuntu/Debian
   sudo apt-get install gcc g++ rustc libsfml-dev make
   ```

2. Build the project:
   ```bash
   make
   ```

This will create three binaries:
- `zappy_server`
- `zappy_gui`
- `zappy_ai`

## Game Rules

- Players must collect resources to survive and level up
- Each level requires specific resources and players to perform an incantation
- The first team to have 6 players reach the maximum level wins
- Players can see resources and other players within their vision range
- The world is toroidal (wrapping around edges)

## Protocol

The server and clients communicate using a simple text-based protocol over TCP sockets. Each command ends with a newline character.

### Server Commands

- `Forward`: Move one tile forward
- `Right`: Turn 90° right
- `Left`: Turn 90° left
- `Look`: Get vision of surrounding tiles
- `Inventory`: Get player's inventory
- `Broadcast`: Send a message to all players
- `Connect_nbr`: Get number of unused team slots
- `Fork`: Create a new player
- `Eject`: Push other players from the tile
- `Take`: Pick up an object
- `Set`: Drop an object
- `Incantation`: Start an elevation ritual

## License

This project is part of the Epitech curriculum.

## GUI Client

The GUI client is written in C++ using SFML for graphics. It provides a 2D visualization of the game world, showing:
- The game map with tiles
- Resources on each tile
- Players and their movements
- Team information
- Game status

### Building

The GUI client is built using the main Makefile. It requires SFML libraries to be installed on your system.

### Running

```bash
./zappy_gui -p <port> -h <machine>
```

Options:
- `-p port`: Port number to connect to
- `-h machine`: Hostname of the server (default: localhost)

### Controls

- Mouse wheel: Zoom in/out
- Window resize: Automatically adjusts the view
- Close window: Exit the client

### Features

- Real-time visualization of the game world
- Resource display with icons
- Player movement tracking
- Team information display
- Game status updates
- Smooth zooming and panning
- Responsive UI

### Dependencies

- SFML 2.5.1 or later
- C++17 compatible compiler
- CMake 3.10 or later (for building SFML)

### Assets

The GUI requires the following assets in the `assets` directory:
- Resource textures (food, linemate, deraumere, sibur, mendiane, phiras, thystame)
- Font file (font.ttf)