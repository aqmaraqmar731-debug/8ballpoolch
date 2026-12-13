#pragma once
// ================================================================
// pattern_2_.h - النمط الثاني (iLineStyle = 1، زر SHRINK)
//   الكرات 0-8  : خط مستمر بلون الكرة.
//   الكرات 9-15 : خط مخطط (شرطات بلون الكرة فوق خط أبيض).
//   شكل النهاية : دائرة مملوءة (0-8) أو مجوّفة (9-15)، بحجم يتبع مقياس
//                 دائرة النهاية المشترك بين الأنماط.
// يُضمَّن من menu.h بعد تعريف GetOriginalBallColor و AddDashedLine.
// ================================================================
#include <imgui/imgui.h>
#include <vector>
#include <cmath>
#include "game/inc/Prediction.fast.h"
#include "game/inc/ScreenTable.h"

namespace Pattern2 {
    // رسم مسار الكرة. السلوك مطابق للنمط الثاني القديم الذي كان داخل menu.h.
    static inline void DrawLine(ImDrawList* draw, int ballIdx, const std::vector<Vec2d>& positions, float thickness) {
        const ImU32 ballColor = GetOriginalBallColor(ballIdx);
        const bool isDashed = (ballIdx >= 9 && ballIdx <= 15);

        const std::vector<ImVec2> screenPath = BuildAccurateScreenPath(positions);
        ImVec2 lastPos(0.0f, 0.0f);
        bool hasLast = false;
        float dashPhase = 0.0f;
        for (const ImVec2& point : screenPath) {
            if (!IsFiniteScreenPoint(point)) { hasLast = false; continue; }
            if (hasLast) {
                if (isDashed) {
                    // الأبيض تحت، وفوقه شرطات بلون الكرة.
                    draw->AddLine(lastPos, point, IM_COL32(255, 255, 255, 255), thickness);
                    dashPhase = AddDashedLine(draw, lastPos, point, ballColor,
                                              thickness, 22.0f, 18.0f, dashPhase);
                } else {
                    draw->AddLine(lastPos, point, ballColor, thickness);
                }
            }
            lastPos = point;
            hasLast = true;
        }
    }

    // دائرة النهاية. scale = 1.0 هو الحجم الافتراضي.
    static inline void DrawEnd(ImDrawList* draw, ImVec2 endPos, int ballIdx, float scale) {
        const float circleSize = 28.8f * scale;
        if (!(ballIdx >= 9 && ballIdx <= 15)) {
            draw->AddCircleFilled(endPos, circleSize, GetOriginalBallColor(ballIdx));
        } else {
            float thickness = 7.0f * scale;
            if (thickness > circleSize * 0.9f) thickness = circleSize * 0.9f;
            const float radius = circleSize - thickness * 0.5f;
            draw->AddCircle(endPos, radius, GetOriginalBallColor(ballIdx), 0, thickness);
        }
    }
}
