#pragma once

#include <cmath>
#include <array>
#include "imgui/imgui.h"
#include "Vector/Vectors.h"

// Forward declarations
extern std::map<std::string, float> persistent_float;
extern std::map<std::string, int> persistent_int;
extern ImVec2 WorldToScreen(const Vec2d& world);

namespace PocketVisuals {

struct PocketInfo {
    Vec2d worldPos;
    ImVec2 screenPos;
    bool isVisible;
    float rotationOffset;
};

// Get current table angles from settings
inline void GetTableAngles(float& angleX, float& angleY, float& angleZ) {
    angleX = persistent_float[("fTableAngleX")];
    angleY = persistent_float[("fTableAngleY")];
    angleZ = persistent_float[("fTableAngleZ")];
    
    // Clamp values
    if (std::isnan(angleX) || angleX < -45.0f || angleX > 45.0f) angleX = 0.0f;
    if (std::isnan(angleY) || angleY < -45.0f || angleY > 45.0f) angleY = 0.0f;
    if (std::isnan(angleZ) || angleZ < -180.0f || angleZ > 180.0f) angleZ = 0.0f;
}

// Apply rotation transformation to a 2D point based on table angles
inline Vec2d ApplyTableRotation(const Vec2d& originalPos) {
    float angleX, angleY, angleZ;
    GetTableAngles(angleX, angleY, angleZ);
    
    // Convert angles to radians
    float radX = angleX * 3.14159265358979323846f / 180.0f;
    float radY = angleY * 3.14159265358979323846f / 180.0f;
    float radZ = angleZ * 3.14159265358979323846f / 180.0f;
    
    // Assume point is at z=0 initially (2D to 3D conversion)
    double x = originalPos.x;
    double y = originalPos.y;
    double z = 0.0;
    
    // Apply Z rotation (yaw - horizontal rotation)
    double cosZ = std::cos(radZ);
    double sinZ = std::sin(radZ);
    double x1 = x * cosZ - y * sinZ;
    double y1 = x * sinZ + y * cosZ;
    double z1 = z;
    
    // Apply Y rotation (pitch - vertical tilt)
    double cosY = std::cos(radY);
    double sinY = std::sin(radY);
    double x2 = x1 * cosY + z1 * sinY;
    double y2 = y1;
    double z2 = -x1 * sinY + z1 * cosY;
    
    // Apply X rotation (roll - side tilt)
    double cosX = std::cos(radX);
    double sinX = std::sin(radX);
    double x3 = x2;
    double y3 = y2 * cosX - z2 * sinX;
    double z3 = y2 * sinX + z2 * cosX;
    
    // Perspective projection
    const double perspectiveDistance = 500.0;
    double scale = 1.0;
    if (z3 > -perspectiveDistance) {
        scale = perspectiveDistance / (perspectiveDistance + z3);
    }
    
    x3 = x3 * scale;
    y3 = y3 * scale;
    
    Vec2d rotated;
    rotated.x = x3;
    rotated.y = y3;
    
    // Store the rotation offset for drawing
    persistent_float[("_pocketRotationOffset")] = angleZ;
    
    return rotated;
}

// Calculate pocket center position with angle compensation
inline Vec2d CalculatePocketCenterWorldPos(int pocketIndex, const Vec2d& basePos) {
    return ApplyTableRotation(basePos);
}

// Generate 4 selection circles around a pocket center
inline std::array<ImVec2, 4> GetPocketSelectionCircles(int pocketIndex, const Vec2d& worldPocketCenter, float radiusOffset = 12.0f) {
    ImVec2 centerScreen = WorldToScreen(worldPocketCenter);
    
    float angleZ = persistent_float[("fTableAngleZ")];
    float radZ = angleZ * 3.14159265358979323846f / 180.0f;
    
    // Create 4 circles around the pocket (north, east, south, west positions)
    std::array<ImVec2, 4> circles;
    
    for (int i = 0; i < 4; i++) {
        float angle = (i * 3.14159265358979323846f / 2.0f) + radZ; // Rotate based on table angle
        circles[i].x = centerScreen.x + radiusOffset * std::cos(angle);
        circles[i].y = centerScreen.y + radiusOffset * std::sin(angle);
    }
    
    return circles;
}

// Draw pocket selection circles with optional highlight
inline void DrawPocketSelectionCircles(
    ImDrawList* drawList,
    int pocketIndex,
    const Vec2d& worldPocketCenter,
    bool highlighted = false,
    float radiusCircle = 6.0f,
    float radiusOffset = 12.0f
) {
    if (!drawList) return;
    
    auto circles = GetPocketSelectionCircles(pocketIndex, worldPocketCenter, radiusOffset);
    
    // Red color for unselected, brighter red for highlighted
    ImU32 color = highlighted ? IM_COL32(255, 50, 50, 255) : IM_COL32(200, 30, 30, 255);
    ImU32 outlineColor = highlighted ? IM_COL32(255, 100, 100, 255) : IM_COL32(150, 40, 40, 255);
    
    for (const auto& circle : circles) {
        if (std::isfinite(circle.x) && std::isfinite(circle.y)) {
            // Draw filled circle
            drawList->AddCircleFilled(circle, radiusCircle, color, 16);
            // Draw outline
            drawList->AddCircle(circle, radiusCircle, outlineColor, 16, 2.0f);
            
            if (highlighted) {
                // Add glow for highlighted circles
                drawList->AddCircle(circle, radiusCircle + 2.0f, IM_COL32(255, 100, 100, 128), 16, 1.5f);
            }
        }
    }
}

// Check if a point (screen coordinates) is near any of the pocket selection circles
inline int GetNearestPocketSelectionCircle(const ImVec2& screenPos, int pocketIndex, const Vec2d& worldPocketCenter, float radiusOffset = 12.0f, float clickRadius = 10.0f) {
    auto circles = GetPocketSelectionCircles(pocketIndex, worldPocketCenter, radiusOffset);
    
    for (int i = 0; i < 4; i++) {
        float dx = screenPos.x - circles[i].x;
        float dy = screenPos.y - circles[i].y;
        float dist = std::sqrt(dx * dx + dy * dy);
        
        if (dist <= clickRadius) {
            return i;
        }
    }
    
    return -1;
}

// Update all pocket positions based on current table angles
inline void UpdatePocketPositions() {
    // This function should be called every frame or whenever angles change
    // It ensures all pocket calculations are synchronized with current angle values
    float angleX, angleY, angleZ;
    GetTableAngles(angleX, angleY, angleZ);
    
    // Angles are validated in GetTableAngles, so they're always in range
}

// Get rotation adjustment for shot prediction based on table angle
inline double GetTableRotationAdjustment() {
    float angleZ = persistent_float[("fTableAngleZ")];
    if (std::isnan(angleZ)) angleZ = 0.0f;
    
    // Convert to radians for internal calculations
    return angleZ * 3.14159265358979323846 / 180.0;
}

// Check if pocket circle visibility is enabled
inline bool ArePocketCirclesVisible() {
    // This should read from a persistent setting, default to true
    // Returns true to show pocket circles on screen
    return true;
}

} // namespace PocketVisuals
