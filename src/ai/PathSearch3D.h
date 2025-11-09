#pragma once

#include "Types.h"
#include "HexGrid3D.h"
#include <vector>

namespace Hex3D {

/**
 * @brief 3D pathfinding algorithms for True 3D Hex game
 * 
 * Detects winning paths through 3D space and calculates connectivity heuristics
 */
class PathSearch3D {
public:
    PathSearch3D() = default;
    ~PathSearch3D() = default;
    
    /**
     * @brief Check if player has connected their goal faces in 3D
     * RED: front to back, BLUE: top to bottom
     */
    static bool hasWinningPath(const HexGrid3D& grid, Player player);
    
    /**
     * @brief Find 3D path using BFS
     * @return Path vector (empty if no path found), and success flag
     */
    static std::vector<HexCoord3D> findPath3D(
        const HexGrid3D& grid,
        const HexCoord3D& start,
        const HexCoord3D& goal,
        Player player,
        bool* success = nullptr
    );
    
    /**
     * @brief Calculate 3D connectivity score for heuristic evaluation
     * Lower score = better connected to goal
     */
    static int calculateConnectivity3D(const HexGrid3D& grid, Player player);
    
    /**
     * @brief Count bridges (key connection points) in 3D
     */
    static int countBridges3D(const HexGrid3D& grid, Player player);

private:
    static int heuristic3D(const HexCoord3D& a, const HexCoord3D& b);
};

} // namespace Hex3D
