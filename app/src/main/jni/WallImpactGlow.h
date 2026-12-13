#pragma once

#include <cmath>
#include <imgui/imgui.h>

// شرارات لحظية عند اصطدام الكرة بالطاولة.
// هذا الملف لا يستخدم زوايا الارتداد ولا مسار الكرة ولا طول الحافة.
template <typename BallType>
static void DrawWallImpactSparks(ImDrawList* draw, const BallType& ball, ImU32 sparkColor) {
    const int effect = persistent_int[O("iCushionStyle")];
    if (!draw || effect == 0 || ball.tableImpactPoints.empty()) return;

    const float now = (float)ImGui::GetTime();

    for (int impactIndex = 0; impactIndex < (int)ball.tableImpactPoints.size(); ++impactIndex) {
        const ImVec2 impact = WorldToScreen(ball.tableImpactPoints[impactIndex]);
        const float phase = fmodf(now * 3.2f + impactIndex * 0.23f, 1.0f);
        const float fade = 1.0f - phase;
        const int alpha = (int)(220.0f * fade);

        for (int i = 0; i < 10; ++i) {
            const float angle = (float)i * 0.62831853f
                              + sinf(now * 4.0f + i * 1.9f) * 0.20f;
            const float length = (7.0f + (i % 3) * 4.0f) * (0.35f + fade * 0.65f);
            const ImVec2 direction(cosf(angle), sinf(angle));
            const ImVec2 start = impact + direction * 1.5f;
            const ImVec2 end = impact + direction * length;

            ImU32 effectColor = effect == 5 ? IM_COL32(185, 235, 255, alpha) :
                                (effect == 6 ? IM_COL32(255, 80, 220, alpha) :
                                (effect == 7 ? IM_COL32(120, 190, 255, alpha) : sparkColor));
            const float spread = effect == 2 ? 1.45f : (effect == 3 ? 0.75f : 1.0f);
            draw->AddLine(start, end, IM_COL32(255, 210, 80, alpha / 3), 4.0f * spread);
            draw->AddLine(start, end, effectColor, 1.5f + fade * spread);
            draw->AddCircleFilled(end, 1.0f + fade * spread, IM_COL32(255, 255, 220, alpha), 8);
        }

        draw->AddCircleFilled(impact, 2.0f + fade * 2.0f,
                              IM_COL32(255, 255, 255, alpha), 16);
    }
}
