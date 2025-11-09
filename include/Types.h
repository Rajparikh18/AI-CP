#pragma once

#include <cstdint>
#include <vector>
#include <array>
#include <cmath>
#include <functional>

namespace Hex3D {

// Player representation
enum class Player : uint8_t {
    NONE = 0,
    RED = 1,   // Connects FRONT to BACK face
    BLUE = 2   // Connects TOP to BOTTOM face
};

// AI difficulty levels
enum class Difficulty {
    EASY,    // Shallow search, fewer simulations
    MEDIUM,  // Moderate depth
    HARD     // Deep search, many simulations
};

// Game mode
enum class GameMode {
    HUMAN_VS_HUMAN,
    HUMAN_VS_AI,
    AI_VS_AI
};

// 3D Hex coordinate (cubic coordinate system)
// Constraint: q + r + s = 0 for valid hex coordinates
struct HexCoord3D {
    int q; // X-axis
    int r; // Y-axis
    int s; // Z-axis (layer)
    
    HexCoord3D() : q(0), r(0), s(0) {}
    HexCoord3D(int q_, int r_, int s_) : q(q_), r(r_), s(s_) {}
    
    bool operator==(const HexCoord3D& other) const {
        return q == other.q && r == other.r && s == other.s;
    }
    
    bool operator!=(const HexCoord3D& other) const {
        return !(*this == other);
    }
    
    // Manhattan distance in 3D hex space
    int distance(const HexCoord3D& other) const {
        return (std::abs(q - other.q) + std::abs(r - other.r) + std::abs(s - other.s)) / 2;
    }
    
    struct Hash {
        size_t operator()(const HexCoord3D& coord) const {
            size_t h1 = std::hash<int>()(coord.q);
            size_t h2 = std::hash<int>()(coord.r);
            size_t h3 = std::hash<int>()(coord.s);
            return h1 ^ (h2 << 1) ^ (h3 << 2);
        }
    };
};

// Game move
struct Move {
    HexCoord3D coord;
    Player player;
    
    Move() : player(Player::NONE) {}
    Move(const HexCoord3D& c, Player p) : coord(c), player(p) {}
};

// 3D Vector for rendering
struct Vec3 {
    float x, y, z;
    
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    
    Vec3 operator+(const Vec3& other) const {
        return Vec3(x + other.x, y + other.y, z + other.z);
    }
    
    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }
    
    Vec3 operator*(float scalar) const {
        return Vec3(x * scalar, y * scalar, z * scalar);
    }
    
    float length() const {
        return std::sqrt(x*x + y*y + z*z);
    }
    
    Vec3 normalize() const {
        float len = length();
        return len > 0.0f ? Vec3(x/len, y/len, z/len) : Vec3(0, 0, 0);
    }
    
    // Cross product
    Vec3 cross(const Vec3& other) const {
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }
    
    // Dot product
    float dot(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// 3D Camera
struct Camera3D {
    Vec3 position;
    Vec3 target;
    Vec3 up;
    float fov;
    float yaw;
    float pitch;
    float distance;
    
    Camera3D() 
        : position(0, 10, 20)
        , target(0, 0, 0)
        , up(0, 1, 0)
        , fov(45.0f)
        , yaw(0.0f)
        , pitch(-30.0f)
        , distance(25.0f)
    {}
};

// Face directions for 3D Hex
enum class Face {
    FRONT,   // RED starts
    BACK,    // RED goal
    TOP,     // BLUE starts
    BOTTOM,  // BLUE goal
    LEFT,
    RIGHT
};

} // namespace Hex3D
