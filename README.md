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

Levels live in `assets/levels/` as JSON. Each room is a grid of tile IDs
(`tiles[row][col]`) plus a spawn point:

```json
{
  "rooms": [
    {
      "spawn": [2, 10],
      "tiles": [[1, 1, 1], [1, 0, 1], [1, 1, 1]]
    }
  ]
}
```

| ID | Tile | Behavior |
|---|---|---|
| `0` | Empty | Nothing |
| `1` | Solid | Blocks the player |
| `2` | Hazard | Kills the player on touch |
| `3` | Goal | Completes the level |

- `spawn` is `[col, row]` of the empty tile where the player stands when
  (re)spawning in that room.
- Rooms are connected left to right in file order. Leave an opening in a
  room's left or right edge to connect it with its neighbor.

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
      
### Pending

- [ ] Level progression (next level, level select)
- [ ] Room grid in 2D
- [ ] One-way platforms
- [ ] Moving platforms
- [ ] Sprites/animation instead of plain rectangles
- [ ] Sound effects and music

