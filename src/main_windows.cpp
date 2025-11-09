#include "graphics/Renderer3D_GDI.h"
#include "core/HexGrid3D.h"
#include "ai/AI3D.h"
#include "ai/PathSearch3D.h"
#include "Constants.h"
#include <windows.h>
#include <memory>
#include <chrono>

using namespace Hex3D;

// Global game state
struct GameState {
    HexGrid3D grid;
    std::unique_ptr<AI3D> ai;
    std::unique_ptr<Renderer3D_GDI> renderer;
    
    Player currentPlayer;
    Player winner;
    GameMode mode;
    Difficulty aiDifficulty;
    int currentLayer;
    bool gameOver;
    
    GameState() 
        : grid(DEFAULT_GRID_SIZE)
        , currentPlayer(Player::RED)
        , winner(Player::NONE)
        , mode(GameMode::HUMAN_VS_AI)
        , aiDifficulty(Difficulty::MEDIUM)
        , currentLayer(3)
        , gameOver(false)
    {
        ai = std::make_unique<AI3D>(Player::BLUE, aiDifficulty);
    }
    
    void reset() {
        grid.reset();
        currentPlayer = Player::RED;
        winner = Player::NONE;
        gameOver = false;
        currentLayer = DEFAULT_GRID_SIZE / 2;
    }
    
    void makeMove(const HexCoord3D& coord) {
        if (gameOver) return;
        
        if (grid.makeMove(coord, currentPlayer)) {
            checkWinner();
            if (!gameOver) {
                switchPlayer();
                
                // AI move if in AI mode and it's AI's turn
                if (mode == GameMode::HUMAN_VS_AI && currentPlayer == Player::BLUE && !gameOver) {
                    // AI will play on next update
                }
            }
        }
    }
    
    void makeAIMove() {
        if (gameOver || currentPlayer != Player::BLUE) return;
        
        HexCoord3D move = ai->calculateMove(grid);
        
        // Validate AI move
        if (!grid.isValidCoord(move) || grid.isOccupied(move)) {
            // AI returned invalid move - should not happen, but handle it
            return;
        }
        
        if (grid.makeMove(move, currentPlayer)) {
            checkWinner();
            if (!gameOver) {
                switchPlayer();
            }
        }
    }
    
    void switchPlayer() {
        currentPlayer = (currentPlayer == Player::RED) ? Player::BLUE : Player::RED;
    }
    
    void checkWinner() {
        if (PathSearch3D::hasWinningPath(grid, Player::RED)) {
            winner = Player::RED;
            gameOver = true;
        } else if (PathSearch3D::hasWinningPath(grid, Player::BLUE)) {
            winner = Player::BLUE;
            gameOver = true;
        }
    }
};

GameState* g_gameState = nullptr;

