#pragma once
// ================================================================
// pattern_5_.h - النمط الخامس (iLineStyle = 5، زر QX ENGINE)
// يرسم الخط وشكل النهاية معًا. حجم شكل النهاية يتبع مقياس دائرة النهاية
// المشترك (endScale: 1.0 = الحجم الافتراضي) فيعمل شريط الحجم مع هذا النمط.
// ================================================================
#include <imgui/imgui.h>
#include <vector>
#include <cmath>
#include "game/inc/Prediction.fast.h"
#include "game/inc/ScreenTable.h"

// شفافية الخط: القيمة المحفوظة fLineAlpha، وعند غيابها أو كونها صفرًا 0.85
// حتى لا تختفي الخطوط.
static inline float ESPLineAlpha() {
    auto it = persistent_float.find(O("fLineAlpha"));
    if (it == persistent_float.end() || it->second < 0.01f) return 0.85f;
    return it->second > 1.0f ? 1.0f : it->second;
}

namespace Pattern5 {
    static ImU32 GetBallColor(int i) {
        auto& ball = gPrediction->guiData.balls[i];
        if (ball.classification == Ball::Classification::CUE_BALL) return IM_COL32(255, 255, 255, 255);
        if (ball.classification == Ball::Classification::EIGHT_BALL) return IM_COL32(40, 40, 40, 255);

        switch (i) {
            case 1: return IM_COL32(255,255,0,255); case 2: return IM_COL32(0,0,255,255);
            case 3: return IM_COL32(255,0,0,255); case 4: return IM_COL32(150,50,255,255);
            case 5: return IM_COL32(255,120,0,255); case 6: return IM_COL32(0,200,80,255);
            case 7: return IM_COL32(150,0,0,255);
            case 9: return IM_COL32(255,255,0,255); case 10: return IM_COL32(0,0,255,255);
            case 11: return IM_COL32(255,0,0,255); case 12: return IM_COL32(150,50,255,255);
            case 13: return IM_COL32(255,120,0,255); case 14: return IM_COL32(0,200,80,255);
            case 15: return IM_COL32(150,0,0,255);
            default: return IM_COL32(255,255,255,255);
        }
    }

