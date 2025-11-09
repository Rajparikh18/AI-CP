# True 3D Hex Game

A C++17 implementation of Hex game extended to 3 dimensions with AI opponents and 3D visualization.

## What is True 3D Hex?

Unlike traditional 2D Hex (flat board), this game uses a **3-dimensional hexagonal grid**:
- Multiple layers stacked vertically
- Each hex cell has **12 neighbors** (6 in same layer, 3 above, 3 below)
- Players must connect opposite faces of the 3D cube
- Much more complex strategy!

## Game Rules

### Board Structure
- **3D Grid**: Width × Height × Depth hexagonal cells
- Default: 7×7×7 = 343 cells
- Visualized as stacked hexagonal layers

### Players
- **Red Player**: Connects FRONT face to BACK face
- **Blue Player**: Connects TOP face to BOTTOM face
- Players alternate placing stones

### Winning
- First player to create a continuous path connecting their two faces wins
- Path can go through any layer (true 3D connectivity)

## Features

✅ **True 3D Hex Grid** - Cubic coordinate system  
✅ **3D Pathfinding** - BFS/A* through 3D space  
✅ **AI Opponents** - Minimax + Monte Carlo for 3D  
✅ **3D Visualization** - OpenGL rendering with layer view  
✅ **Multiple Modes** - Human vs Human, Human vs AI, AI vs AI  
✅ **Adjustable Difficulty** - Easy, Medium, Hard AI  
✅ **Layer Navigation** - View different Z-layers interactively  

## Quick Start

### Simple Setup (Windows)

1. **Run the auto-setup script:**
   ```powershell
   .\setup-easy.ps1
   ```
   This will download everything automatically!

2. **Build:**
   ```powershell
   .\build-simple.bat
   ```

3. **Run:**
   ```
   bin\3DHexGame.exe
   ```

That's it! No manual downloads needed.

## 3D Hex Coordinates

Uses **cubic coordinates** (q, r, s) where q + r + s = 0:
- `q`: X-axis (column)
- `r`: Y-axis (row)  
- `s`: Z-axis (layer/height)

Each hex has up to 12 neighbors in 3D space.

## Controls

- **Left Click**: Place stone on highlighted hex
- **Right Drag**: Rotate 3D view
- **Mouse Wheel**: Zoom in/out
- **Up/Down Arrow**: Change visible layer
- **Space**: Toggle layer view mode
- **U**: Undo last move
- **ESC**: Quit

## AI Strategy

The AI evaluates 3D positions using:
1. **3D Connectivity Score**: Distance to goal face through 3D space
2. **Bridge Detection**: Identify key connection points in 3D
3. **Layer Control**: Value controlling central layers
4. **Minimax**: Search game tree with 3D heuristics
5. **Monte Carlo**: Random 3D playouts to estimate win probability

## Project Structure

```
True3DHexGame/
├── src/
│   ├── main.cpp              # Entry point
│   ├── core/
│   │   ├── HexGrid3D.cpp     # 3D hex grid management
│   │   ├── GameState.cpp     # Game logic
│   │   └── Player.cpp        # Player management
│   ├── ai/
│   │   ├── AI3D.cpp          # 3D AI algorithms
│   │   └── PathSearch3D.cpp  # 3D pathfinding
│   └── render/
│       ├── Renderer3D.cpp    # OpenGL 3D rendering
│       └── Camera3D.cpp      # 3D camera controls
├── include/                   # Headers
├── assets/shaders/           # GLSL shaders
└── README.md
```

## Building from Source

See `BUILD.md` for detailed instructions.

## Technical Details

- **Language**: C++17
- **Graphics**: OpenGL 3.3 Core
- **Window**: GLFW 3.3.8
- **Build**: CMake 3.15+
- **Compiler**: MSVC, GCC, or Clang

## License

MIT License - Free for educational use.

---

**Enjoy the challenge of 3D Hex strategy!** 🎲🔷🔴