// Window procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            RECT rect;
            GetClientRect(hwnd, &rect);
            g_gameState = new GameState();
            g_gameState->renderer = std::make_unique<Renderer3D_GDI>(hwnd, rect.right, rect.bottom);
            g_gameState->renderer->setVisibleLayer(g_gameState->currentLayer);
            
            // Timer for AI moves
            SetTimer(hwnd, 1, 1000, NULL);  // Check every second for AI turn
            return 0;
        }
        
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            delete g_gameState;
            PostQuitMessage(0);
            return 0;
            
        case WM_SIZE: {
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            if (g_gameState && g_gameState->renderer) {
                g_gameState->renderer->resize(width, height);
            }
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            
            if (g_gameState && g_gameState->renderer) {
                g_gameState->renderer->beginFrame();
                g_gameState->renderer->clear(RGB(30, 30, 40));
                g_gameState->renderer->drawGrid(g_gameState->grid);
                g_gameState->renderer->drawGameInfo(g_gameState->grid, 
                    g_gameState->currentPlayer, 
                    g_gameState->grid.getMoveCount());
                
                // Show winner message
                if (g_gameState->gameOver) {
                    const char* winnerText = (g_gameState->winner == Player::RED) 
                        ? "RED WINS!" : "BLUE WINS!";
                    COLORREF winnerColor = (g_gameState->winner == Player::RED)
                        ? RGB(255, 100, 100) : RGB(100, 150, 255);
                    
                    RECT rect;
                    GetClientRect(hwnd, &rect);
                    int centerX = rect.right / 2 - 60;
                    int centerY = rect.bottom / 2;
                    
                    HDC memDC = g_gameState->renderer->getMemoryDC();
                    
                    // Draw background box
                    HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
                    RECT msgRect = {centerX - 20, centerY - 20, centerX + 140, centerY + 40};
                    FillRect(memDC, &msgRect, brush);
                    DeleteObject(brush);
                    
                    // Draw winner text
                    SetTextColor(memDC, winnerColor);
                    SetBkMode(memDC, TRANSPARENT);
                    HFONT font = CreateFontA(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial");
                    HFONT oldFont = (HFONT)SelectObject(memDC, font);
                    TextOutA(memDC, centerX, centerY, winnerText, strlen(winnerText));
                    SelectObject(memDC, oldFont);
                    DeleteObject(font);
                    
                    // Show restart instruction
                    SetTextColor(memDC, RGB(200, 200, 200));
                    TextOutA(memDC, centerX - 40, centerY + 50, 
                        "Press 'N' for new game", 23);
                }
                
                g_gameState->renderer->endFrame();
            }
            
            EndPaint(hwnd, &ps);
            return 0;
        }
        
        case WM_LBUTTONDOWN: {
            if (g_gameState && !g_gameState->gameOver) {
                // Only allow human to move on RED's turn
                if (g_gameState->currentPlayer != Player::RED) {
                    MessageBeep(MB_ICONHAND);  // Beep if not your turn
                    return 0;
                }
                
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                
                HexCoord3D coord = g_gameState->renderer->screenToHex(x, y, g_gameState->currentLayer);
                if (coord.q >= 0 && coord.r >= 0 && coord.s >= 0) {
                    if (g_gameState->grid.isValidCoord(coord) && !g_gameState->grid.isOccupied(coord)) {
                        g_gameState->makeMove(coord);
                        InvalidateRect(hwnd, NULL, FALSE);
                    } else {
                        MessageBeep(MB_ICONHAND);  // Beep if invalid move
                    }
                }
            }
            return 0;
        }
        
        case WM_KEYDOWN: {
            if (!g_gameState) return 0;
            
            switch (wParam) {
                case VK_LEFT:
                    g_gameState->renderer->rotateCamera(-5.0f, 0);
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case VK_RIGHT:
                    g_gameState->renderer->rotateCamera(5.0f, 0);
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case VK_UP:
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        // Ctrl+Up = pitch up
                        g_gameState->renderer->rotateCamera(0, 5.0f);
                    } else {
                        // Up = next layer
                        g_gameState->currentLayer++;
                        if (g_gameState->currentLayer >= g_gameState->grid.getSize())
                            g_gameState->currentLayer = g_gameState->grid.getSize() - 1;
                        g_gameState->renderer->setVisibleLayer(g_gameState->currentLayer);
                    }
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case VK_DOWN:
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        // Ctrl+Down = pitch down
                        g_gameState->renderer->rotateCamera(0, -5.0f);
                    } else {
                        // Down = prev layer
                        g_gameState->currentLayer--;
                        if (g_gameState->currentLayer < 0)
                            g_gameState->currentLayer = 0;
                        g_gameState->renderer->setVisibleLayer(g_gameState->currentLayer);
                    }
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case VK_OEM_PLUS:  // + key
                case VK_ADD:
                    g_gameState->renderer->zoomCamera(-2.0f);
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case VK_OEM_MINUS:  // - key
                case VK_SUBTRACT:
                    g_gameState->renderer->zoomCamera(2.0f);
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case 'R':
                    g_gameState->renderer->resetCamera();
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case 'A':
                    g_gameState->renderer->showAllLayers();
                    InvalidateRect(hwnd, NULL, FALSE);
                    break;
                case 'N':
                    if (g_gameState->gameOver) {
                        g_gameState->reset();
                        InvalidateRect(hwnd, NULL, FALSE);
                    }
                    break;
                case '0': case '1': case '2': case '3': case '4': case '5': case '6':
                    int layer = wParam - '0';
                    if (layer < g_gameState->grid.getSize()) {
                        g_gameState->currentLayer = layer;
                        g_gameState->renderer->setVisibleLayer(layer);
                        InvalidateRect(hwnd, NULL, FALSE);
                    }
                    break;
            }
            return 0;
        }
        
        case WM_TIMER: {
            // AI move timer
            if (g_gameState && !g_gameState->gameOver && 
                g_gameState->mode == GameMode::HUMAN_VS_AI &&
                g_gameState->currentPlayer == Player::BLUE) {
                g_gameState->makeAIMove();
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        }
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Register window class
    const char* CLASS_NAME = "True3DHexGameWindow";
    
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
    RegisterClassA(&wc);
    
    // Create window
    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "True 3D Hex Game - Windows GDI Renderer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1024, 768,
        NULL, NULL, hInstance, NULL
    );
    
    if (hwnd == NULL) {
        return 0;
    }
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    // Message loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return 0;
}
