#pragma once

#include "Types.h"
#include "Constants.h"
#include <unordered_map>
#include <vector>

namespace Hex3D {

/**
 * @brief Manages a 3D hexagonal grid using cubic coordinates
 * 
 * Grid dimensions: width × height × depth
 * Each cell has up to 12 neighbors (6 same layer, 3 above, 3 below)
 */
class HexGrid3D {
public:
    explicit HexGrid3D(int size = DEFAULT_GRID_SIZE);
    ~HexGrid3D() = default;
    
    // Grid management
    void reset();
    int getSize() const { return m_size; }
    
    // Move operations
    bool isValidCoord(const HexCoord3D& coord) const;
    bool isOccupied(const HexCoord3D& coord) const;
    bool makeMove(const HexCoord3D& coord, Player player);
    void undoMove();
    
    // Grid queries
    Player getCell(const HexCoord3D& coord) const;
    std::vector<HexCoord3D> getEmptyCells() const;
    std::vector<HexCoord3D> getNeighbors(const HexCoord3D& coord) const;
    std::vector<HexCoord3D> getOccupiedCells(Player player) const;
    
    // Face queries (for win detection)
    std::vector<HexCoord3D> getFrontFace() const;   // RED starts
    std::vector<HexCoord3D> getBackFace() const;    // RED goal
    std::vector<HexCoord3D> getTopFace() const;     // BLUE starts
    std::vector<HexCoord3D> getBottomFace() const;  // BLUE goal
    
    bool isOnFrontFace(const HexCoord3D& coord) const;
    bool isOnBackFace(const HexCoord3D& coord) const;
    bool isOnTopFace(const HexCoord3D& coord) const;
    bool isOnBottomFace(const HexCoord3D& coord) const;
    
    // Move history
    const std::vector<Move>& getMoveHistory() const { return m_moveHistory; }
    bool canUndo() const { return !m_moveHistory.empty(); }
    int getMoveCount() const { return static_cast<int>(m_moveHistory.size()); }
    
    // Coordinate conversion for rendering
    Vec3 hexToWorld(const HexCoord3D& coord) const;
    HexCoord3D worldToHex(const Vec3& world, int currentLayer = -1, bool* success = nullptr) const;
    
    // Utility
    bool isFull() const;

private:
    int m_size;  // Grid is size × size × size
    std::unordered_map<HexCoord3D, Player, HexCoord3D::Hash> m_grid;
    std::vector<Move> m_moveHistory;
    
    // Helper to check if coord is within grid bounds
    bool isInBounds(const HexCoord3D& coord) const;
};

} // namespace Hex3D
