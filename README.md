# Project Omega

A 2D platformer prototype built with C++ and [raylib](https://www.raylib.com/), currently used as a hands-on way to learn the library.

## Requirements (Fedora)

```bash
sudo dnf install -y raylib raylib-devel gcc-c++ cmake git make
```

The first configure step needs an internet connection: CMake downloads
[nlohmann/json](https://github.com/nlohmann/json) automatically.

## Project structure

```text
project-omega/
├── CMakeLists.txt       # Build configuration
├── src/                 # Source files
│   ├── main.cpp         
│   ├── app/             # Core game infrastructure
│   ├── entities/        # Game entities
│   ├── screens/         # Game screens
│   └── world/           # Game world
├── include/             # Project headers
│   ├── Config.hpp       # Global configuration
│   ├── Physics.hpp      # Physics and collision logic
│   ├── app/
│   ├── entities/
│   ├── screens/
│   └── world/
├── assets/              # Sprites, sounds, fonts, etc.
└── README.md
```


## Build and run

```bash
make configure  # Configure CMake
make build      # Build the project
make run        # Build if necessary and run the game
make clean      # Remove build files
```

## Controls

| Key | Action |
|---|---|
| `A` / `D` | Move left / right |
| `SPACE` | Jump (hold longer for a higher jump) |
| `P` | Pause / unpause |
| `ESC` | Back to main menu |
| `F11` | Toggle fullscreen |
| `ENTER` / `↑` `↓` | Navigate and confirm menu options |
## Level format

Levels live in `assets/levels/` as JSON. A level is a set of rooms placed on
a grid, plus the coordinate of the room where the player starts:

```json
{
  "start": [0, 0],
  "rooms": [
    {
      "pos": [0, 0],
      "spawn": [2, 10],
      "tiles": [[1, 1, 1], [1, 0, 1], [1, 1, 1]]
    },
    {
      "pos": [1, 0],
      "spawn": [1, 10],
      "tiles": [[1, 1, 1], [1, 0, 1], [1, 1, 1]]
    }
  ]
}
```

Each room is a grid of tile IDs (`tiles[row][col]`):

| ID | Tile | Behavior |
|---|---|---|
| `0` | Empty | Nothing |
| `1` | Solid | Blocks the player |
| `2` | Hazard | Kills the player on touch |
| `3` | Goal | Completes the level |

- `start` is the `[x, y]` coordinate of the room where the level begins. It
  must match the `pos` of one of the rooms.
- `pos` is the `[x, y]` coordinate of the room in the world. Coordinates
  must be unique. `x` grows to the right and `y` grows upwards, so the room
  above `[2, 0]` is `[2, 1]` and the room below it is `[2, -1]`.
- `spawn` is `[col, row]` of the empty tile where the player stands when
  (re)spawning in that room.

### Connecting rooms

Rooms connect to their four neighbors by coordinate, not by file order.
Leave an opening (empty tiles) in the edge of a room to let the player cross
into the neighbor on that side:

- **Left / right:** openings in the first or last column connect to the room
  at `x - 1` or `x + 1`.
- **Top / bottom:** openings in the first or last row connect to the room at
  `y + 1` or `y - 1`. The player keeps their horizontal position and
  momentum when crossing, so a fall carries over into the room below.

The loader validates the level and rejects it if:

- two rooms share the same `pos`,
- `start` doesn't match any room,
- an opening on a shared border isn't matched by an opening in the same
  place on the neighbor,
- an opening leads to a room that doesn't exist.

Falling out of the bottom of a room with no room below kills the player.
## Roadmap

### Done

- [x] Movement (A/D) and gravity
- [x] Jump with variable height
- [x] Coyote time
- [x] Tile-based collision
- [x] Room-to-room transitions
- [x] Screen/state system: main menu, playing
- [x] Pause on game, state preserved on pause
- [x] Virtual resolution with automatic scaling + fullscreen toggle
- [x] Centralized config/physics constants
- [x] Levels loaded from JSON files
- [x] Hazard tiles, per-room respawn and death effect
- [x] Level goal tile (returns to the main menu for now)
- [x] Friendly error screen when a level fails to load
- [x] Validate level grid size against the tile size and virtual resolution
- [x] Room grid in 2D
- [x] Level progression (next level, level select)
      
### Pending


- [ ] One-way platforms
- [ ] Moving platforms
- [ ] Sprites/animation instead of plain rectangles
- [ ] Sound effects and music