    static inline void Draw(ImDrawList* draw, int ballIdx, const std::vector<Vec2d>& positions, float thickness, float endScale = 1.0f) {
        if (positions.empty()) return;

        ImU32 color = GetBallColor(ballIdx);
        float time = (float)ImGui::GetTime();
        float alpha = ESPLineAlpha();
        if (alpha < 0.01f) alpha = 1.0f;
        ImU32 colorWithAlpha = (color & 0x00FFFFFF) | ((int)(alpha * 255) << 24);

        // Use the same adjusted path as the other modes; invalid samples split
        // the stroke instead of creating a stray line across the table.
        const std::vector<ImVec2> points = BuildAccurateScreenPath(positions);
        bool havePrevious = false;
        ImVec2 previous(0.0f, 0.0f);
        const ImU32 glowColor = (colorWithAlpha & 0x00FFFFFF) | ((int)(alpha * 50) << 24);
        for (const ImVec2& p : points) {
            if (!IsFiniteScreenPoint(p)) { havePrevious = false; continue; }
            if (havePrevious) {
                draw->AddLine(previous, p, glowColor, thickness * 2.2f);
                draw->AddLine(previous, p, colorWithAlpha, thickness);
            }
            previous = p;
            havePrevious = true;
        }

        ImVec2 center = WorldToScreenAdj(positions.back());
        if (!IsFiniteScreenPoint(center)) {
            bool foundEnd = false;
            for (auto it = points.rbegin(); it != points.rend(); ++it) {
                if (IsFiniteScreenPoint(*it)) { center = *it; foundEnd = true; break; }
            }
            if (!foundEnd) return;
        }
        ImVec2 edge = WorldToScreenAdj(positions.back() + Vec2d(BALL_RADIUS, 0));
        float radius = IsFiniteScreenPoint(edge)
            ? sqrtf(powf(edge.x - center.x, 2) + powf(edge.y - center.y, 2))
            : 18.0f;
        if (!std::isfinite(radius) || radius < 5.0f) radius = 18.0f;
        radius *= endScale;          // شريط حجم دائرة النهاية
        if (radius < 2.0f) radius = 2.0f;

        if (ballIdx >= 1 && ballIdx <= 7) {
            // --- تصميم كرات "الصغير" (1-7) محسن ---
            draw->AddCircleFilled(center, radius, (color & 0x00FFFFFF) | (35 << 24), 80);
            draw->AddCircle(center, radius, (color & 0x00FFFFFF) | (90 << 24), 80, 1.2f);

            draw->AddCircleFilled(center, radius * 0.58f, color, 40);
            draw->AddCircle(center, radius * 0.58f, IM_COL32(255,255,255,140), 40, 1.0f);

        } else if (ballIdx >= 9 && ballIdx <= 15) {
            // --- تصميم كرات "الكبير" (9-15) محسن ---
            float pulse = fmodf(time * 0.8f, 1.0f);
            draw->AddCircle(center, radius * (1.0f + pulse * 0.35f), (color & 0x00FFFFFF) | ((int)((1.0f - pulse) * 110) << 24), 80, 2.0f);

            draw->AddCircleFilled(center, radius, (color & 0x00FFFFFF) | (40 << 24), 80);
            draw->AddCircle(center, radius, color, 80, 1.8f);

            for (int i = 0; i < 4; i++) {
                float ang = (float)(i * (M_PI / 2.0f) + (time * 0.5f));
                draw->PathClear();
                draw->PathArcTo(center, radius + 4.0f * endScale, ang - 0.3f, ang + 0.3f, 15);
                draw->PathStroke(color, false, 2.8f);
            }
            draw->AddCircleFilled(center, 3.8f * endScale, IM_COL32_WHITE, 16);
        } else if (ballIdx == 8) {
            // الكرة 8 محسنة
            draw->AddCircleFilled(center, radius, IM_COL32(15, 15, 15, 210), 80);
            draw->AddCircle(center, radius, IM_COL32_WHITE, 80, 2.2f);
            draw->AddCircleFilled(center, radius * 0.42f, IM_COL32_WHITE, 40);
        } else if (ballIdx == 0) {
            // الكرة البيضاء محسنة
            draw->AddCircle(center, radius, IM_COL32_WHITE, 80, 2.5f);
            draw->AddCircleFilled(center, radius, IM_COL32(255, 255, 255, 40), 80);

            // إضافة مؤشر اتجاه خفيف للبيضاء
            ImVec2 first(0.0f, 0.0f), second(0.0f, 0.0f);
            bool haveFirst = false, haveDirection = false;
            for (const ImVec2& p : points) {
                if (!IsFiniteScreenPoint(p)) continue;
                if (!haveFirst) { first = p; haveFirst = true; continue; }
                second = p; haveDirection = true; break;
            }
            if (haveDirection) {
                ImVec2 dir(second.x - first.x, second.y - first.y);
                float len = sqrtf(dir.x*dir.x + dir.y*dir.y);
                if (len > 0.1f) {
                    dir.x /= len; dir.y /= len;
                    draw->AddLine(center, ImVec2(center.x + dir.x * radius * 0.8f, center.y + dir.y * radius * 0.8f), IM_COL32(255, 255, 255, 180), 2.0f);
                }
            }
        }


        // رسم "كرة الشبح"
        if (ballIdx == 0 && gPrediction->guiData.collision.valid &&
            gPrediction->guiData.collision.type == Prediction::Collision::Type::BALL &&
            gPrediction->guiData.collision.ballA) {
            ImVec2 ghostPos = WorldToScreenAdj(gPrediction->guiData.collision.ballA->predictedPosition);
            if (IsFiniteScreenPoint(ghostPos))
                draw->AddCircle(ghostPos, radius, IM_COL32(255, 255, 255, 150), 64, 1.2f);
        }
    }
}
