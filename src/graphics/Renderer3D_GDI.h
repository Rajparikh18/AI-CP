#pragma once

#include "Types.h"
#include "HexGrid3D.h"
#include <windows.h>
#include <vector>
#include <cmath>

namespace Hex3D {

/**
 * @brief Simple 3D renderer using Windows GDI
 * 
 * Renders 3D hexagonal grid with wireframe visualization
 * No external dependencies - uses built-in Windows graphics
 */
class Renderer3D_GDI {
public:
    Renderer3D_GDI(HWND hwnd, int width, int height);
    ~Renderer3D_GDI();
    
    // Rendering
    void beginFrame();
    void endFrame();
    void clear(COLORREF color);
    
    // Draw 3D hex grid
    void drawGrid(const HexGrid3D& grid);
    void drawHex(const HexCoord3D& coord, Player player, bool highlight = false);
    void drawGameInfo(const HexGrid3D& grid, Player currentPlayer, int moveCount);
    
    // Camera control
    void rotateCamera(float deltaYaw, float deltaPitch);
    void zoomCamera(float delta);
    void resetCamera();
    
    // Mouse interaction
    HexCoord3D screenToHex(int screenX, int screenY, int currentLayer);
    
    // Layer control
    void setVisibleLayer(int layer) { m_visibleLayer = layer; }
    int getVisibleLayer() const { return m_visibleLayer; }
    void showAllLayers() { m_visibleLayer = -1; }
    
    // Window resize
    void resize(int width, int height);
    
    // Public for custom drawing (winner messages, etc.)
    HDC getMemoryDC() const { return m_memDC; }

private:
    HWND m_hwnd;
    HDC m_hdc;
    HDC m_memDC;
    HBITMAP m_memBitmap;
    HBITMAP m_oldBitmap;
    
    int m_width;
    int m_height;
    
    // Camera
    float m_cameraYaw;
    float m_cameraPitch;
    float m_cameraDistance;
    Vec3 m_cameraTarget;
    
    // Rendering state
    int m_visibleLayer;  // -1 = show all
    
    // 3D projection helpers
    struct Point2D {
        int x, y;
        Point2D(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    };
    
    Vec3 getCameraPosition() const;
    Point2D projectToScreen(const Vec3& world) const;
    void drawLine(int x1, int y1, int x2, int y2, COLORREF color, int thickness = 1);
    void drawCircle(int x, int y, int radius, COLORREF color, bool filled = false);
    void drawText(int x, int y, const char* text, COLORREF color);
    
    // Hex geometry
    void getHexVertices(const HexCoord3D& coord, Vec3 vertices[6]) const;
    COLORREF getPlayerColor(Player player) const;
};

} // namespace Hex3D
