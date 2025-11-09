#pragma once

#include <cmath>

namespace Hex3D {

// Board configuration (3D grid dimensions)
constexpr int DEFAULT_GRID_SIZE = 7;  // 7x7x7 grid
constexpr int MIN_GRID_SIZE = 5;
constexpr int MAX_GRID_SIZE = 11;

// Hex geometry constants (for flat-top hexagons)
constexpr float HEX_SIZE = 0.8f;
constexpr float HEX_HEIGHT = 0.3f;
constexpr float LAYER_SPACING = 2.5f;  // Vertical spacing between layers

// Hex grid spacing
constexpr float HEX_WIDTH = HEX_SIZE * 2.0f;
constexpr float HEX_VERT_DIST = HEX_SIZE * 1.732f;  // sqrt(3)
constexpr float HEX_HORIZ_DIST = HEX_SIZE * 1.5f;

// Stone rendering
constexpr float STONE_RADIUS = 0.35f;
constexpr float STONE_HEIGHT = 0.5f;

// Colors (RGB)
constexpr float COLOR_RED[3] = {0.95f, 0.2f, 0.2f};
constexpr float COLOR_BLUE[3] = {0.2f, 0.5f, 0.95f};
constexpr float COLOR_GRAY[3] = {0.65f, 0.65f, 0.7f};
constexpr float COLOR_HIGHLIGHT[3] = {1.0f, 1.0f, 0.3f};
constexpr float COLOR_LAYER_TINT[3] = {0.85f, 0.85f, 0.95f};

// Rendering
constexpr int WINDOW_WIDTH = 1400;
constexpr int WINDOW_HEIGHT = 900;
constexpr float CAMERA_ROTATE_SPEED = 0.3f;
constexpr float CAMERA_ZOOM_SPEED = 2.0f;
constexpr float MOUSE_SENSITIVITY = 0.15f;

// Game constants
constexpr float AI_MOVE_DELAY = 0.5f;
constexpr int MAX_UNDO_STACK = 200;

// AI constants
constexpr int AI_EASY_DEPTH = 2;
constexpr int AI_EASY_SIMS = 50;
constexpr int AI_MEDIUM_DEPTH = 3;
constexpr int AI_MEDIUM_SIMS = 150;
constexpr int AI_HARD_DEPTH = 4;
constexpr int AI_HARD_SIMS = 400;

// 3D Hex has 12 neighbors: 6 in same layer, 3 above, 3 below
// Direction vectors for neighbors in cubic coordinates
constexpr int HEX_3D_DIRECTIONS[12][3] = {
    // Same layer (6 neighbors)
    {1, -1, 0}, {1, 0, -1}, {0, 1, -1},
    {-1, 1, 0}, {-1, 0, 1}, {0, -1, 1},
    // Layer above (3 neighbors)
    {0, 0, 1}, {1, -1, 1}, {-1, 0, 1},
    // Layer below (3 neighbors)
    {0, 0, -1}, {-1, 1, -1}, {1, 0, -1}
};

} // namespace Hex3D
