#include "HexGrid3D.h"
#include <algorithm>
#include <cmath>

namespace Hex3D {

// Helper for C++14 compatibility
template<typename T>
constexpr const T& clamp(const T& v, const T& lo, const T& hi) {
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

HexGrid3D::HexGrid3D(int size)
    : m_size(clamp(size, MIN_GRID_SIZE, MAX_GRID_SIZE))
{
    reset();
}

void HexGrid3D::reset() {
    m_grid.clear();
    m_moveHistory.clear();
    
    // Initialize all valid 3D hex cells
    // In cubic coordinates, q + r + s = 0
    for (int layer = 0; layer < m_size; ++layer) {
        for (int q = 0; q < m_size; ++q) {
            for (int r = 0; r < m_size; ++r) {
                int s = layer;
                HexCoord3D coord(q, r, s);
                m_grid[coord] = Player::NONE;
            }
        }
    }
}

bool HexGrid3D::isInBounds(const HexCoord3D& coord) const {
    return coord.q >= 0 && coord.q < m_size &&
           coord.r >= 0 && coord.r < m_size &&
           coord.s >= 0 && coord.s < m_size;
}

bool HexGrid3D::isValidCoord(const HexCoord3D& coord) const {
    return isInBounds(coord);
}

bool HexGrid3D::isOccupied(const HexCoord3D& coord) const {
    if (!isValidCoord(coord)) return false;
    auto it = m_grid.find(coord);
    return it != m_grid.end() && it->second != Player::NONE;
}

bool HexGrid3D::makeMove(const HexCoord3D& coord, Player player) {
    if (!isValidCoord(coord) || isOccupied(coord) || player == Player::NONE) {
        return false;
    }
    
    m_grid[coord] = player;
    m_moveHistory.push_back(Move(coord, player));
    
    // Limit undo stack
    if (m_moveHistory.size() > MAX_UNDO_STACK) {
        m_moveHistory.erase(m_moveHistory.begin());
    }
    
    return true;
}

void HexGrid3D::undoMove() {
    if (m_moveHistory.empty()) return;
    
    Move lastMove = m_moveHistory.back();
    m_moveHistory.pop_back();
    m_grid[lastMove.coord] = Player::NONE;
}

Player HexGrid3D::getCell(const HexCoord3D& coord) const {
    if (!isValidCoord(coord)) return Player::NONE;
    
    auto it = m_grid.find(coord);
    return it != m_grid.end() ? it->second : Player::NONE;
}

std::vector<HexCoord3D> HexGrid3D::getEmptyCells() const {
    std::vector<HexCoord3D> empty;
    empty.reserve(m_size * m_size * m_size);
    
    for (const auto& kv : m_grid) {
        if (kv.second == Player::NONE) {
            empty.push_back(kv.first);
        }
    }
    
    return empty;
}

std::vector<HexCoord3D> HexGrid3D::getNeighbors(const HexCoord3D& coord) const {
    std::vector<HexCoord3D> neighbors;
    neighbors.reserve(12);
    
    for (int i = 0; i < 12; ++i) {
        HexCoord3D neighbor(
            coord.q + HEX_3D_DIRECTIONS[i][0],
            coord.r + HEX_3D_DIRECTIONS[i][1],
            coord.s + HEX_3D_DIRECTIONS[i][2]
        );
        
        if (isValidCoord(neighbor)) {
            neighbors.push_back(neighbor);
        }
    }
    
    return neighbors;
}

std::vector<HexCoord3D> HexGrid3D::getOccupiedCells(Player player) const {
    std::vector<HexCoord3D> occupied;
    
    for (const auto& kv : m_grid) {
        if (kv.second == player) {
            occupied.push_back(kv.first);
        }
    }
    
    return occupied;
}

// RED connects FRONT (q=0) to BACK (q=size-1)
std::vector<HexCoord3D> HexGrid3D::getFrontFace() const {
    std::vector<HexCoord3D> face;
    for (int r = 0; r < m_size; ++r) {
        for (int s = 0; s < m_size; ++s) {
            face.emplace_back(0, r, s);
        }
    }
    return face;
}

std::vector<HexCoord3D> HexGrid3D::getBackFace() const {
    std::vector<HexCoord3D> face;
    for (int r = 0; r < m_size; ++r) {
        for (int s = 0; s < m_size; ++s) {
            face.emplace_back(m_size - 1, r, s);
        }
    }
    return face;
}

// BLUE connects TOP (s=size-1) to BOTTOM (s=0)
std::vector<HexCoord3D> HexGrid3D::getTopFace() const {
    std::vector<HexCoord3D> face;
    for (int q = 0; q < m_size; ++q) {
        for (int r = 0; r < m_size; ++r) {
            face.emplace_back(q, r, m_size - 1);
        }
    }
    return face;
}

std::vector<HexCoord3D> HexGrid3D::getBottomFace() const {
    std::vector<HexCoord3D> face;
    for (int q = 0; q < m_size; ++q) {
        for (int r = 0; r < m_size; ++r) {
            face.emplace_back(q, r, 0);
        }
    }
    return face;
}

bool HexGrid3D::isOnFrontFace(const HexCoord3D& coord) const {
    return coord.q == 0 && isValidCoord(coord);
}

bool HexGrid3D::isOnBackFace(const HexCoord3D& coord) const {
    return coord.q == m_size - 1 && isValidCoord(coord);
}

bool HexGrid3D::isOnTopFace(const HexCoord3D& coord) const {
    return coord.s == m_size - 1 && isValidCoord(coord);
}

bool HexGrid3D::isOnBottomFace(const HexCoord3D& coord) const {
    return coord.s == 0 && isValidCoord(coord);
}

Vec3 HexGrid3D::hexToWorld(const HexCoord3D& coord) const {
    // Convert 3D hex coordinates to world 3D position
    float x = HEX_HORIZ_DIST * coord.q;
    float z = HEX_VERT_DIST * (coord.r + coord.q * 0.5f);
    float y = LAYER_SPACING * coord.s;
    
    // Center the grid
    float centerOffsetX = HEX_HORIZ_DIST * (m_size - 1) * 0.5f;
    float centerOffsetZ = HEX_VERT_DIST * (m_size - 1) * 0.5f;
    float centerOffsetY = LAYER_SPACING * (m_size - 1) * 0.5f;
    
    return Vec3(x - centerOffsetX, y - centerOffsetY, z - centerOffsetZ);
}

HexCoord3D HexGrid3D::worldToHex(const Vec3& world, int currentLayer, bool* success) const {
    // If layer is specified, only check that layer
    int startLayer = (currentLayer >= 0) ? currentLayer : 0;
    int endLayer = (currentLayer >= 0) ? currentLayer + 1 : m_size;
    
    float centerOffsetX = HEX_HORIZ_DIST * (m_size - 1) * 0.5f;
    float centerOffsetZ = HEX_VERT_DIST * (m_size - 1) * 0.5f;
    float centerOffsetY = LAYER_SPACING * (m_size - 1) * 0.5f;
    
    for (int s = startLayer; s < endLayer; ++s) {
        float layerY = LAYER_SPACING * s - centerOffsetY;
        if (std::abs(world.y - layerY) > LAYER_SPACING * 0.6f) continue;
        
        float adjX = world.x + centerOffsetX;
        float adjZ = world.z + centerOffsetZ;
        
        int q = static_cast<int>(std::round(adjX / HEX_HORIZ_DIST));
        int r = static_cast<int>(std::round(adjZ / HEX_VERT_DIST - q * 0.5f));
        
        HexCoord3D coord(q, r, s);
        if (isValidCoord(coord)) {
            if (success) *success = true;
            return coord;
        }
    }
    
    if (success) *success = false;
    return HexCoord3D(0, 0, 0);  // Return invalid coord
}

bool HexGrid3D::isFull() const {
    return getEmptyCells().empty();
}

} // namespace Hex3D
