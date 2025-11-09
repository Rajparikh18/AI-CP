#include "core/HexGrid3D.h"
#include "ai/AI3D.h"
#include "ai/PathSearch3D.h"
#include "Constants.h"
#include <iostream>
#include <memory>
#include <chrono>

using namespace Hex3D;

class GameManager {
public:
    GameManager() 
        : m_grid(DEFAULT_GRID_SIZE)
        , m_currentPlayer(Player::RED)
        , m_winner(Player::NONE)
        , m_gameMode(GameMode::HUMAN_VS_HUMAN)
    {}
    
    void run() {
        std::cout << "\n";
        std::cout << "================================================\n";
        std::cout << "     TRUE 3D HEX GAME - Console Version\n";
        std::cout << "================================================\n\n";
        
        showMenu();
        
        std::cout << "\nGame started! Grid size: " << m_grid.getSize() << "x" 
                  << m_grid.getSize() << "x" << m_grid.getSize() << "\n\n";
        
        std::cout << "Rules:\n";
        std::cout << "  - RED connects FRONT (q=0) to BACK (q=" << (m_grid.getSize()-1) << ")\n";
        std::cout << "  - BLUE connects TOP (s=" << (m_grid.getSize()-1) << ") to BOTTOM (s=0)\n";
        std::cout << "  - Enter coordinates as: q r s (e.g., '3 3 3')\n\n";
        
        gameLoop();
    }
    
private:
    HexGrid3D m_grid;
    Player m_currentPlayer;
    Player m_winner;
    GameMode m_gameMode;
    std::unique_ptr<AI3D> m_redAI;
    std::unique_ptr<AI3D> m_blueAI;
    
    void showMenu() {
        std::cout << "Select game mode:\n";
        std::cout << "1. Human vs Human\n";
        std::cout << "2. Human vs AI\n";
        std::cout << "3. AI vs AI\n";
        std::cout << "Choice (1-3): ";
        
        int choice;
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                m_gameMode = GameMode::HUMAN_VS_HUMAN;
                break;
            case 2:
                m_gameMode = GameMode::HUMAN_VS_AI;
                setupAI(false, true);
                break;
            case 3:
                m_gameMode = GameMode::AI_VS_AI;
                setupAI(true, true);
                break;
            default:
                m_gameMode = GameMode::HUMAN_VS_HUMAN;
                break;
        }
    }
    
    void setupAI(bool redIsAI, bool blueIsAI) {
        if (redIsAI) {
            std::cout << "\nRed AI difficulty (1=Easy, 2=Medium, 3=Hard): ";
            int diff;
            std::cin >> diff;
            Difficulty d = (diff == 1) ? Difficulty::EASY : 
                          (diff == 3) ? Difficulty::HARD : Difficulty::MEDIUM;
            m_redAI = std::make_unique<AI3D>(Player::RED, d);
        }
        
        if (blueIsAI) {
            std::cout << "Blue AI difficulty (1=Easy, 2=Medium, 3=Hard): ";
            int diff;
            std::cin >> diff;
            Difficulty d = (diff == 1) ? Difficulty::EASY : 
                          (diff == 3) ? Difficulty::HARD : Difficulty::MEDIUM;
            m_blueAI = std::make_unique<AI3D>(Player::BLUE, d);
        }
    }
    
    void gameLoop() {
        while (m_winner == Player::NONE && !m_grid.isFull()) {
            printGameState();
            
            bool isAI = (m_currentPlayer == Player::RED && m_redAI) ||
                       (m_currentPlayer == Player::BLUE && m_blueAI);
            
            if (isAI) {
                handleAIMove();
            } else {
                handleHumanMove();
            }
            
            checkWinner();
            
            if (m_winner == Player::NONE) {
                m_currentPlayer = (m_currentPlayer == Player::RED) ? Player::BLUE : Player::RED;
            }
        }
        
        printGameOver();
    }
    
    void printGameState() {
        std::cout << "\n========================================\n";
        std::cout << "Turn: " << (m_currentPlayer == Player::RED ? "RED" : "BLUE") << "\n";
        std::cout << "Moves made: " << m_grid.getMoveCount() << "\n";
        std::cout << "Empty cells: " << m_grid.getEmptyCells().size() << "\n";
        std::cout << "========================================\n";
    }
    
    void handleHumanMove() {
        std::cout << "\nEnter move (q r s): ";
        int q, r, s;
        std::cin >> q >> r >> s;
        
        HexCoord3D coord(q, r, s);
        
        if (m_grid.makeMove(coord, m_currentPlayer)) {
            std::cout << "Move accepted: (" << q << ", " << r << ", " << s << ")\n";
        } else {
            std::cout << "Invalid move! Try again.\n";
            handleHumanMove();
        }
    }
    
    void handleAIMove() {
        std::cout << "\nAI is thinking...\n";
        
        auto start = std::chrono::high_resolution_clock::now();
        
        HexCoord3D move;
        if (m_currentPlayer == Player::RED && m_redAI) {
            move = m_redAI->calculateMove(m_grid);
        } else if (m_currentPlayer == Player::BLUE && m_blueAI) {
            move = m_blueAI->calculateMove(m_grid);
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        float thinkTime = std::chrono::duration<float>(end - start).count();
        
        if (m_grid.makeMove(move, m_currentPlayer)) {
            std::cout << "AI played: (" << move.q << ", " << move.r << ", " << move.s << ")";
            std::cout << " (think time: " << thinkTime << "s)\n";
        }
        
        // Brief pause for readability (removed sleep for compatibility)
    }
    
    void checkWinner() {
        if (PathSearch3D::hasWinningPath(m_grid, Player::RED)) {
            m_winner = Player::RED;
        } else if (PathSearch3D::hasWinningPath(m_grid, Player::BLUE)) {
            m_winner = Player::BLUE;
        }
    }
    
    void printGameOver() {
        std::cout << "\n";
        std::cout << "================================================\n";
        std::cout << "                GAME OVER!\n";
        std::cout << "================================================\n";
        
        if (m_winner == Player::RED) {
            std::cout << "          🔴 RED WINS! 🔴\n";
        } else if (m_winner == Player::BLUE) {
            std::cout << "          🔵 BLUE WINS! 🔵\n";
        } else {
            std::cout << "              DRAW!\n";
        }
        
        std::cout << "================================================\n";
        std::cout << "\nTotal moves: " << m_grid.getMoveCount() << "\n";
    }
};

int main() {
    try {
        GameManager game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
