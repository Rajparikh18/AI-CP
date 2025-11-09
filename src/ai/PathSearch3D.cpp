#include "PathSearch3D.h"
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <limits>

namespace Hex3D {

bool PathSearch3D::hasWinningPath(const HexGrid3D& grid, Player player) {
    if (player == Player::NONE) return false;
    
    // Get start and goal faces based on player
    std::vector<HexCoord3D> startFace, goalFace;
    
    if (player == Player::RED) {
        startFace = grid.getFrontFace();  // q = 0
        goalFace = grid.getBackFace();    // q = size-1
    } else {
        startFace = grid.getTopFace();    // s = size-1
        goalFace = grid.getBottomFace();  // s = 0
    }
    
    // BFS from all occupied cells on start face
    for (const auto& start : startFace) {
        if (grid.getCell(start) != player) continue;
        
        std::queue<HexCoord3D> queue;
        std::unordered_set<HexCoord3D, HexCoord3D::Hash> visited;
        
        queue.push(start);
        visited.insert(start);
        
        while (!queue.empty()) {
            HexCoord3D current = queue.front();
            queue.pop();
            
            // Check if we reached goal face
            bool reachedGoal = false;
            if (player == Player::RED) {
                reachedGoal = grid.isOnBackFace(current);
            } else {
                reachedGoal = grid.isOnBottomFace(current);
            }
            
            if (reachedGoal) {
                return true;  // Found winning path!
            }
            
            // Explore all 12 neighbors in 3D
            for (const auto& neighbor : grid.getNeighbors(current)) {
                if (grid.getCell(neighbor) == player && 
                    visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    queue.push(neighbor);
                }
            }
        }
    }
    
    return false;
}

std::vector<HexCoord3D> PathSearch3D::findPath3D(
    const HexGrid3D& grid,
    const HexCoord3D& start,
    const HexCoord3D& goal,
    Player player,
    bool* success
) {
    if (grid.getCell(start) != player || grid.getCell(goal) != player) {
        if (success) *success = false;
        return std::vector<HexCoord3D>();
    }
    
    std::queue<HexCoord3D> queue;
    std::unordered_map<HexCoord3D, HexCoord3D, HexCoord3D::Hash> parent;
    std::unordered_set<HexCoord3D, HexCoord3D::Hash> visited;
    
    queue.push(start);
    visited.insert(start);
    
    while (!queue.empty()) {
        HexCoord3D current = queue.front();
        queue.pop();
        
        if (current == goal) {
            // Reconstruct path
            std::vector<HexCoord3D> path;
            HexCoord3D node = goal;
            while (!(node == start)) {
                path.push_back(node);
                node = parent[node];
            }
            path.push_back(start);
            std::reverse(path.begin(), path.end());
            if (success) *success = true;
            return path;
        }
        
        for (const auto& neighbor : grid.getNeighbors(current)) {
            if (grid.getCell(neighbor) == player && 
                visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                parent[neighbor] = current;
                queue.push(neighbor);
            }
        }
    }
    
    if (success) *success = false;
    return std::vector<HexCoord3D>();
}

int PathSearch3D::calculateConnectivity3D(const HexGrid3D& grid, Player player) {
    // Calculate minimum distance from any player cell to goal face through 3D space
    std::vector<HexCoord3D> playerCells = grid.getOccupiedCells(player);
    std::vector<HexCoord3D> goalFace;
    
    if (player == Player::RED) {
        goalFace = grid.getBackFace();
    } else {
        goalFace = grid.getBottomFace();
    }
    
    if (playerCells.empty()) {
        return grid.getSize() * 3;  // Maximum distance in 3D
    }
    
    int minDistance = std::numeric_limits<int>::max();
    
    for (const auto& cell : playerCells) {
        for (const auto& goal : goalFace) {
            int dist = heuristic3D(cell, goal);
            minDistance = std::min(minDistance, dist);
        }
    }
    
    return minDistance;
}

int PathSearch3D::countBridges3D(const HexGrid3D& grid, Player player) {
    // Count cells that connect different regions (simplified bridge detection)
    int bridgeCount = 0;
    std::vector<HexCoord3D> playerCells = grid.getOccupiedCells(player);
    
    for (const auto& cell : playerCells) {
        std::vector<HexCoord3D> neighbors = grid.getNeighbors(cell);
        int connectedNeighbors = 0;
        
        for (const auto& neighbor : neighbors) {
            if (grid.getCell(neighbor) == player) {
                ++connectedNeighbors;
            }
        }
        
        // Cell with many connections is likely a bridge
        if (connectedNeighbors >= 4) {
            ++bridgeCount;
        }
    }
    
    return bridgeCount;
}

int PathSearch3D::heuristic3D(const HexCoord3D& a, const HexCoord3D& b) {
    // 3D Manhattan distance for hex grid
    return (std::abs(a.q - b.q) + std::abs(a.r - b.r) + std::abs(a.s - b.s)) / 2;
}

} // namespace Hex3D
