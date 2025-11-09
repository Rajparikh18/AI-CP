#include "AI3D.h"
#include "PathSearch3D.h"
#include "../core/HexGrid3D.h"
#include "Constants.h"
#include <algorithm>
#include <limits>

namespace Hex3D {

AI3D::AI3D(Player color, Difficulty difficulty)
    : m_color(color)
    , m_difficulty(difficulty)
{
    // Set depth and simulations based on difficulty
    switch (difficulty) {
        case Difficulty::EASY:
            m_depth = AI_EASY_DEPTH;
            m_simulations = AI_EASY_SIMS;
            break;
        case Difficulty::MEDIUM:
            m_depth = AI_MEDIUM_DEPTH;
            m_simulations = AI_MEDIUM_SIMS;
            break;
        case Difficulty::HARD:
            m_depth = AI_HARD_DEPTH;
            m_simulations = AI_HARD_SIMS;
            break;
    }
    
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    m_rng.seed(static_cast<unsigned int>(seed));
}

void AI3D::setDifficulty(Difficulty difficulty) {
    m_difficulty = difficulty;
    // Update depth and simulations
    AI3D temp(m_color, difficulty);
    m_depth = temp.m_depth;
    m_simulations = temp.m_simulations;
}

HexCoord3D AI3D::calculateMove(const HexGrid3D& grid) {
    std::vector<HexCoord3D> emptyCells = grid.getEmptyCells();
    
    if (emptyCells.empty()) {
        return HexCoord3D(-1, -1, -1);
    }
    
    // First move: play in center of grid
    if (grid.getMoveCount() == 0) {
        int center = grid.getSize() / 2;
        return HexCoord3D(center, center, center);
    }
    
    // Use combination of Minimax and Monte Carlo
    HexGrid3D gridCopy = grid;
    auto mmResult = minimax(gridCopy, m_depth, 
                           -std::numeric_limits<float>::infinity(),
                           std::numeric_limits<float>::infinity(),
                           true);
    
    return mmResult.move;
}

AI3D::MinimaxResult AI3D::minimax(HexGrid3D& grid, int depth, float alpha, float beta, bool isMaximizing) {
    Player currentPlayer = isMaximizing ? m_color : (m_color == Player::RED ? Player::BLUE : Player::RED);
    
    // Terminal conditions
    if (PathSearch3D::hasWinningPath(grid, m_color)) {
        return {HexCoord3D(-1, -1, -1), 10000.0f};
    }
    if (PathSearch3D::hasWinningPath(grid, currentPlayer == Player::RED ? Player::BLUE : Player::RED)) {
        return {HexCoord3D(-1, -1, -1), -10000.0f};
    }
    
    if (depth == 0 || grid.isFull()) {
        return {HexCoord3D(-1, -1, -1), evaluatePosition(grid)};
    }
    
    std::vector<HexCoord3D> moves = grid.getEmptyCells();
    if (moves.empty()) {
        return {HexCoord3D(-1, -1, -1), evaluatePosition(grid)};
    }
    
    // Limit search width for 3D (too many moves!)
    if (moves.size() > 30) {
        std::shuffle(moves.begin(), moves.end(), m_rng);
        moves.resize(30);
    }
    
    HexCoord3D bestMove = moves[0];
    float bestScore = isMaximizing ? -std::numeric_limits<float>::infinity() 
                                   : std::numeric_limits<float>::infinity();
    
    for (const auto& move : moves) {
        grid.makeMove(move, currentPlayer);
        auto result = minimax(grid, depth - 1, alpha, beta, !isMaximizing);
        grid.undoMove();
        
        if (isMaximizing) {
            if (result.score > bestScore) {
                bestScore = result.score;
                bestMove = move;
            }
            alpha = std::max(alpha, bestScore);
        } else {
            if (result.score < bestScore) {
                bestScore = result.score;
                bestMove = move;
            }
            beta = std::min(beta, bestScore);
        }
        
        if (beta <= alpha) break;
    }
    
    return {bestMove, bestScore};
}

float AI3D::evaluatePosition(const HexGrid3D& grid) {
    Player opponent = (m_color == Player::RED) ? Player::BLUE : Player::RED;
    
    float aiConn = static_cast<float>(PathSearch3D::calculateConnectivity3D(grid, m_color));
    float oppConn = static_cast<float>(PathSearch3D::calculateConnectivity3D(grid, opponent));
    
    int aiBridges = PathSearch3D::countBridges3D(grid, m_color);
    int oppBridges = PathSearch3D::countBridges3D(grid, opponent);
    
    return (oppConn - aiConn) + (aiBridges - oppBridges) * 2.0f;
}

AI3D::MonteCarloResult AI3D::monteCarloSearch(const HexGrid3D& grid) {
    std::vector<HexCoord3D> moves = grid.getEmptyCells();
    
    if (moves.empty()) {
        return {HexCoord3D(-1, -1, -1), 0.0f};
    }
    
    if (moves.size() > 20) {
        std::shuffle(moves.begin(), moves.end(), m_rng);
        moves.resize(20);
    }
    
    HexCoord3D bestMove = moves[0];
    float bestWinRate = 0.0f;
    
    for (const auto& move : moves) {
        int wins = 0;
        
        for (int sim = 0; sim < m_simulations; ++sim) {
            HexGrid3D simGrid = grid;
            simGrid.makeMove(move, m_color);
            
            Player winner = simulatePlayout(simGrid, m_color == Player::RED ? Player::BLUE : Player::RED);
            if (winner == m_color) {
                ++wins;
            }
        }
        
        float winRate = static_cast<float>(wins) / m_simulations;
        
        if (winRate > bestWinRate) {
            bestWinRate = winRate;
            bestMove = move;
        }
    }
    
    return {bestMove, bestWinRate};
}

Player AI3D::simulatePlayout(HexGrid3D& grid, Player currentPlayer) {
    int maxMoves = 100;
    int moves = 0;
    
    while (!grid.isFull() && moves < maxMoves) {
        if (PathSearch3D::hasWinningPath(grid, Player::RED)) {
            return Player::RED;
        }
        if (PathSearch3D::hasWinningPath(grid, Player::BLUE)) {
            return Player::BLUE;
        }
        
        HexCoord3D move = getRandomMove(grid);
        if (move.q == -1) break;
        
        grid.makeMove(move, currentPlayer);
        currentPlayer = (currentPlayer == Player::RED) ? Player::BLUE : Player::RED;
        ++moves;
    }
    
    return Player::NONE;
}

HexCoord3D AI3D::getRandomMove(const HexGrid3D& grid) {
    std::vector<HexCoord3D> moves = grid.getEmptyCells();
    
    if (moves.empty()) {
        return HexCoord3D(-1, -1, -1);
    }
    
    std::uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
    return moves[dist(m_rng)];
}

} // namespace Hex3D
