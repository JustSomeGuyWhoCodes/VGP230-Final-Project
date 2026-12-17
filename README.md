# AI-Powered Snake — VGP230 Final Project

A C++ Snake game built using raylib for VGP230 — 2D Game Development. The game combines traditional keyboard-controlled Snake with temporary AI-controlled gameplay using Dijkstra's pathfinding algorithm on a weighted grid.

## Gameplay demonstration

![AI-Powered Snake gameplay](gameplay.gif)

[Original gameplay recording (MP4)](gameplay.mp4)

## How to play

Collect yellow fruit to grow the snake and increase the score. Purple fruit also increases the score and length, and activates AI control for 10 seconds. During AI mode, the snake automatically navigates toward yellow fruit. Eating another purple fruit resets the AI timer. When the timer expires, control returns to the player without resetting the game. Avoid the borders and the snake's own body.

| Control | Action |
| --- | --- |
| Arrow keys | Start moving or change direction in human mode |
| P | Pause or resume (also pauses the AI countdown) |
| R | Restart after game over |
| Q | Quit |

## How the AI works

- The grid is represented by a two-dimensional vector of nodes, with four-directional neighbors.
- Randomly generated hotzones assign traversal costs from 1 to 5. White tiles have the lowest cost; darker red tiles have higher costs. Hotzones are not walls.
- Dijkstra's algorithm uses a priority queue ordered by accumulated movement cost (`gCost`). Each candidate cost is calculated as the current cost plus the neighboring node's weight.
- Before each AI movement step, the snake's body cells are marked as blocked and a new route to the regular fruit is calculated. Parent pointers reconstruct the lowest-cost route, and the snake moves toward its first node.
- If no route exists, the AI attempts to move to an unblocked neighboring cell. If none exists, the game ends.
- The calculated route is highlighted during AI mode. The HUD displays the score, current mode, remaining AI time and traversal-cost legend.

## Customizing the game

Change the following settings in the source code and rebuild the project.

| Setting | What to change |
| --- | --- |
| Grid dimensions | Adjust the grid/window configuration associated with `screenWidth`, `screenHeight`, `maxRow` and `maxCol`, keeping the grid bounds consistent. |
| Tile size | `TILE_SIZE` controls the size of each grid cell. |
| Hotzone count | `HOTZONE_COUNT` controls how many random hotzones are generated at the start. |
| Hotzone radius | `HOTZONE_RADIUS` controls how far each hotzone extends from its center. |
| Traversal costs | In `GenerateHotzone()` in `Snake.cpp`, the expression `5 - distance` determines the weight gradient, with a minimum of 1. Update the color mapping and legend if changing the weight range. |
| AI duration | In `Update()` in `Snake.cpp`, change `aiTimer = 10.0f` when the purple fruit is consumed. |
| Movement speed | In `Update()`, change `frameCount % 20 == 0`. A smaller interval makes the snake move more frequently. At the target 60 FPS, 20 frames is approximately one third of a second. |
| HUD height | `UI_HEIGHT` controls the space reserved above the grid. |

## Building and running

1. Clone or download the repository.
2. Open `Snake.sln` in Visual Studio 2022 with the Desktop development with C++ workload installed.
3. Ensure raylib is installed and that the project include and library paths point to your local raylib installation.
4. Build and run the solution (Ctrl+F5).

## Project files

- `Snake/main.cpp` — application entry point.
- `Snake/Snake.h` — game class declarations and configuration.
- `Snake/Snake.cpp` — gameplay, rendering, fruit spawning, hotzones, AI pathfinding and game-state management.
- `Snake/Node.h` — grid node representation.
- `Snake.sln` — Visual Studio solution.
