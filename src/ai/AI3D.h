#pragma once

#include "Types.h"
#include "HexGrid3D.h"
#include <random>
#include <chrono>

namespace Hex3D {

/**
 * @brief AI for 3D Hex using Minimax + Monte Carlo
 */
class AI3D {
public:
    AI3D(Player color, Difficulty difficulty);
    ~AI3D() = default;
    
    HexCoord3D calculateMove(const HexGrid3D& grid);
    void setDifficulty(Difficulty difficulty);
    
private:
    Player m_color;
    Difficulty m_difficulty;
    int m_depth;
    int m_simulations;
    std::mt19937 m_rng;
    
    struct MinimaxResult {
        HexCoord3D move;
        float score;
    };
    
    MinimaxResult minimax(HexGrid3D& grid, int depth, float alpha, float beta, bool isMaximizing);
    float evaluatePosition(const HexGrid3D& grid);
    
    struct MonteCarloResult {
        HexCoord3D move;
        float winRate;
    };
    
    MonteCarloResult monteCarloSearch(const HexGrid3D& grid);
    Player simulatePlayout(HexGrid3D& grid, Player currentPlayer);
    HexCoord3D getRandomMove(const HexGrid3D& grid);
};

} // namespace Hex3D
