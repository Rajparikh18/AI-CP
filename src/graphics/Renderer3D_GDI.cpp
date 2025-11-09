#include "Renderer3D_GDI.h"
#include "Constants.h"
#include <cmath>
#include <string>
#include <algorithm>

namespace Hex3D {

Renderer3D_GDI::Renderer3D_GDI(HWND hwnd, int width, int height)
    : m_hwnd(hwnd)
    , m_width(width)
    , m_height(height)
    , m_cameraYaw(45.0f)
    , m_cameraPitch(-30.0f)
    , m_cameraDistance(25.0f)
    , m_cameraTarget(0, 0, 0)
    , m_visibleLayer(-1)
{
    m_hdc = GetDC(hwnd);
    m_memDC = CreateCompatibleDC(m_hdc);
    m_memBitmap = CreateCompatibleBitmap(m_hdc, width, height);
    m_oldBitmap = (HBITMAP)SelectObject(m_memDC, m_memBitmap);
}

Renderer3D_GDI::~Renderer3D_GDI() {
    SelectObject(m_memDC, m_oldBitmap);
    DeleteObject(m_memBitmap);
    DeleteDC(m_memDC);
    ReleaseDC(m_hwnd, m_hdc);
}

void Renderer3D_GDI::beginFrame() {
    // Nothing needed
}

void Renderer3D_GDI::endFrame() {
    // Copy from memory DC to screen
    BitBlt(m_hdc, 0, 0, m_width, m_height, m_memDC, 0, 0, SRCCOPY);
}

void Renderer3D_GDI::clear(COLORREF color) {
    RECT rect = {0, 0, m_width, m_height};
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(m_memDC, &rect, brush);
    DeleteObject(brush);
}

Vec3 Renderer3D_GDI::getCameraPosition() const {
    float yawRad = m_cameraYaw * 3.14159f / 180.0f;
    float pitchRad = m_cameraPitch * 3.14159f / 180.0f;
    
    float x = m_cameraDistance * cos(pitchRad) * cos(yawRad);
    float y = m_cameraDistance * sin(pitchRad);
    float z = m_cameraDistance * cos(pitchRad) * sin(yawRad);
    
    return Vec3(x, y, z) + m_cameraTarget;
}

Renderer3D_GDI::Point2D Renderer3D_GDI::projectToScreen(const Vec3& world) const {
    Vec3 camPos = getCameraPosition();
    
    // View transform: translate to camera space
    Vec3 view = world - camPos;
    
    // Look-at transformation (simplified)
    Vec3 forward = (m_cameraTarget - camPos).normalize();
    Vec3 right = Vec3(0, 1, 0).cross(forward).normalize();
    Vec3 up = forward.cross(right);
    
    // Transform to camera space
    float x = view.dot(right);
    float y = view.dot(up);
    float z = view.dot(forward);
    
    // Perspective projection
    const float fov = 45.0f;
    const float aspectRatio = (float)m_width / m_height;
    const float nearPlane = 0.1f;
    
    if (z < nearPlane) z = nearPlane; // Clamp to near plane
    
    float scale = 1.0f / tan(fov * 0.5f * 3.14159f / 180.0f);
    float screenX = (x * scale / (z * aspectRatio) + 1.0f) * m_width * 0.5f;
    float screenY = (-y * scale / z + 1.0f) * m_height * 0.5f;
    
    return Point2D((int)screenX, (int)screenY);
}

void Renderer3D_GDI::drawLine(int x1, int y1, int x2, int y2, COLORREF color, int thickness) {
    HPEN pen = CreatePen(PS_SOLID, thickness, color);
    HPEN oldPen = (HPEN)SelectObject(m_memDC, pen);
    
    MoveToEx(m_memDC, x1, y1, NULL);
    LineTo(m_memDC, x2, y2);
    
    SelectObject(m_memDC, oldPen);
    DeleteObject(pen);
}

void Renderer3D_GDI::drawCircle(int x, int y, int radius, COLORREF color, bool filled) {
    if (filled) {
        HBRUSH brush = CreateSolidBrush(color);
        HBRUSH oldBrush = (HBRUSH)SelectObject(m_memDC, brush);
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
        HPEN oldPen = (HPEN)SelectObject(m_memDC, pen);
        
        Ellipse(m_memDC, x - radius, y - radius, x + radius, y + radius);
        
        SelectObject(m_memDC, oldBrush);
        SelectObject(m_memDC, oldPen);
        DeleteObject(brush);
        DeleteObject(pen);
    } else {
        HPEN pen = CreatePen(PS_SOLID, 2, color);
        HPEN oldPen = (HPEN)SelectObject(m_memDC, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(m_memDC, GetStockObject(NULL_BRUSH));
        
        Ellipse(m_memDC, x - radius, y - radius, x + radius, y + radius);
        
        SelectObject(m_memDC, oldPen);
        SelectObject(m_memDC, oldBrush);
        DeleteObject(pen);
    }
}

void Renderer3D_GDI::drawText(int x, int y, const char* text, COLORREF color) {
    SetTextColor(m_memDC, color);
    SetBkMode(m_memDC, TRANSPARENT);
    TextOutA(m_memDC, x, y, text, strlen(text));
}

void Renderer3D_GDI::getHexVertices(const HexCoord3D& coord, Vec3 vertices[6]) const {
    // Use the same conversion as HexGrid3D
    const float sqrt3 = 1.732f;
    const float hexRadius = 0.8f;
    
    float centerX = coord.q * HEX_HORIZ_DIST;
    float centerY = coord.s * LAYER_SPACING;
    float centerZ = coord.r * HEX_VERT_DIST + coord.q * HEX_VERT_DIST * 0.5f;
    
    // Center the entire grid
    int gridSize = DEFAULT_GRID_SIZE;
    float centerOffsetX = HEX_HORIZ_DIST * (gridSize - 1) * 0.5f;
    float centerOffsetZ = HEX_VERT_DIST * (gridSize - 1) * 0.5f;
    float centerOffsetY = LAYER_SPACING * (gridSize - 1) * 0.5f;
    
    centerX -= centerOffsetX;
    centerY -= centerOffsetY;
    centerZ -= centerOffsetZ;
    
    // Generate hexagon vertices (flat-top orientation)
    for (int i = 0; i < 6; i++) {
        float angle = 3.14159f / 3.0f * i;  // 60 degrees per vertex
        float vx = centerX + hexRadius * cos(angle);
        float vz = centerZ + hexRadius * sin(angle);
        vertices[i] = Vec3(vx, centerY, vz);
    }
}

COLORREF Renderer3D_GDI::getPlayerColor(Player player) const {
    switch (player) {
        case Player::RED:  return RGB(220, 50, 50);
        case Player::BLUE: return RGB(50, 100, 220);
        default:           return RGB(200, 200, 200);
    }
}

void Renderer3D_GDI::drawHex(const HexCoord3D& coord, Player player, bool highlight) {
    // Skip if layer filtering is active and this isn't the visible layer
    if (m_visibleLayer >= 0 && coord.s != m_visibleLayer) {
        return;
    }
    
    Vec3 vertices[6];
    getHexVertices(coord, vertices);
    
    // Project vertices to screen
    Point2D screenVerts[6];
    for (int i = 0; i < 6; i++) {
        screenVerts[i] = projectToScreen(vertices[i]);
    }
    
    // Draw hex outline
    COLORREF outlineColor = highlight ? RGB(255, 255, 0) : RGB(100, 100, 100);
    int thickness = highlight ? 3 : 1;
    
    for (int i = 0; i < 6; i++) {
        int next = (i + 1) % 6;
        drawLine(screenVerts[i].x, screenVerts[i].y,
                screenVerts[next].x, screenVerts[next].y,
                outlineColor, thickness);
    }
    
    // Draw player stone if occupied
    if (player != Player::NONE) {
        // Calculate center
        int centerX = 0, centerY = 0;
        for (int i = 0; i < 6; i++) {
            centerX += screenVerts[i].x;
            centerY += screenVerts[i].y;
        }
        centerX /= 6;
        centerY /= 6;
        
        // Draw filled circle for stone
        int radius = 15;
        drawCircle(centerX, centerY, radius, getPlayerColor(player), true);
    }
}

void Renderer3D_GDI::drawGrid(const HexGrid3D& grid) {
    int gridSize = grid.getSize();
    
    // Draw all hexes
    for (int s = 0; s < gridSize; s++) {
        for (int q = 0; q < gridSize; q++) {
            for (int r = 0; r < gridSize; r++) {
                HexCoord3D coord(q, r, s);
                if (grid.isValidCoord(coord)) {
                    Player player = grid.getCell(coord);
                    drawHex(coord, player, false);
                }
            }
        }
    }
    
    // Draw layer indicators
    if (m_visibleLayer >= 0) {
        char layerText[64];
        sprintf(layerText, "Layer: %d / %d  (Press UP/DOWN to change, A to show all)", 
                m_visibleLayer, gridSize - 1);
        drawText(10, 10, layerText, RGB(255, 255, 255));
    } else {
        drawText(10, 10, "Showing ALL layers (Press 0-6 for single layer)", RGB(255, 255, 255));
    }
}

void Renderer3D_GDI::drawGameInfo(const HexGrid3D& grid, Player currentPlayer, int moveCount) {
    char info[256];
    
    // Current player - LARGE and VISIBLE
    const char* playerName = (currentPlayer == Player::RED) ? "RED (YOUR TURN - CLICK TO PLACE)" : "BLUE (AI THINKING...)";
    COLORREF playerColor = getPlayerColor(currentPlayer);
    
    // Draw big turn indicator box
    RECT turnBox = {5, 35, 600, 65};
    HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(m_memDC, &turnBox, brush);
    DeleteObject(brush);
    
    // Draw turn text
    SetTextColor(m_memDC, playerColor);
    SetBkMode(m_memDC, TRANSPARENT);
    HFONT font = CreateFontA(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial");
    HFONT oldFont = (HFONT)SelectObject(m_memDC, font);
    TextOutA(m_memDC, 10, 40, playerName, strlen(playerName));
    SelectObject(m_memDC, oldFont);
    DeleteObject(font);
    
    // Move count
    sprintf(info, "Move: %d", moveCount);
    drawText(10, 75, info, RGB(200, 200, 200));
    
    // Goal info
    drawText(10, 100, "RED Goal: Connect FRONT (q=0) to BACK (q=6)", RGB(220, 50, 50));
    drawText(10, 120, "BLUE Goal: Connect TOP (s=6) to BOTTOM (s=0)", RGB(50, 100, 220));
    
    // Controls
    drawText(10, m_height - 80, "CONTROLS:", RGB(255, 255, 255));
    drawText(10, m_height - 60, "  Mouse: Click to place stone", RGB(200, 200, 200));
    drawText(10, m_height - 40, "  Arrow Keys: Rotate camera", RGB(200, 200, 200));
    drawText(10, m_height - 20, "  +/- : Zoom  |  R: Reset camera", RGB(200, 200, 200));
}

void Renderer3D_GDI::rotateCamera(float deltaYaw, float deltaPitch) {
    m_cameraYaw += deltaYaw;
    m_cameraPitch += deltaPitch;
    
    // Clamp pitch
    if (m_cameraPitch < -89.0f) m_cameraPitch = -89.0f;
    if (m_cameraPitch > 89.0f) m_cameraPitch = 89.0f;
    
    // Wrap yaw
    while (m_cameraYaw < 0.0f) m_cameraYaw += 360.0f;
    while (m_cameraYaw >= 360.0f) m_cameraYaw -= 360.0f;
}

void Renderer3D_GDI::zoomCamera(float delta) {
    m_cameraDistance += delta;
    if (m_cameraDistance < 5.0f) m_cameraDistance = 5.0f;
    if (m_cameraDistance > 100.0f) m_cameraDistance = 100.0f;
}

void Renderer3D_GDI::resetCamera() {
    m_cameraYaw = 45.0f;
    m_cameraPitch = -30.0f;
    m_cameraDistance = 25.0f;
    m_cameraTarget = Vec3(0, 0, 0);
}

HexCoord3D Renderer3D_GDI::screenToHex(int screenX, int screenY, int currentLayer) {
    // Simple raycast-like approach: check all hexes at current layer
    int gridSize = DEFAULT_GRID_SIZE;
    int layer = (currentLayer >= 0) ? currentLayer : gridSize / 2;
    
    float minDist = 999999.0f;
    HexCoord3D closest(0, 0, 0);
    bool found = false;
    
    for (int q = 0; q < gridSize; q++) {
        for (int r = 0; r < gridSize; r++) {
            HexCoord3D coord(q, r, layer);
            Vec3 vertices[6];
            getHexVertices(coord, vertices);
            
            // Project center to screen
            Vec3 center(0, 0, 0);
            for (int i = 0; i < 6; i++) {
                center = center + vertices[i];
            }
            center = center * (1.0f / 6.0f);
            
            Point2D screenCenter = projectToScreen(center);
            
            float dx = (float)(screenX - screenCenter.x);
            float dy = (float)(screenY - screenCenter.y);
            float dist = sqrt(dx*dx + dy*dy);
            
            if (dist < minDist && dist < 30.0f) {  // 30 pixel threshold
                minDist = dist;
                closest = coord;
                found = true;
            }
        }
    }
    
    return found ? closest : HexCoord3D(-1, -1, -1);
}

void Renderer3D_GDI::resize(int width, int height) {
    m_width = width;
    m_height = height;
    
    // Recreate bitmap
    SelectObject(m_memDC, m_oldBitmap);
    DeleteObject(m_memBitmap);
    m_memBitmap = CreateCompatibleBitmap(m_hdc, width, height);
    m_oldBitmap = (HBITMAP)SelectObject(m_memDC, m_memBitmap);
}

} // namespace Hex3D
