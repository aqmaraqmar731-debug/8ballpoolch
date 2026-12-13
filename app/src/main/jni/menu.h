// ================================================================
// menu.h - واجهة المستخدم الرئيسية (نسخة معدلة بالكامل - بدون كراش)
// ================================================================
// 
// 📝 ملاحظات التعديل:
// ════════════════════════════════════════════════════════════════
// تم نقل طريقة عرض اللوجو والعب التلقائي من menu2.h بشكل محسّن:
// 
// 1️⃣ المتغيرات الجديدة (قابلة للتحريك بسهولة):
//    - g_floatingPillX: موقع الكبسولة أفقياً (من اليسار)
//    - g_floatingPillY: موقع الكبسولة عمودياً (من الأعلى)
//
// 2️⃣ الزران العموديان:
//    • العلوي: Toggle Switch - تشغيل/إطفاء الدخول التلقائي
//    • السفلي: Play/Pause - تشغيل/إيقاف اللعب التلقائي
//
// 3️⃣ اسحب حافة الكبسولة لتحريكها، وانقر على الحافة/الفاصل لفتح القائمة.
//
// ════════════════════════════════════════════════════════════════

#pragma once
#include "include/includes.h"
#include "include/ArabicFix.h"
#include "game.h"
#include "game/inc/PocketEffect.h"
#include "game/inc/ImpactEffect.h"
#include "icons/8ball_pool_icon.h"
#include "game/Ruleset.h"
#include "imgui/inc/8bp.h"
#include "assets/cue_skins/cue_skin_assets.h"
#include "assets/cue_skins/legendary/legendary_cue_assets.h"
#include "mod/keylogin.h"
#include "oxorany/oxorany.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <sys/system_properties.h>
#include <ctime>
#include <cmath>
#include <sstream>
#include <cfloat>
#include <chrono>
#include <map>
#include <vector>
#include <string>
#include <thread>
#include <Vector/Vectors.h>
#include <imgui/imgui.h>
#include "icons/icons.h"
#include "include/java.h"
#include "icons/login_button_crops.h"
#include "icons/login_assets.h"
#include "ui_icon_assets.h"
#include "icons/premium/premium_ui_assets.h"
#include "mod/remote_panel.h"
#include "pirate_png.h"
#include "WallImpactGlow.h"
#include "TableManager.h"   // Break Predictor table data (ported from jni1)
#include <algorithm>
#include <cstdint>
#include "icons/logo.h"





// استيراد متغيرات keylogin.h
extern std::atomic<long long> g_ExpiryTime;

// صوت واجهة اختياري؛ أي تعذّر في JNI لا يوقف رسم القائمة أو تسجيل الدخول.
static inline void PlayUiSound(int kind = 0) {
    if (!VM) return;
    JNIEnv* env = GetJNIEnv();
    if (!env) return;
    jclass activity = FindClass(env, "com.eightballpool.bp.MainActivity");
    if (!activity) { if (env->ExceptionCheck()) env->ExceptionClear(); return; }
    jmethodID method = env->GetStaticMethodID(activity, "playUiSound", "(I)V");
    if (method) env->CallStaticVoidMethod(activity, method, static_cast<jint>(kind));
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(activity);
}

using namespace ImGui;
using namespace std;

static inline const char* L(const char* en, const char* ar);

#ifndef PI
#define PI 3.14159265358979323846f
#endif

#ifndef ImGuiWindowFlags_NoBackground
#define ImGuiWindowFlags_NoBackground 0
#endif

// ===========================
// الألوان الأساسية (أسود وفضي)
// ===========================

#define PURPLE_MAIN     IM_COL32(54, 220, 145, 255)      // Emerald accent
#define PURPLE_BRIGHT   IM_COL32(129, 255, 197, 255)     // Bright emerald highlight
#define PURPLE_DIM      IM_COL32(39, 145, 105, 255)      // Muted emerald
#define PURPLE_GLOW     IM_COL32(54, 220, 145, 54)       // Soft emerald glow

#define BLACK_DEEP      IM_COL32(7, 8, 10, 255)
#define BLACK_CARD      IM_COL32(20, 21, 25, 248)
#define BLACK_PANEL     IM_COL32(25, 26, 31, 242)
#define BLACK_ITEM      IM_COL32(32, 33, 38, 236)

#define GREY_TEXT       IM_COL32(237, 239, 243, 255)
#define GREY_LIGHT      IM_COL32(184, 187, 195, 255)
#define GREY_DARK       IM_COL32(125, 128, 136, 255)

static const ImVec4 PURPLE_VEC4      = ImVec4(0.21f, 0.86f, 0.57f, 1.00f);
static const ImVec4 PURPLE_BRIGHT_V4 = ImVec4(0.51f, 1.00f, 0.77f, 1.00f);
static const ImVec4 GREY_GOLD_VEC4   = ImVec4(0.61f, 0.63f, 0.67f, 1.00f);
static const ImVec4 DARK_BG_VEC4     = ImVec4(0.03f, 0.03f, 0.04f, 1.00f);

#define GOLD_MAIN       IM_COL32(211, 214, 220, 255)     // Cool silver
#define GOLD_BRIGHT     IM_COL32(246, 247, 250, 255)
#define GOLD_DIM        IM_COL32(125, 128, 136, 255)
#define GOLD_GLOW       IM_COL32(211, 214, 220, 90)

#define GOLD_VEC4       ImVec4(0.83f, 0.84f, 0.87f, 1.00f)
#define GOLD_DIM_VEC4   ImVec4(0.49f, 0.51f, 0.56f, 1.00f)

#define GREEN           IM_COL32(56, 224, 151, 255)
#define GREEN_VEC4      ImVec4(0.22f, 0.88f, 0.59f, 1.00f)

// ================================================================
// هيكل حالة المنيو
// ================================================================
struct MenuState {
    bool isOpen = false;
    int currentTab = 4;
    float sidebarWidth = 1460.0f;
    float animProgress = 0.0f;
    float menuAlpha = 0.0f;
    float menuScale = 0.9f;
    ImVec4 accentColor = PURPLE_VEC4;
    uint32_t tableSessionSeed = 0;   // Break Predictor (from jni1)
};

static MenuState g_menu;

// إشعار سقوط الكرة: يشتغل عند انتقال حالة الجيب من غير موجودة إلى موجودة.

// مسارات فعلية تُسجل من موقع الكرة أثناء الضربة، منفصلة عن خطوط التنبؤ.
static std::vector<ImVec2> g_actualBallTrails[32];
static bool g_actualTrailShotActive = false;
static float g_actualTrailFade = 0.0f;
static int g_actualTrailPreviousState = -1;
static ImVec2 g_lastLiveBallPositions[32]{};
static bool g_lastLiveBallPositionValid[32]{};

static void ClearActualBallTrails() {
    for (auto& trail : g_actualBallTrails) trail.clear();
}

static void AppendActualBallTrail(int index, ImVec2 position) {
    if (index < 0 || index >= 32) return;
    auto& trail = g_actualBallTrails[index];
    if (trail.empty()) {
        trail.push_back(position);
        return;
    }
    ImVec2 last = trail.back();
    float dx = position.x - last.x;
    float dy = position.y - last.y;
    if (dx * dx + dy * dy >= 4.0f) trail.push_back(position);
}

template <typename ColorArray>
static void DrawActualBallTrails(ImDrawList* draw, const ColorArray& colors, int count, float opacity = 1.0f) {
    const int style = persistent_int[O("iTrailStyle")];
    const float t = (float)g_menu.animProgress;
    const float pulse = 0.70f + 0.30f * (0.5f + 0.5f * sinf(t * 5.0f));
    static const ImU32 palette[14] = {
        IM_COL32(120,120,130,220), IM_COL32(205,205,220,230), IM_COL32(255,210,70,235),
        IM_COL32(255,120,55,235), IM_COL32(255,42,82,245), IM_COL32(255,45,185,245),
        IM_COL32(70,175,255,245), IM_COL32(175,75,255,245), IM_COL32(255,225,70,245),
        IM_COL32(255,82,25,245), IM_COL32(175,240,255,245), IM_COL32(245,245,255,245),
        IM_COL32(55,130,255,245), IM_COL32(145,75,255,245)
    };
    if (style <= 0 || style > 13) return;
    const ImU32 base = palette[style];
    for (int i = 0; i < count && i < 32; ++i) {
        const auto& trail = g_actualBallTrails[i];
        if (trail.empty()) continue;
        for (size_t j = 1; j < trail.size(); ++j) {
            const ImVec2& a = trail[j - 1]; const ImVec2& b = trail[j];
            const float age = (float)(trail.size() - j) / (float)trail.size();
            const float fade = opacity * (1.0f - age) * (0.55f + 0.45f * pulse);
            if (style == 2 && (j % 3 != 0)) continue;
            if (style == 3 && ((j / 2) % 2 == 0)) continue;
            ImU32 col = base;
            if (style == 6) col = IM_COL32((int)(128 + 127*sinf(t*3+j*.22f)), (int)(128 + 127*sinf(t*3+j*.22f+2.1f)), (int)(128 + 127*sinf(t*3+j*.22f+4.2f)), (int)(255*fade));
            else col = IM_COL32((base >> IM_COL32_R_SHIFT)&255, (base >> IM_COL32_G_SHIFT)&255, (base >> IM_COL32_B_SHIFT)&255, (int)(255*fade));
            const float width = style == 5 ? 10.0f : (style == 7 ? 3.0f + 8.0f*(1.0f-age) : 6.0f);
            draw->AddLine(a, b, col, width);
            if (style == 4 || style == 5 || style == 12 || style == 13) draw->AddLine(a, b, IM_COL32(255,255,255,(int)(110*fade)), style==5 ? 2.7f : 1.5f);
            if (style == 8) {
                const ImVec2 mid((a.x+b.x)*0.5f + sinf(t*18+j)*4.0f, (a.y+b.y)*0.5f + cosf(t*16+j)*4.0f);
                draw->AddLine(a, mid, col, 2.5f); draw->AddLine(mid, b, col, 2.5f);
            }
            if (style == 9) draw->AddCircleFilled(b, 1.5f + pulse*2.0f, IM_COL32(255,185,55,(int)(220*fade)), 8);
            if (style == 10) { draw->AddCircle(b, 3.0f+pulse*2.0f, col, 8, 1.7f); draw->AddLine(a, b, IM_COL32(235,255,255,(int)(100*fade)), 1.0f); }
            if (style == 11 || style == 13) { if (j % 4 == 0) draw->AddCircleFilled(b, 1.5f+pulse, IM_COL32(255,255,255,(int)(220*fade)), 8); }
        }
        const ImVec2 head = trail.back();
        // دخان نيون متحرك خلف الكرة: سحابة متعددة الطبقات بدل حلقة ثابتة حولها.
        const int smokeCount = (int)trail.size() < 18 ? (int)trail.size() : 18;
        for (int smoke = 1; smoke < smokeCount; ++smoke) {
            const ImVec2& source = trail[trail.size() - 1 - smoke];
            const float q = 1.0f - (float)smoke / (float)smokeCount;
            const float wave = sinf(t * 6.0f - smoke * 0.78f + i * 0.4f) * (2.0f + 4.0f * q);
            const ImVec2 puff(source.x + wave, source.y + cosf(t * 5.0f - smoke * 0.61f) * 2.5f);
            const float smokeAlpha = opacity * q * (0.18f + 0.42f * pulse);
            const int a = (int)(255.0f * smokeAlpha);
            const float radius = 2.5f + 7.5f * q + 2.0f * pulse;
            draw->AddCircleFilled(puff, radius * 2.1f, IM_COL32((base >> IM_COL32_R_SHIFT)&255, (base >> IM_COL32_G_SHIFT)&255, (base >> IM_COL32_B_SHIFT)&255, a / 5), 20);
            draw->AddCircleFilled(puff, radius * 1.25f, IM_COL32((base >> IM_COL32_R_SHIFT)&255, (base >> IM_COL32_G_SHIFT)&255, (base >> IM_COL32_B_SHIFT)&255, a / 2), 16);
            draw->AddCircleFilled(puff, radius * 0.42f, IM_COL32(255,255,255,a), 12);
            if ((smoke + i) % 3 == 0) draw->AddCircleFilled(puff + ImVec2(wave * 0.8f, -wave * 0.45f), 1.2f + q * 1.8f, IM_COL32(255,255,255,a), 8);
        }
        // نقطة الكرة نفسها تبقى واضحة، لكن بدون حلقة كبيرة تحجب شكلها.
        draw->AddCircleFilled(head, 3.0f + pulse, IM_COL32(255,255,255,(int)(230*opacity)), 16);
        draw->AddCircle(head, 5.0f + pulse * 2.0f, base, 20, 1.8f);
        // وضع الأفعى الحقيقي: شريط جسم عريض بانحناء، ظهر وبطن، ورأس موجه مع فك ولسان.
        if (style == 13 && trail.size() > 2) {
            const int bodyCount = (int)trail.size() < 18 ? (int)trail.size() : 18;
            for (int seg = bodyCount - 1; seg >= 0; --seg) {
                const size_t idx = trail.size() - 1 - seg;
                const ImVec2& bp = trail[idx];
                ImVec2 tangent(1.0f, 0.0f);
                if (idx > 0) tangent = bp - trail[idx - 1];
                const float len = sqrtf(tangent.x*tangent.x + tangent.y*tangent.y);
                if (len > 0.01f) tangent = tangent * (1.0f / len);
                const ImVec2 normal(-tangent.y, tangent.x);
                const float q = 1.0f - (float)seg / (float)bodyCount;
                const float width = 5.5f + 8.5f*q + 1.2f*pulse;
                const ImVec2 wide = normal * (width + 5.0f);
                const ImVec2 narrow = normal * width;
                const ImU32 snake = IM_COL32(155, 78, 255, (int)(235*opacity*q + 25));
                const ImU32 belly = IM_COL32(225, 170, 255, (int)(220*opacity*q + 25));
                draw->AddQuadFilled(bp + wide, bp - wide, bp - wide - tangent*3.0f, bp + wide - tangent*3.0f, IM_COL32(125,55,235,(int)(55*opacity*q)));
                draw->AddQuadFilled(bp + narrow, bp - narrow, bp - narrow - tangent*3.0f, bp + narrow - tangent*3.0f, snake);
                // بطن فاتح وقشور عرضية حتى لا يبدو كخيط.
                draw->AddLine(bp - normal*width*0.55f, bp + normal*width*0.55f, belly, 2.2f);
                if ((seg + i) % 2 == 0) draw->AddLine(bp - tangent*3.0f - normal*width*0.72f, bp - tangent*3.0f + normal*width*0.72f, IM_COL32(255,220,255,(int)(145*opacity*q)), 1.0f);
            }
            const ImVec2 prev = trail[trail.size()-2];
            ImVec2 dir = head - prev;
            const float dirLen = sqrtf(dir.x*dir.x + dir.y*dir.y);
            if (dirLen > 0.01f) dir = dir * (1.0f / dirLen); else dir = ImVec2(1.0f,0.0f);
            const ImVec2 side(-dir.y, dir.x);
            const float headR = 15.0f + 4.0f*pulse;
            const ImVec2 nose = head + dir * (headR * 1.55f);
            const ImVec2 back = head - dir * (headR * 0.82f);
            draw->AddQuadFilled(nose, head + side*headR, back, head - side*headR, IM_COL32(120,55,235,(int)(85*opacity)));
            draw->AddQuadFilled(nose, head + side*(headR*0.78f), back, head - side*(headR*0.78f), IM_COL32(160,82,255,(int)(245*opacity)));
            draw->AddLine(head + side*(headR*0.78f), head - side*(headR*0.78f), IM_COL32(235,180,255,(int)(190*opacity)), 2.0f);
            const ImVec2 eyeL = head + dir*(headR*0.28f) + side*(headR*0.43f);
            const ImVec2 eyeR = head + dir*(headR*0.28f) - side*(headR*0.43f);
            draw->AddCircleFilled(eyeL, 3.0f, IM_COL32(255,255,255,(int)(245*opacity)), 12);
            draw->AddCircleFilled(eyeR, 3.0f, IM_COL32(255,255,255,(int)(245*opacity)), 12);
            draw->AddCircleFilled(eyeL + dir*0.8f, 1.2f, IM_COL32(12,3,25,(int)(255*opacity)), 8);
            draw->AddCircleFilled(eyeR + dir*0.8f, 1.2f, IM_COL32(12,3,25,(int)(255*opacity)), 8);
            const ImVec2 mouth = head + dir*(headR*0.92f);
            draw->AddLine(mouth - side*(headR*0.36f), mouth + side*(headR*0.36f), IM_COL32(45,8,70,(int)(230*opacity)), 2.0f);
            const float tongueWave = sinf(t*13.0f)*2.0f;
            const ImVec2 fork = nose + dir*(8.0f + tongueWave);
            draw->AddLine(nose, fork, IM_COL32(255,75,110,(int)(245*opacity)), 2.0f);
            draw->AddLine(fork, fork + dir*5.0f + side*3.2f, IM_COL32(255,75,110,(int)(245*opacity)), 1.4f);
            draw->AddLine(fork, fork + dir*5.0f - side*3.2f, IM_COL32(255,75,110,(int)(245*opacity)), 1.4f);
        }
        if (style == 8 || style == 11 || style == 13) {
            for (int k=0;k<5;++k) {
                const float a=t*6.0f+k*1.256f;
                const ImVec2 p=head+ImVec2(cosf(a),sinf(a))*(7.0f+5.0f*pulse);
                draw->AddCircleFilled(p, 1.2f+pulse, IM_COL32(255,255,255,(int)(180*opacity)), 8);
            }
        }
    }
}

// استخدام الوقت المستلم من السيرفر (معرف في keylogin.h)
static int64_t g_expiryTimestamp = 0; // سيتم تحديثه من Login()
static bool DEBUG_BYPASS_LOGIN = false;

// ================================================================
// متغيرات AutoPlay
// ================================================================
static bool g_aqCounting     = false;
static bool g_aqLockout      = false;
static std::chrono::steady_clock::time_point g_aqLastCall;
static std::chrono::steady_clock::time_point g_aqCountdownStart;
static std::chrono::steady_clock::time_point g_aqLockoutStart;

// ================================================================
// نافذة تحذير التشغيل الفوري / السريع
// ================================================================
static bool g_riskWarnOpen  = false;
static int  g_riskWarnType  = 0;   // 0 = Instant Play ، 1 = Fast Queue
static std::chrono::steady_clock::time_point g_riskWarnStart;

static float g_sideBtnsY      = 0.0f;
static float g_toggleRotAngle = 0.0f;
static bool  g_autoPlayCalculating = false;

// ================================================================
// دوال مساعدة للرسم
// ================================================================
static float EaseOutBack(float x) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;
    return 1.0f + c3 * powf(x - 1.0f, 3.0f) + c1 * powf(x - 1.0f, 2.0f);
}

static float EaseOutQuart(float x) {
    return 1.0f - powf(1.0f - x, 4.0f);
}

// ضرب قناة الشفافية للون خام (IM_COL32) حتى يتبع تلاشي النافذة.
static inline ImU32 AlphaMul(ImU32 c, float a) {
    if (a < 0.0f) a = 0.0f;
    if (a > 1.0f) a = 1.0f;
    const ImU32 al = (ImU32)((float)((c >> 24) & 0xFF) * a);
    return (c & 0x00FFFFFFu) | (al << 24);
}

static void DrawGradientRect(ImDrawList* dl, ImVec2 p1, ImVec2 p2, ImU32 col1, ImU32 col2, bool horizontal = true) {
    if (horizontal)
        dl->AddRectFilledMultiColor(p1, p2, col1, col2, col2, col1);
    else
        dl->AddRectFilledMultiColor(p1, p2, col1, col1, col2, col2);
}

// رسم خط منقط مع الحفاظ على استمرارية النمط عبر نقاط المسار.
static float AddDashedLine(ImDrawList* dl, ImVec2 p1, ImVec2 p2, ImU32 col,
                           float thickness, float dash_len = 22.0f,
                           float gap_len = 18.0f, float phase_offset = 0.0f) {
    ImVec2 dir(p2.x - p1.x, p2.y - p1.y);
    float dist = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (dist < 1.0f) return phase_offset;

    dir.x /= dist;
    dir.y /= dist;
    const float cycle = dash_len + gap_len;
    float current = -fmodf(phase_offset, cycle);
    if (current > 0.0f) current -= cycle;

    while (current < dist) {
        const float start = ImMax(current, 0.0f);
        const float end = ImMin(current + dash_len, dist);
        if (start < end) {
            dl->AddLine(
                ImVec2(p1.x + dir.x * start, p1.y + dir.y * start),
                ImVec2(p1.x + dir.x * end, p1.y + dir.y * end),
                col, thickness);
        }
        current += cycle;
    }

    return fmodf(phase_offset + dist, cycle);
}

static ImU32 GetOriginalBallColor(int i) {
    static const ImU32 ballColors[16] = {
        IM_COL32(255, 255, 255, 255), IM_COL32(254, 228, 0, 255),
        IM_COL32(0, 89, 179, 255), IM_COL32(216, 0, 0, 255),
        IM_COL32(102, 0, 153, 255), IM_COL32(0, 127, 255, 255),
        IM_COL32(0, 143, 0, 255), IM_COL32(128, 0, 0, 255),
        IM_COL32(20, 20, 20, 255), IM_COL32(254, 228, 0, 255),
        IM_COL32(0, 89, 179, 255), IM_COL32(216, 0, 0, 255),
        IM_COL32(102, 0, 153, 255), IM_COL32(0, 127, 255, 255),
        IM_COL32(0, 143, 0, 255), IM_COL32(128, 0, 0, 255)
    };
    return ballColors[i % 16];
}

// ================================================================
// مقياس دائرة النهاية (مشترك بين الأنماط الثلاثة).
// القيمة 1.0 = الحجم الافتراضي (شريط iESP_BallSize = 16). يتبع الشريط
// بانتقال ناعم (تمهيد أسّي) بدل القفز، ويُحدَّث مرة واحدة فقط لكل إطار
// حتى لا يتسارع الانتقال مع عدد الكرات المرسومة.
// ================================================================
static float GetEndCircleScale() {
    int& sizeValue = persistent_int[O("iESP_BallSize")];
    if (sizeValue < 8 || sizeValue > 40) sizeValue = 16;
    const float target = (float)sizeValue / 16.0f;

    static float s_cur = -1.0f;
    static int   s_lastFrame = -1;
    const int frame = ImGui::GetFrameCount();
    if (s_cur < 0.0f) {
        s_cur = target;
    } else if (frame != s_lastFrame) {
        float dt = ImGui::GetIO().DeltaTime;
        if (dt < 0.0f) dt = 0.0f;
        if (dt > 0.1f) dt = 0.1f;
        s_cur += (target - s_cur) * (1.0f - expf(-dt * 14.0f));
        if (fabsf(target - s_cur) < 0.002f) s_cur = target;
    }
    s_lastFrame = frame;
    return s_cur;
}

// ================================================================
// شكل نهاية الخط + أرقام الكرات بنفس تصميم نمط STANDARD.
// يُستخدم فقط في النمط الأول وعندما يكون زر "إظهار أرقام الكرات" مفعّلًا.
// كرة ثلاثية الأبعاد: ظل + لمعة + حلقة بيضاء + حدّ أسود + الرقم في المنتصف.
// `scale` = 1.0 يعطي تصميم STANDARD الأصلي تمامًا، وكل مكوّن (الكرة والظل
// والحدّ والرقم) يكبر ويصغر معه بنسبة واحدة.
// ================================================================
static void DrawEndBallJni1Style(ImDrawList* draw, ImVec2 pos, int ballIdx, float scale = 1.0f) {
    const float alpha = 1.0f;
    const ImU32 rawColor  = GetOriginalBallColor(ballIdx);
    const ImU32 ballColor = (rawColor & 0x00FFFFFF) | ((int)(255 * alpha) << 24);

    float r = (float)(BALL_RADIUS * TABLE_SCALE);
    if (r < 2.0f) r = 18.0f;
    r *= scale;
    if (r < 1.0f) return;
    const float eyeR   = r * 0.52f;
    const float border = 1.5f * (scale < 1.0f ? 1.0f : scale);

    // الرقم بحجم خط يتناسب مع الكرة (scale = 1 يطابق الخط الافتراضي).
    ImFont* font = ImGui::GetFont();
    const float fontSize = ImGui::GetFontSize() * scale;
    auto drawNumber = [&](const char* text) {
        ImVec2 ts = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text);
        draw->AddText(font, fontSize, pos - ts * 0.5f, IM_COL32(0, 0, 0, (int)(255 * alpha)), text);
    };

    // 1. ظل ناعم
    draw->AddCircleFilled(pos + ImVec2(2, 2) * scale, r, IM_COL32(0, 0, 0, (int)(80 * alpha)), 64);

    char buf[8];
    if (ballIdx == 0) { // الكرة البيضاء (بدون رقم)
        draw->AddCircleFilled(pos, r, IM_COL32(255, 255, 255, 255), 64);
        draw->AddCircleFilled(pos - ImVec2(r * 0.3f, r * 0.3f), r * 0.4f, IM_COL32(255, 255, 255, (int)(180 * alpha)), 32);
        draw->AddCircle(pos, r, IM_COL32(0, 0, 0, (int)(200 * alpha)), 64, border);
    }
    else if (ballIdx == 8) { // الكرة السوداء
        draw->AddCircleFilled(pos, r, IM_COL32(15, 15, 15, (int)(255 * alpha)), 64);
        draw->AddCircleFilled(pos - ImVec2(r * 0.3f, r * 0.3f), r * 0.3f, IM_COL32(60, 60, 60, (int)(150 * alpha)), 32);
        draw->AddCircleFilled(pos, eyeR, IM_COL32(255, 255, 255, (int)(255 * alpha)), 32);
        draw->AddCircle(pos, r, IM_COL32(0, 0, 0, (int)(255 * alpha)), 64, border);

        snprintf(buf, sizeof(buf), "8");
        drawNumber(buf);
    }
    else if (ballIdx >= 9 && ballIdx <= 15) { // الكرات المخططة
        draw->AddCircleFilled(pos, r, IM_COL32(245, 245, 245, (int)(255 * alpha)), 64);
        const float stripeH = r * 0.55f;
        draw->AddRectFilled(pos - ImVec2(r * 0.95f, stripeH), pos + ImVec2(r * 0.95f, stripeH), ballColor, 0.0f);
        draw->AddCircleFilled(pos - ImVec2(r * 0.3f, r * 0.3f), r * 0.3f, IM_COL32(255, 255, 255, (int)(100 * alpha)), 32);
        draw->AddCircleFilled(pos, eyeR, IM_COL32(255, 255, 255, (int)(255 * alpha)), 32);
        draw->AddCircle(pos, r, IM_COL32(0, 0, 0, (int)(255 * alpha)), 64, border);

        snprintf(buf, sizeof(buf), "%d", ballIdx);
        drawNumber(buf);
    }
    else { // الكرات الملونة (1-7)
        draw->AddCircleFilled(pos, r, ballColor, 64);
        draw->AddCircleFilled(pos - ImVec2(r * 0.3f, r * 0.3f), r * 0.35f, IM_COL32(255, 255, 255, (int)(120 * alpha)), 32);
        draw->AddCircleFilled(pos, eyeR, IM_COL32(255, 255, 255, (int)(255 * alpha)), 32);
        draw->AddCircle(pos, r, IM_COL32(0, 0, 0, (int)(255 * alpha)), 64, border);

        snprintf(buf, sizeof(buf), "%d", ballIdx);
        drawNumber(buf);
    }
}

static void DrawGoldLine(ImDrawList* dl, ImVec2 p1, ImVec2 p2, float thickness = 1.5f) {
    dl->AddLine(p1, p2, GOLD_GLOW, thickness + 6.0f);
    dl->AddLine(p1, p2, GOLD_DIM, thickness + 2.0f);
    dl->AddLine(p1, p2, GOLD_BRIGHT, thickness);
}

static void DrawNeonPanel(ImDrawList* dl, ImVec2 p1, ImVec2 p2, float rounding = 16.0f) {
    dl->AddRectFilled(p1, p2, BLACK_CARD, rounding);
    dl->AddRect(p1, p2, PURPLE_GLOW, rounding, 0, 7.0f);
    dl->AddRect(p1, p2, PURPLE_MAIN, rounding, 0, 1.4f);
}

static inline float NeonPulse(float time, float speed = 1.0f, float phase = 0.0f) {
    return 0.5f + 0.5f * sinf(time * speed + phase);
}

static void DrawTargetMenuBackdrop(ImDrawList* dl, ImVec2 p1, ImVec2 p2) {
    // قاعدة سوداء عميقة + لمعة فضية خفيفة من الأعلى
    const float uiA = ImGui::GetStyle().Alpha;
    dl->AddRectFilled(p1, p2, AlphaMul(IM_COL32(7, 7, 9, 252), uiA), 26.0f);
    const float h = p2.y - p1.y;
    dl->AddRectFilledMultiColor(ImVec2(p1.x + 14.0f, p1.y + 14.0f),
                                ImVec2(p2.x - 14.0f, p1.y + h * 0.38f),
                                AlphaMul(IM_COL32(210, 214, 224, 16), uiA), AlphaMul(IM_COL32(210, 214, 224, 16), uiA),
                                IM_COL32(210, 214, 224, 0),  IM_COL32(210, 214, 224, 0));
}

static void DrawTargetMenuFrame(ImDrawList* dl, ImVec2 p1, ImVec2 p2) {
    const float uiA = ImGui::GetStyle().Alpha;
    dl->AddRect(p1, p2, AlphaMul(IM_COL32(34, 34, 40, 220), uiA), 26.0f, 0, 10.0f);
    dl->AddRect(p1, p2, AlphaMul(IM_COL32(112, 116, 126, 235), uiA), 26.0f, 0, 2.6f);
    dl->AddRect(ImVec2(p1.x + 5.0f, p1.y + 5.0f),
                ImVec2(p2.x - 5.0f, p2.y - 5.0f),
                AlphaMul(IM_COL32(206, 210, 219, 70), uiA), 22.0f, 0, 1.2f);
}

static void DrawFutureBackdrop(ImDrawList* dl, ImVec2 p1, ImVec2 p2, float time) {
    const float w = p2.x - p1.x;
    const float h = p2.y - p1.y;
    const float pulse = NeonPulse(time, 1.8f);
    const ImU32 grid = IM_COL32(190, 195, 206, (int)(18.0f + pulse * 18.0f));
    const ImU32 magenta = IM_COL32(236, 239, 246, (int)(18.0f + pulse * 22.0f));

    dl->AddRectFilled(p1, p2, IM_COL32(5, 5, 7, 240), 24.0f);
    for (float x = p1.x - fmodf(time * 18.0f, 42.0f); x < p2.x + 42.0f; x += 42.0f)
        dl->AddLine(ImVec2(x, p1.y), ImVec2(x, p2.y), grid, 1.0f);
    for (float y = p1.y - fmodf(time * 12.0f, 42.0f); y < p2.y + 42.0f; y += 42.0f)
        dl->AddLine(ImVec2(p1.x, y), ImVec2(p2.x, y), grid, 1.0f);

    const float scanY = p1.y + fmodf(time * 95.0f, h + 80.0f) - 40.0f;
    dl->AddRectFilled(ImVec2(p1.x, scanY - 18.0f), ImVec2(p2.x, scanY + 18.0f), IM_COL32(206, 210, 219, 10), 0.0f);
    dl->AddLine(ImVec2(p1.x, scanY), ImVec2(p2.x, scanY), magenta, 1.5f);

    for (int i = 0; i < 7; ++i) {
        float phase = (float)i * 1.47f;
        float px = p1.x + fmodf(time * (16.0f + i * 3.0f) + i * 83.0f, w);
        float py = p1.y + fmodf(time * (9.0f + i * 2.0f) + i * 117.0f, h);
        float r = 1.5f + NeonPulse(time, 2.2f, phase) * 2.5f;
        dl->AddCircleFilled(ImVec2(px, py), r + 5.0f, IM_COL32(206, 210, 219, 18), 16);
        dl->AddCircleFilled(ImVec2(px, py), r, PURPLE_BRIGHT, 16);
    }
}


static void DrawNeonFrame(ImDrawList* dl, ImVec2 p1, ImVec2 p2, float time, float rounding = 24.0f) {
    float pulse = NeonPulse(time, 2.4f);
    dl->AddRect(p1, p2, IM_COL32(206, 210, 219, (int)(45 + pulse * 55)), rounding, 0, 9.0f);
    dl->AddRect(p1, p2, IM_COL32(236, 239, 246, (int)(55 + (1.0f - pulse) * 65)), rounding, 0, 3.0f);
    dl->AddRect(p1, p2, PURPLE_BRIGHT, rounding, 0, 1.5f);

    const float marker = 42.0f;
    dl->AddLine(ImVec2(p1.x, p1.y + marker), ImVec2(p1.x, p1.y + 8), GOLD_BRIGHT, 3.0f);
    dl->AddLine(ImVec2(p1.x, p1.y + 8), ImVec2(p1.x + marker, p1.y + 8), GOLD_BRIGHT, 3.0f);
    dl->AddLine(ImVec2(p2.x - marker, p2.y - 8), ImVec2(p2.x, p2.y - 8), PURPLE_BRIGHT, 3.0f);
    dl->AddLine(ImVec2(p2.x, p2.y - 8), ImVec2(p2.x, p2.y - marker), PURPLE_BRIGHT, 3.0f);
}

// ================================================================
// رسم شعار AimXCore الافتراضي (عندما لا توجد صورة)
// ================================================================
static void DrawAimXCoreLogo(ImDrawList* dl, ImVec2 center, float radius) {
    // شعار بسيط جميل: نجمة متحركة
    static float starRotation = 0.0f;
    starRotation += 0.03f;
    if (starRotation > PI * 2.0f) starRotation -= PI * 2.0f;
    
    const int points = 5;
    const float angleStep = (PI * 2.0f) / points;
    ImVec2 star[points];
    
    for (int i = 0; i < points; i++) {
        float angle = i * angleStep + starRotation;
        star[i] = ImVec2(
            center.x + cosf(angle) * radius * 0.8f,
            center.y + sinf(angle) * radius * 0.8f
        );
    }
    
    // رسم خطوط النجمة بلون نيون
    ImU32 neonColor = IM_COL32(255, 35, 190, 255);
    for (int i = 0; i < points; i++) {
        int next = (i + 2) % points;
        dl->AddLine(star[i], star[next], neonColor, 2.0f);
    }
    
    // دائرة وسط مركزية
    dl->AddCircleFilled(center, radius * 0.25f, IM_COL32(255, 100, 150, 255), 12);
    dl->AddCircle(center, radius * 0.25f, neonColor, 12, 1.5f);
    
    // حلقات متحركة حول الوسط
    float pulse = 0.5f + 0.5f * sinf(starRotation * 2.0f);
    dl->AddCircle(center, radius * 0.45f * pulse, IM_COL32(255, 35, 190, (int)(200 * pulse)), 12, 1.0f);
}

// مقياس موحد لخط المنيو: أكبر قليلًا وأكثر وضوحًا دون تضخيم مبالغ فيه.
static constexpr float MENU_READABLE_FONT_FACTOR = 1.12f;
static inline void SetMenuFontScale(float scale = 1.0f) {
    ImGui::SetWindowFontScale(scale * MENU_READABLE_FONT_FACTOR);
}

static GLuint QpPremiumUiIconTexture(int index) {
    if (index < 0 || index >= 20) return 0;
    static GLuint textures[20]{};
    static bool attempted[20]{};
    if (attempted[index]) return textures[index];
    attempted[index] = true;
    switch (index) {
        case 0: textures[index] = LoadTextureFromMemory(qp_premium_01_crown_png, sizeof(qp_premium_01_crown_png)); break;
        case 1: textures[index] = LoadTextureFromMemory(qp_premium_02_shield_png, sizeof(qp_premium_02_shield_png)); break;
        case 2: textures[index] = LoadTextureFromMemory(qp_premium_03_cue_png, sizeof(qp_premium_03_cue_png)); break;
        case 3: textures[index] = LoadTextureFromMemory(qp_premium_04_target_png, sizeof(qp_premium_04_target_png)); break;
        case 4: textures[index] = LoadTextureFromMemory(qp_premium_05_lightning_png, sizeof(qp_premium_05_lightning_png)); break;
        case 5: textures[index] = LoadTextureFromMemory(qp_premium_06_timer_png, sizeof(qp_premium_06_timer_png)); break;
        case 6: textures[index] = LoadTextureFromMemory(qp_premium_07_settings_png, sizeof(qp_premium_07_settings_png)); break;
        case 7: textures[index] = LoadTextureFromMemory(qp_premium_08_trophy_png, sizeof(qp_premium_08_trophy_png)); break;
        case 8: textures[index] = LoadTextureFromMemory(qp_premium_09_table_png, sizeof(qp_premium_09_table_png)); break;
        case 9: textures[index] = LoadTextureFromMemory(qp_premium_10_menu_png, sizeof(qp_premium_10_menu_png)); break;
        case 10: textures[index] = LoadTextureFromMemory(qp_premium_11_trajectory_png, sizeof(qp_premium_11_trajectory_png)); break;
        case 11: textures[index] = LoadTextureFromMemory(qp_premium_12_eye_png, sizeof(qp_premium_12_eye_png)); break;
        case 12: textures[index] = LoadTextureFromMemory(qp_premium_13_flame_png, sizeof(qp_premium_13_flame_png)); break;
        case 13: textures[index] = LoadTextureFromMemory(qp_premium_14_slider_png, sizeof(qp_premium_14_slider_png)); break;
        case 14: textures[index] = LoadTextureFromMemory(qp_premium_15_speed_png, sizeof(qp_premium_15_speed_png)); break;
        case 15: textures[index] = LoadTextureFromMemory(qp_premium_16_gem_png, sizeof(qp_premium_16_gem_png)); break;
        case 16: textures[index] = LoadTextureFromMemory(qp_premium_17_lock_png, sizeof(qp_premium_17_lock_png)); break;
        case 17: textures[index] = LoadTextureFromMemory(qp_premium_18_star_png, sizeof(qp_premium_18_star_png)); break;
        case 18: textures[index] = LoadTextureFromMemory(qp_premium_19_refresh_png, sizeof(qp_premium_19_refresh_png)); break;
        case 19: textures[index] = LoadTextureFromMemory(qp_premium_20_close_png, sizeof(qp_premium_20_close_png)); break;
    }
    return textures[index];
}

static void DrawPremiumUiIcon(ImDrawList* draw, int index, ImVec2 center, float size, float alpha) {
    if (!draw) return;
    const GLuint texture = QpPremiumUiIconTexture(index);
    if (!texture) return;
    const ImVec2 half(size * 0.5f, size * 0.5f);
    const int a = (int)(255.0f * ImClamp(alpha, 0.0f, 1.0f));
    draw->AddImage((ImTextureID)(intptr_t)texture, center - half, center + half,
                   ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, a));
}


// ================================================================
// زر التبديل (ToggleSwitch)
// ================================================================
static bool ToggleSwitch(const char* label, bool* v) {
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return false;
    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const float scale = 1.82f;
    const float height = 35.0f * scale;
    const float width = 61.0f * scale;
    const float radius = height * 0.5f;
    const auto langIt = persistent_int.find(O("iLang"));
    const bool rtl = langIt != persistent_int.end() && langIt->second == 1;
    const float labelFontSize = GetFontSize() * 1.10f;
    const float labelAvail = ImMax(32.0f, GetContentRegionAvail().x - width - 116.0f);
    const ImVec2 textSize = GetFont()->CalcTextSizeA(labelFontSize, labelAvail, labelAvail, label);
    const ImVec2 pos = window->DC.CursorPos;
    const ImVec2 size(GetContentRegionAvail().x, ImMax(height, textSize.y) + style.FramePadding.y * 2.0f + 23.0f);
    const ImRect bb(pos, pos + size);
    ItemSize(size, style.FramePadding.y);
    if (!ItemAdd(bb, id)) return false;
    bool hovered = false, held = false;
    const bool pressed = ButtonBehavior(bb, id, &hovered, &held);
    if (pressed) *v = !*v;

    static std::map<ImGuiID, float> switchAnim;
    static std::map<ImGuiID, float> hoverAnim;
    float& animT = switchAnim[id];
    float& hovT = hoverAnim[id];
    animT += ((*v ? 1.0f : 0.0f) - animT) * ImMin(1.0f, g.IO.DeltaTime * 12.0f);
    hovT += ((hovered ? 1.0f : 0.0f) - hovT) * ImMin(1.0f, g.IO.DeltaTime * 12.0f);
    ImDrawList* dl = window->DrawList;
    const float A = g.Style.Alpha;
    auto Ac = [&](int r, int gg, int b, int a) { return IM_COL32(r, gg, b, (int)(a * A)); };
    const float rounding = 18.0f;

    // Raised graphite panel with a stronger silver bevel and restrained emerald ON halo.
    dl->AddRectFilled(ImVec2(bb.Min.x, bb.Min.y + 6.0f), ImVec2(bb.Max.x, bb.Max.y + 6.0f), Ac(0, 0, 0, 142), rounding);
    const int base = 20 + (int)(hovT * 8.0f) + (int)(animT * 6.0f);
    dl->AddRectFilled(bb.Min, bb.Max, Ac(base, base + 1, base + 5, 255), rounding);
    dl->AddRectFilled(ImVec2(bb.Min.x + rounding, bb.Min.y + 1.0f), ImVec2(bb.Max.x - rounding, bb.Min.y + 3.4f), Ac(255, 255, 255, (int)(28 + animT * 34)), 1.0f);
    dl->AddLine(ImVec2(bb.Min.x + rounding + 3.0f,bb.Max.y-2.0f),ImVec2(bb.Max.x-rounding-3.0f,bb.Max.y-2.0f),Ac(0,0,0,90),1.0f);
    dl->AddRect(bb.Min, bb.Max, Ac(61 + (int)(animT * 155), 63 + (int)(animT * 157), 71 + (int)(animT * 160), (int)(220 + animT * 35)), rounding, 0, 1.5f + animT * 1.0f);
    if (animT > 0.02f) {
        const float accentX = rtl ? bb.Max.x - 4.0f : bb.Min.x;
        dl->AddRectFilled(ImVec2(accentX, bb.Min.y + 12.0f), ImVec2(accentX + 3.0f, bb.Max.y - 12.0f), Ac(211, 220, 231, (int)(animT * 185.0f)), 2.0f);
        dl->AddRect(bb.Min, bb.Max, Ac(82, 189, 142, (int)(animT * 55.0f)), rounding, 0, 3.2f);
        dl->AddRect(ImVec2(bb.Min.x+3.0f,bb.Min.y+3.0f),ImVec2(bb.Max.x-3.0f,bb.Max.y-3.0f),Ac(160,222,190,(int)(animT*38.0f)),rounding-3.0f,0,1.0f);
    }
    if (held) dl->AddRectFilled(bb.Min, bb.Max, Ac(255, 255, 255, 17), rounding);

    const ImVec2 togglePos(rtl ? bb.Min.x + 20.0f : bb.Max.x - width - 20.0f, bb.Min.y + (size.y - height) * 0.5f);
    const ImVec2 toggleEnd(togglePos.x + width, togglePos.y + height);
    const float switchT = rtl ? 1.0f - animT : animT;
    const ImVec4 offColor(0.105f, 0.11f, 0.13f, 1.0f);
    const ImVec4 onColor(0.89f, 0.90f, 0.93f, 1.0f);
    ImVec4 bgColorV = ImLerp(offColor, onColor, animT);
    bgColorV.w *= A;
    if (animT > 0.04f) {
        dl->AddRect(ImVec2(togglePos.x - 3.0f, togglePos.y - 3.0f), ImVec2(toggleEnd.x + 3.0f, toggleEnd.y + 3.0f), Ac(109, 223, 165, (int)(animT * 52.0f)), radius + 3.0f, 0, 3.0f);
        dl->AddRect(ImVec2(togglePos.x - 1.0f, togglePos.y - 1.0f), ImVec2(toggleEnd.x + 1.0f, toggleEnd.y + 1.0f), Ac(205, 213, 225, (int)(animT * 110.0f)), radius + 1.0f, 0, 1.1f);
    }
    dl->AddRectFilled(togglePos, toggleEnd, ImColor(bgColorV), radius);
    dl->AddRect(togglePos, toggleEnd, Ac(105, 108, 117, 205), radius, 0, 1.2f);
    const float knobX = togglePos.x + radius + (width - height) * switchT;
    const float knobY = togglePos.y + radius;
    const float knobR = radius - 6.0f;
    dl->AddCircleFilled(ImVec2(knobX + 1.8f, knobY + 2.6f), knobR + 2.5f, Ac(0, 0, 0, 150));
    dl->AddCircleFilled(ImVec2(knobX, knobY), knobR, animT > 0.5f ? Ac(18, 20, 23, 255) : Ac(229, 231, 236, 255));
    dl->AddCircle(ImVec2(knobX, knobY), knobR, Ac(255, 255, 255, 155), 32, 1.7f);
    dl->AddCircle(ImVec2(knobX-1.0f,knobY-1.0f),knobR-2.0f,Ac(125,129,139,95),28,0.9f);
    if (animT > 0.15f) dl->AddCircleFilled(ImVec2(knobX, knobY), knobR * 0.36f, Ac(224, 228, 235, (int)(animT * 255.0f)));

    const float iconX = rtl ? bb.Max.x - 37.0f : bb.Min.x + 37.0f;
    const ImVec2 iconCenter(iconX, bb.Min.y + size.y * 0.5f);
    dl->AddCircleFilled(ImVec2(iconCenter.x+1.0f,iconCenter.y+2.0f),18.0f,Ac(0,0,0,115),28);
    dl->AddCircleFilled(iconCenter, 17.5f, Ac(34, 37, 44, 255), 32);
    dl->AddCircle(iconCenter, 17.5f, Ac(111, 115, 126, 220), 32, 1.3f);
    dl->AddCircle(ImVec2(iconCenter.x-1.0f,iconCenter.y-1.0f),14.5f,Ac(255,255,255,22),28,0.8f);
    unsigned iconHash = 2166136261u;
    for (const unsigned char* p = (const unsigned char*)label; *p; ++p) { iconHash ^= *p; iconHash *= 16777619u; }
    DrawPremiumUiIcon(dl, (int)(iconHash % 20u), iconCenter, 29.0f, A * (0.82f + animT * 0.18f));
    const float textX = rtl ? bb.Max.x - textSize.x - 65.0f : bb.Min.x + 65.0f;
    dl->AddText(GetFont(), labelFontSize, ImVec2(textX, bb.Min.y + (size.y - textSize.y) * 0.5f),
                Ac(224 + (int)(hovT * 20), 226 + (int)(hovT * 18), 232 + (int)(hovT * 16), 255), label);
    return pressed;
}

// ================================================================
// دوال AutoQueue و AutoPlay
// ================================================================
static int GetAutoQueueDelay() {
    switch (persistent_int["iAutoQueue_Speed"]) {
        case 0: return 1000;   // سريع: ثانية واحدة
        case 1: return 3000;   // متوسط: 3 ثوانٍ
        default:
        case 2: return 8000;   // بطيء: 8 ثوانٍ
    }
}

static int GetAutoPlayShotDelay() {
    switch (persistent_int["iAutoPlay_Speed"]) {
        case 0: return 0;
        case 1: return 3000;
        default:
        case 2: return 5000;
    }
}

// ================================================================
// زوايا الطاولة (Table Corners)
// ================================================================
// لكل زاوية من زوايا الطاولة الأربع (أعلى اليسار/اليمين، أسفل اليسار/اليمين)
// شريطان: X (أفقي) و Y (عمودي). القيمة الموجبة تحرّك الزاوية يمينًا / للأسفل،
// والسالبة يسارًا / للأعلى. التعديل يُطبَّق على كل ما يرسمه المنيو فوق الطاولة
// (خطوط التنبؤ، دوائر النهاية، الجيوب، مسارات الكرات) بتدرّج سلس:
// النقطة القريبة من زاوية تتأثر بها أكثر من النقطة البعيدة عنها.
// وحدة الخطوة نسبية لعرض الطاولة على الشاشة فتناسب أي جهاز وأي دقة.
static const int TABLE_CORNER_RANGE = 40;

static int& TableCornerValue(int corner, int axis) {   // corner: 0=TL 1=TR 2=BL 3=BR ، axis: 0=X 1=Y
    switch (corner * 2 + axis) {
        case 0:  return persistent_int[O("iCornerTL_X")];
        case 1:  return persistent_int[O("iCornerTL_Y")];
        case 2:  return persistent_int[O("iCornerTR_X")];
        case 3:  return persistent_int[O("iCornerTR_Y")];
        case 4:  return persistent_int[O("iCornerBL_X")];
        case 5:  return persistent_int[O("iCornerBL_Y")];
        case 6:  return persistent_int[O("iCornerBR_X")];
        default: return persistent_int[O("iCornerBR_Y")];
    }
}

static bool   g_cornerBoxValid = false;
static bool   g_cornerAny      = false;
static ImVec2 g_cornerBoxMin(0.0f, 0.0f);
static ImVec2 g_cornerBoxMax(0.0f, 0.0f);
static float  g_cornerOff[4][2] = {};

// يُستدعى مرة واحدة كل إطار قبل الرسم: يحدد مستطيل الطاولة على الشاشة من مواقع
// الجيوب الستة الحقيقية، ويقرأ قيم الأشرطة مرة واحدة (بدل قراءتها لكل نقطة).
template <typename PocketArray>
static void UpdateTableCornerBox(PocketArray& pockets) {
    float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
    g_cornerBoxValid = false;
    for (int i = 0; i < 6; i++) {
        auto s = WorldToScreen(pockets[i]);
        const float x = (float)s.x, y = (float)s.y;
        if (!std::isfinite(x) || !std::isfinite(y)) return;
        if (x < minX) minX = x;
        if (x > maxX) maxX = x;
        if (y < minY) minY = y;
        if (y > maxY) maxY = y;
    }
    if (maxX - minX < 50.0f || maxY - minY < 50.0f) return;

    g_cornerAny = false;
    const float unit = (maxX - minX) * 0.002f;
    for (int c = 0; c < 4; ++c) {
        for (int a = 0; a < 2; ++a) {
            int v = TableCornerValue(c, a);
            if (v < -TABLE_CORNER_RANGE) v = -TABLE_CORNER_RANGE;
            if (v >  TABLE_CORNER_RANGE) v =  TABLE_CORNER_RANGE;
            g_cornerOff[c][a] = (float)v * unit;
            if (v != 0) g_cornerAny = true;
        }
    }
    g_cornerBoxMin = ImVec2(minX, minY);
    g_cornerBoxMax = ImVec2(maxX, maxY);
    g_cornerBoxValid = true;
}

// إزاحة نقطة على الشاشة حسب قربها من كل زاوية (تداخل ثنائي الاتجاه).
static ImVec2 ApplyTableCornerWarp(ImVec2 p) {
    if (!g_cornerBoxValid || !g_cornerAny) return p;
    const float w = g_cornerBoxMax.x - g_cornerBoxMin.x;
    const float h = g_cornerBoxMax.y - g_cornerBoxMin.y;
    if (w < 1.0f || h < 1.0f) return p;
    float u = (p.x - g_cornerBoxMin.x) / w;
    float v = (p.y - g_cornerBoxMin.y) / h;
    u = u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
    v = v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
    const float wTL = (1.0f - u) * (1.0f - v);
    const float wTR = u * (1.0f - v);
    const float wBL = (1.0f - u) * v;
    const float wBR = u * v;
    p.x += wTL * g_cornerOff[0][0] + wTR * g_cornerOff[1][0] + wBL * g_cornerOff[2][0] + wBR * g_cornerOff[3][0];
    p.y += wTL * g_cornerOff[0][1] + wTR * g_cornerOff[1][1] + wBL * g_cornerOff[2][1] + wBR * g_cornerOff[3][1];
    return p;
}

// بديل WorldToScreen داخل المنيو: نفس التحويل الأصلي ثم تطبيق تعديل الزوايا.
template <typename WorldPos>
static ImVec2 WorldToScreenAdj(WorldPos&& world) {
    auto s = WorldToScreen(std::forward<WorldPos>(world));
    return ApplyTableCornerWarp(ImVec2((float)s.x, (float)s.y));
}

static ImU32 CueSkinAccent(int skin, int alpha=255) {
    switch(skin){
        case 1:return IM_COL32(245,42,58,alpha);   // Obsidian Crimson
        case 2:return IM_COL32(242,190,83,alpha);  // Sovereign Gold
        case 3:return IM_COL32(106,221,255,alpha); // Arctic Prism
        case 4:return IM_COL32(64,225,151,alpha);  // Emerald Carbon
        case 5:return IM_COL32(198,97,255,alpha);  // Violet Phantom
        case 6:return IM_COL32(255,211,94,alpha);   // Archangel
        case 7:return IM_COL32(72,153,255,alpha);   // Archon
        case 8:return IM_COL32(205,110,255,alpha);  // Valkyrie
        case 9:return IM_COL32(255,78,28,alpha);    // Firestorm
        case 10:return IM_COL32(39,232,235,alpha);  // Atlantis
        case 11:return IM_COL32(92,164,255,alpha);  // Crystal Blade
        case 12:return IM_COL32(247,187,47,alpha);  // Excalibur
        case 13:return IM_COL32(136,71,255,alpha);  // Kraken
        case 14:return IM_COL32(48,223,255,alpha);  // Mechatronic
        case 15:return IM_COL32(255,70,36,alpha);   // Phoenix
        default:return IM_COL32(230,232,239,alpha);
    }
}
static ImU32 CueSkinBody(int skin, int alpha=255) {
    switch(skin){
        case 1:return IM_COL32(17,19,23,alpha);
        case 2:return IM_COL32(42,31,17,alpha);
        case 3:return IM_COL32(19,31,47,alpha);
        case 4:return IM_COL32(14,36,29,alpha);
        case 5:return IM_COL32(31,20,44,alpha);
        default:return IM_COL32(26,27,31,alpha);
    }
}
static GLuint CueSkinLogoTexture() {
    static GLuint texture=0;
    if(!texture)texture=LoadTextureFromMemory(cue_vanthor_logo_png,cue_vanthor_logo_png_size);
    return texture;
}
static void DrawCueSkinVector(ImDrawList* draw, ImVec2 a, ImVec2 b, int skin, float scale, bool glow=true) {
    if(!draw||skin<1||skin>5)return;
    const float dx=b.x-a.x,dy=b.y-a.y,len=sqrtf(dx*dx+dy*dy);
    if(!std::isfinite(len)||len<8.0f)return;
    const ImVec2 axis(dx/len,dy/len),normal(-dy/len,dx/len);
    const float s=std::clamp(scale,0.25f,2.0f);
    const int segments=24;
    for(int i=0;i<segments;++i){
        const float t0=(float)i/segments,t1=(float)(i+1)/segments,tm=(t0+t1)*0.5f;
        const ImVec2 p0(a.x+dx*t0,a.y+dy*t0),p1(a.x+dx*t1,a.y+dy*t1);
        const float width=(2.5f+3.7f*(1.0f-tm))*s;
        // Leave the final segment next to the cue ball free of glow.
        if(glow&&i<segments-1)draw->AddLine(p0,p1,CueSkinAccent(skin,36),width+5.0f*s);
        draw->AddLine(p0,p1,CueSkinBody(skin),width);
        draw->AddLine(p0,p1,CueSkinAccent(skin,(i%4==0)?255:190),std::max(0.8f,0.95f*s));
        // Fine metallic side rail gives the cue a polished, non-flat finish.
        const float side=(i%2==0?1.0f:-1.0f)*width*0.34f;
        draw->AddLine(ImVec2(p0.x+normal.x*side,p0.y+normal.y*side),
                      ImVec2(p1.x+normal.x*side,p1.y+normal.y*side),
                      IM_COL32(255,255,255,78),std::max(0.65f,0.7f*s));
    }
    // Signature ferrules and engraved bands, kept strictly on the shaft.
    const int bands=(skin==2)?7:5;
    for(int i=0;i<bands;++i){
        const float t=0.08f+(0.84f*(float)i/(std::max(1,bands-1)));
        const ImVec2 c(a.x+dx*t,a.y+dy*t);
        const float radius=(2.4f+2.4f*(1.0f-t))*s;
        const ImU32 band=CueSkinAccent(skin,(i%2==0)?235:150);
        draw->AddLine(ImVec2(c.x-normal.x*radius,c.y-normal.y*radius),
                      ImVec2(c.x+normal.x*radius,c.y+normal.y*radius),band,1.2f*s);
        if(skin==2){
            const float sep=1.1f*s;
            draw->AddLine(ImVec2(c.x-axis.x*sep-normal.x*radius,c.y-axis.y*sep-normal.y*radius),
                          ImVec2(c.x-axis.x*sep+normal.x*radius,c.y-axis.y*sep+normal.y*radius),IM_COL32(255,224,150,210),0.75f*s);
        }else if(skin==3||skin==5){
            const float d=1.2f*s;
            draw->AddLine(ImVec2(c.x-axis.x*d-normal.x*d,c.y-axis.y*d-normal.y*d),
                          ImVec2(c.x+axis.x*d+normal.x*d,c.y+axis.y*d+normal.y*d),IM_COL32(245,255,255,200),0.8f*s);
            if(skin==5)draw->AddCircle(c,1.9f*s,CueSkinAccent(skin,210),12,0.75f*s);
        }else if(skin==4){
            const float d=1.4f*s;
            draw->AddLine(ImVec2(c.x-axis.x*d-normal.x*radius,c.y-axis.y*d-normal.y*radius),
                          ImVec2(c.x+axis.x*d+normal.x*radius,c.y+axis.y*d+normal.y*radius),CueSkinAccent(skin,190),0.75f*s);
        }else if(skin==1&&i%2==0){
            const float d=1.1f*s;
            draw->AddLine(ImVec2(c.x-axis.x*d-normal.x*radius,c.y-axis.y*d-normal.y*radius),
                          ImVec2(c.x+axis.x*d+normal.x*radius,c.y+axis.y*d+normal.y*radius),IM_COL32(255,112,120,205),0.75f*s);
        }
    }
    // Butt cap, tip ferrule, and two restrained glints.
    const float butt=(3.0f+2.0f*s),tip=1.4f*s;
    draw->AddCircleFilled(a,butt,CueSkinAccent(skin,245),16);
    draw->AddCircleFilled(a,butt*0.52f,CueSkinBody(skin),12);
    draw->AddLine(ImVec2(b.x-normal.x*tip,b.y-normal.y*tip),
                  ImVec2(b.x+normal.x*tip,b.y+normal.y*tip),IM_COL32(245,247,255,235),1.2f*s);
    for(float t:{0.31f,0.68f}){
        const ImVec2 c(a.x+dx*t,a.y+dy*t);const float r=1.8f*s;
        draw->AddLine(ImVec2(c.x-normal.x*r,c.y-normal.y*r),ImVec2(c.x+normal.x*r,c.y+normal.y*r),IM_COL32(255,255,255,210),0.8f*s);
    }
}
static void DrawCueSkinPreview(ImDrawList* draw, ImVec2 min, ImVec2 max, int skin) {
    const float y=(min.y+max.y)*0.5f;
    const ImVec2 a(min.x+10.0f,y),b(max.x-10.0f,y);
    DrawCueSkinVector(draw,a,b,skin,0.9f,true);
}
static GLuint LegendaryCueTexture(int skin) {
    static GLuint textures[kLegendaryCueAssetCount] = {};
    const int index = skin - 1;
    if(index < 0 || index >= kLegendaryCueAssetCount) return 0;
    if(!textures[index]) {
        const auto& asset = kLegendaryCueAssets[index];
        textures[index] = LoadTextureFromMemory(asset.bytes, asset.size);
    }
    return textures[index];
}
static void DrawLegendaryCueImage(ImDrawList* draw, ImVec2 butt, ImVec2 tip, int skin, float scale=1.0f) {
    if(!draw) return;
    const GLuint texture = LegendaryCueTexture(skin);
    if(!texture) return;
    const float dx=tip.x-butt.x,dy=tip.y-butt.y,len=sqrtf(dx*dx+dy*dy);
    if(!std::isfinite(len)||len<8.0f) return;
    const ImVec2 normal(-dy/len,dx/len);
    // Source cue textures are portrait (about 106x790); preserve their natural
    // aspect ratio instead of squeezing the full cue into a thin strip.
    const float halfWidth=std::clamp(len*0.067f*scale,3.0f,40.0f);
    const ImVec2 p1=butt-normal*halfWidth,p2=butt+normal*halfWidth;
    const ImVec2 p3=tip+normal*halfWidth,p4=tip-normal*halfWidth;
    draw->AddImageQuad((ImTextureID)(intptr_t)texture,p1,p2,p3,p4,
                       ImVec2(0,0),ImVec2(1,0),ImVec2(1,1),ImVec2(0,1),IM_COL32_WHITE);
}
static void DrawLegendaryCueAura(ImDrawList* draw, ImVec2 butt, ImVec2 tip, int skin, float scale=1.0f) {
    if(!draw || skin<1 || skin>10) return;
    const float dx=tip.x-butt.x,dy=tip.y-butt.y,len=sqrtf(dx*dx+dy*dy);
    if(!std::isfinite(len)||len<8.0f) return;
    const ImVec2 axis(dx/len,dy/len), normal(-dy/len,dx/len);
    const float time=(float)ImGui::GetTime(), pulse=0.72f+0.28f*sinf(time*4.2f);
    const float width=std::clamp(len*0.035f*scale,3.0f,28.0f);
    for(int layer=3;layer>=1;--layer) {
        const int alpha=(int)(10.0f+layer*9.0f*pulse);
        draw->AddLine(butt-axis*2.0f,tip+axis*2.0f,CueSkinAccent(skin,alpha),width+layer*4.0f);
    }
    // Moving energy shards give the full cue a restrained animated highlight.
    for(int i=0;i<4;++i) {
        float t=fmodf(time*0.18f+i*0.27f,1.0f);
        ImVec2 c=butt+(tip-butt)*t;
        const float r=(1.6f+1.3f*pulse)*scale;
        draw->AddLine(c-normal*r*2.0f,c+normal*r*2.0f,IM_COL32(255,255,255,(int)(90.0f*pulse)),1.0f*scale);
        draw->AddCircleFilled(c,r,CueSkinAccent(skin,(int)(125.0f*pulse)),10);
    }
}
static void DrawLegendaryCuePreview(ImDrawList* draw, ImVec2 min, ImVec2 max, int skin) {
    DrawLegendaryCueImage(draw, ImVec2(min.x+9.0f,(min.y+max.y)*0.5f),
                          ImVec2(max.x-9.0f,(min.y+max.y)*0.5f), skin, 0.75f);
}
static void DrawSelectedCueSkin(ImDrawList* draw, Table& table, VisualCue cue) {
    if(!draw)return;
    const int skin=persistent_int[O("iCueSkin")];
    if(skin<1||skin>10||!cue)return;
    VisualGuide guide=cue.mVisualGuide();if(!guide)return;
    auto& balls=table.mBalls();
    if(!balls||balls.Count<1)return;
    Ball cueBall=balls[0];if(!cueBall||!cueBall.isOnTable())return;
    // The cue overlay belongs to the aiming phase only. Do not anchor it to
    // the cue ball while any ball is rolling after a shot.
    for(int i=0;i<balls.Count;++i){
        Ball ball=balls[i];if(!ball||!ball.isOnTable())continue;
        const Vec2d velocity=ball.velocity();
        if(std::isfinite(velocity.x)&&std::isfinite(velocity.y)&&
           velocity.x*velocity.x+velocity.y*velocity.y>1.0e-6)return;
    }
    auto properties=table.mTableProperties();
    const double tableLength=properties.getLength(),angle=guide.mAimAngle();
    if(!std::isfinite(tableLength)||tableLength<=0.0||!std::isfinite(angle))return;
    const Vec2d cueWorld=cueBall.position();
    const ImVec2 center=WorldToScreenAdj(cueWorld);
    const Vec2d direction(cos(angle),sin(angle));
    const ImVec2 back=WorldToScreenAdj(cueWorld-direction*(tableLength*0.52));
    if(!std::isfinite(center.x)||!std::isfinite(center.y)||!std::isfinite(back.x)||!std::isfinite(back.y))return;
    const float dx=back.x-center.x,dy=back.y-center.y,len=sqrtf(dx*dx+dy*dy);
    if(!std::isfinite(len)||len<40.0f)return;
    float ballRadius=10.0f;const double wr=cueBall.radius();
    if(std::isfinite(wr)&&wr>0.0&&wr<100.0){
        const ImVec2 edge=WorldToScreenAdj(cueWorld+Vec2d(wr,0.0));
        const float rx=edge.x-center.x,ry=edge.y-center.y,pr=sqrtf(rx*rx+ry*ry);
        if(std::isfinite(pr)&&pr>2.0f&&pr<60.0f)ballRadius=pr;
    }
    const ImVec2 axis(dx/len,dy/len);
    ImVec2 shaftStart(center.x+axis.x*(ballRadius+3.5f),center.y+axis.y*(ballRadius+3.5f));
    ImVec2 shaftEnd(back.x-axis.x*4.0f,back.y-axis.y*4.0f);
    // Keep the custom skin visible during the power stroke. The game moves
    // the real cue away from the cue ball as power increases; translate both
    // ends by the same amount so the overlay follows that motion.
    const float shotPower=(float)cue.getShotPower(true);
    const float powerRatio=std::clamp(shotPower/666.0f,0.0f,1.0f);
    const float pullRange=std::max(ballRadius*2.0f,len*0.20f);
    const float pullDistance=pullRange*powerRatio;
    // axis points from the cue ball toward the butt (the pull direction),
    // so increasing power must translate the complete skin along +axis.
    shaftStart.x+=axis.x*pullDistance;
    shaftStart.y+=axis.y*pullDistance;
    shaftEnd.x+=axis.x*pullDistance;
    shaftEnd.y+=axis.y*pullDistance;
    const float scale=std::clamp(len/220.0f,0.45f,1.65f);
    // The extracted PNG contains the entire cue (butt, shaft, ornaments and
    // tip), so render it as one rotated quad instead of drawing only a shaft
    // segment. This fixes the previous half-cue clipping problem.
    if(persistent_bool[O("bCueAuraFX")]) DrawLegendaryCueAura(draw,shaftEnd,shaftStart,skin,scale);
    DrawLegendaryCueImage(draw,shaftEnd,shaftStart,skin,scale);
}

// Convert each prediction point through the same table-corner-adjusted
// transform. Split at invalid samples or impossible jumps so a single bad
// simulator point cannot draw a diagonal across the table.
static std::vector<ImVec2> BuildAccurateScreenPath(const std::vector<Vec2d>& positions) {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float maxJump = 2.5f * sqrtf((float)(Width * Width + Height * Height));
    std::vector<ImVec2> path;
    path.reserve(positions.size() + 4);
    bool havePrevious = false;
    ImVec2 previous(0.0f, 0.0f);
    for (const auto& world : positions) {
        const ImVec2 point = WorldToScreenAdj(world);
        if (!std::isfinite(point.x) || !std::isfinite(point.y)) {
            if (havePrevious) path.emplace_back(nan, nan);
            havePrevious = false;
            continue;
        }
        if (havePrevious) {
            const float dx = point.x - previous.x;
            const float dy = point.y - previous.y;
            const float distanceSq = dx * dx + dy * dy;
            if (distanceSq < 0.16f) continue; // duplicate within 0.4 screen px
            if (distanceSq > maxJump * maxJump) {
                path.emplace_back(nan, nan);
                havePrevious = false;
            }
        }
        path.push_back(point);
        previous = point;
        havePrevious = true;
    }
    return path;
}

static inline bool IsFiniteScreenPoint(const ImVec2& p) {
    return std::isfinite(p.x) && std::isfinite(p.y);
}

// لم يعد حجم الجيوب يُضبط من المنيو (استُبدلت الخانة بضبط الزوايا)،
// لذلك بقي المقياس ثابتًا حتى لا تؤثر قيم قديمة محفوظة على حلقة الجيب.
static float GetTableScale() {
    return 1.0f;
}

// ================================================================
// أنماط خطوط التنبؤ: ثلاثة فقط.
//   النمط الأول  (iLineStyle = 0) : داخل هذا الملف (menu.h)
//   النمط الثاني (iLineStyle = 1) : pattern_2_.h
//   النمط الخامس (iLineStyle = 5) : pattern_5_.h
// رقم الملف = رقم النمط الذي بداخله.
// ================================================================
#include "pattern_2_.h"
#include "pattern_5_.h"

static constexpr int LINE_STYLE_1 = 0;
static constexpr int LINE_STYLE_2 = 1;
static constexpr int LINE_STYLE_3 = 2;
static constexpr int LINE_STYLE_4 = 3;
static constexpr int LINE_STYLE_5 = 5;

// Preserve saved settings and accept the five available line styles.
static inline int SanitizeLineStyle(int style) {
    return (style == LINE_STYLE_2 || style == LINE_STYLE_3 ||
            style == LINE_STYLE_4 || style == LINE_STYLE_5) ? style : LINE_STYLE_1;
}

static inline ImU32 LineColorAlpha(ImU32 color, int alpha) {
    return (color & 0x00FFFFFFu) | ((ImU32)ImClamp(alpha, 0, 255) << 24);
}

static inline ImU32 AuroraColor(float phase, int alpha) {
    const float tau = 6.28318530718f;
    const int r = (int)(128.0f + 127.0f * sinf(phase));
    const int g = (int)(128.0f + 127.0f * sinf(phase + tau / 3.0f));
    const int b = (int)(128.0f + 127.0f * sinf(phase + 2.0f * tau / 3.0f));
    return IM_COL32(r, g, b, ImClamp(alpha, 0, 255));
}

static void DrawPredictionLineStyle(ImDrawList* draw, int ballIdx,
                                    const std::vector<Vec2d>& positions,
                                    float thickness, int style) {
    if (style == LINE_STYLE_5) {
        Pattern5::Draw(draw, ballIdx, positions, thickness, GetEndCircleScale());
        return;
    }
    if (style == LINE_STYLE_2) {
        Pattern2::DrawLine(draw, ballIdx, positions, thickness);
        return;
    }

    const std::vector<ImVec2> path = BuildAccurateScreenPath(positions);
    if (path.size() < 2) return;
    const ImU32 ballColor = GetOriginalBallColor(ballIdx);
    const float time = (float)ImGui::GetTime();
    const int baseAlpha = (int)(255.0f * ImClamp(ESPLineAlpha(), 0.20f, 1.0f));
    float dashPhase = time * 34.0f;
    int segment = 0;
    bool havePrevious = false;
    ImVec2 previous(0.0f, 0.0f);

    for (const ImVec2& point : path) {
        if (!IsFiniteScreenPoint(point)) { havePrevious = false; continue; }
        if (!havePrevious) { previous = point; havePrevious = true; continue; }
        const float dx = point.x - previous.x;
        const float dy = point.y - previous.y;
        if (dx * dx + dy * dy >= 0.16f) {
            if (style == LINE_STYLE_3) { // AURORA: layered neon gradient with a crisp core
                const ImU32 glow = AuroraColor(time * 0.85f + segment * 0.12f, (int)(baseAlpha * 0.24f));
                const ImU32 mid = AuroraColor(time * 0.85f + segment * 0.12f + 0.45f, (int)(baseAlpha * 0.82f));
                draw->AddLine(previous, point, glow, thickness + 8.0f);
                draw->AddLine(previous, point, mid, thickness + 2.0f);
                draw->AddLine(previous, point, IM_COL32(238, 255, 255, (int)(baseAlpha * 0.88f)), ImMax(0.9f, thickness * 0.42f));
            } else if (style == LINE_STYLE_4) { // PRISM: ball-colored beam with moving spectral glints
                draw->AddLine(previous, point, LineColorAlpha(ballColor, (int)(baseAlpha * 0.20f)), thickness + 8.0f);
                draw->AddLine(previous, point, LineColorAlpha(ballColor, baseAlpha), thickness + 1.0f);
                const ImU32 prism = AuroraColor(time * 1.15f + segment * 0.24f, (int)(baseAlpha * 0.92f));
                dashPhase = AddDashedLine(draw, previous, point, prism,
                                           ImMax(1.0f, thickness * 0.48f),
                                           9.0f, 34.0f, dashPhase);
                draw->AddCircleFilled(point, ImMax(1.0f, thickness * 0.42f),
                                      IM_COL32(255, 255, 255, (int)(baseAlpha * 0.78f)), 8);
            } else { // SOLID: restrained halo around a sharp line
                draw->AddLine(previous, point, LineColorAlpha(ballColor, (int)(baseAlpha * 0.14f)), thickness + 4.0f);
                draw->AddLine(previous, point, LineColorAlpha(ballColor, baseAlpha), thickness);
            }
            ++segment;
        }
        previous = point;
    }
}

static bool IsExpired() {
    // استخدام g_ExpiryTime من keylogin.h
    if (g_ExpiryTime <= 0) return false; // لم يتم استلام وقت من السيرفر
    return (int64_t)time(nullptr) >= g_ExpiryTime;
}

INLINE void DrawExpired(ImGuiIO& io) {
    float winW = g_menu.sidebarWidth;
    SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    SetNextWindowSize(ImVec2(winW, 0), ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.02f, 0.02f, 0.03f, 0.97f));
    PushStyleColor(ImGuiCol_Border,   GOLD_VEC4);
    PushStyleVar(ImGuiStyleVar_WindowRounding,   20.0f);
    PushStyleVar(ImGuiStyleVar_WindowPadding,    ImVec2(30.0f, 30.0f));
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);

    if (Begin(O("##ExpiredWin"), nullptr,
              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
              ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings |
              ImGuiWindowFlags_AlwaysAutoResize)) {

        SetMenuFontScale(1.6f);
        ImVec2 titleSz = CalcTextSize(O("MOD EXPIRED"));
        SetCursorPosX((winW - 60.0f - titleSz.x) * 0.5f);
        TextColored(GOLD_VEC4, "%s", O("MOD EXPIRED"));
        SetMenuFontScale(1.0f);

        Dummy(ImVec2(0, 8));
        
        // عرض وقت الانتهاء المستلم من السيرفر
        if (g_ExpiryTime > 0) {
            char expiryInfo[128];
            int64_t now_ts = (int64_t)time(nullptr);
            int64_t diff = g_ExpiryTime - now_ts;
            if (diff > 0) {
                int days = (int)(diff / 86400);
                int hours = (int)((diff % 86400) / 3600);
                int mins = (int)((diff % 3600) / 60);
                snprintf(expiryInfo, sizeof(expiryInfo), "Expired: %dd %dh %dm", days, hours, mins);
            } else {
                snprintf(expiryInfo, sizeof(expiryInfo), "Expired");
            }
            PushTextWrapPos(GetCursorPosX() + winW - 60.0f);
            TextColored(GREY_GOLD_VEC4, "%s", expiryInfo);
            PopTextWrapPos();
        }
        
        Dummy(ImVec2(0, 8));
        PushTextWrapPos(GetCursorPosX() + winW - 60.0f);
        TextColored(GREY_GOLD_VEC4, "%s", O("https://t.me/VANTHOR1"));
        PopTextWrapPos();
        Dummy(ImVec2(0, 10));
    }
    End();
    PopStyleVar(3);
    PopStyleColor(2);
}

// ================================================================
// دوال قراءة النصوص
// ================================================================
static std::string ReadNSString(ptr str) {
    if (!str) return "null";
    int32_t len = F(int32_t, str + 0x10);
    if (len <= 0 || len > 512) return "?";
    std::string result;
    result.reserve(len);
    for (int32_t i = 0; i < len; i++) {
        uint16_t ch = F(uint16_t, str + 0x14 + i * 2);
        result += (ch > 0 && ch < 128) ? (char)ch : '?';
    }
    return result;
}

static inline const char* L(const char* en, const char* ar) {
    return persistent_int["iLang"] == 1 ? ar : en;
}

static const ImWchar* GetArabicGlyphRanges() {
    static const ImWchar ranges[] = {
        0x0020, 0x00FF,
        0x0600, 0x06FF,
        0x0750, 0x077F,
        0xFB50, 0xFDFF,
        0xFE70, 0xFEFF,
        0,
    };
    return ranges;
}

// ================================================================
// دائرة البداية (الدائرة الحمراء عند نقطة الإطلاق): تشغيل/إيقاف + حجم مستقل.
// الافتراضي: مفعّلة حتى تبقى كما كانت في النمط الأول.
// ================================================================
static bool IsStartCircleEnabled() {
    if (!persistent_bool.count(O("bStartCircle")))
        persistent_bool[O("bStartCircle")] = true;
    return persistent_bool[O("bStartCircle")];
}

// ================================================================
// دوال تحميل وحفظ الإعدادات
// ================================================================
static void svConfig_Save() {
    std::string path = O("/data/user/0/") + PACKAGE_NAME + O("/files/svConfig.txt");
    FILE* f = fopen(path.c_str(), O("w"));
    if (!f) return;

    // ── إعدادات عامة (كانت موجودة مسبقًا) ──────────────────────────
    fprintf(f, O("iLineThickness=%d\n"),    persistent_int[O("iLineThickness")]);
    fprintf(f, O("iMenuSizeOffset=%d\n"),   persistent_int[O("iMenuSizeOffset")]);
    fprintf(f, O("iAutoQueue_Speed=%d\n"),  persistent_int["iAutoQueue_Speed"]);
    fprintf(f, O("iAutoPlay_Speed=%d\n"),   persistent_int["iAutoPlay_Speed"]);
    fprintf(f, O("iLineStyle=%d\n"),        persistent_int["iLineStyle"]);
    fprintf(f, O("iCueSkin=%d\n"),          persistent_int[O("iCueSkin")]);
    fprintf(f, O("iLang=%d\n"),             persistent_int["iLang"]);

    // ── أنماط اللعب التلقائي والمؤثرات ──────────────────────────────
    fprintf(f, O("iPlayStyle=%d\n"),        persistent_int[O("iPlayStyle")]);
    fprintf(f, O("iCushionStyle=%d\n"),     persistent_int[O("iCushionStyle")]);
    fprintf(f, O("iESP_BallSize=%d\n"),     persistent_int[O("iESP_BallSize")]);
    fprintf(f, O("iStartCircleSize=%d\n"),  persistent_int[O("iStartCircleSize")]);
    fprintf(f, O("iImpactStyle=%d\n"),      persistent_int[O("iImpactStyle")]);
    fprintf(f, O("iPocketStyle=%d\n"),      persistent_int[O("iPocketStyle")]);
    fprintf(f, O("iTrailStyle=%d\n"),       persistent_int[O("iTrailStyle")]);

    // ── إعدادات الطاولة والجيوب ──────────────────────────────────────
    fprintf(f, O("iTableWidth=%d\n"),       persistent_int[O("iTableWidth")]);
    fprintf(f, O("iTableLength=%d\n"),      persistent_int[O("iTableLength")]);
    fprintf(f, O("iTableSize=%d\n"),        persistent_int[O("iTableSize")]);
    fprintf(f, O("iCornerTL_X=%d\n"),      persistent_int[O("iCornerTL_X")]);
    fprintf(f, O("iCornerTL_Y=%d\n"),      persistent_int[O("iCornerTL_Y")]);
    fprintf(f, O("iCornerTR_X=%d\n"),      persistent_int[O("iCornerTR_X")]);
    fprintf(f, O("iCornerTR_Y=%d\n"),      persistent_int[O("iCornerTR_Y")]);
    fprintf(f, O("iCornerBL_X=%d\n"),      persistent_int[O("iCornerBL_X")]);
    fprintf(f, O("iCornerBL_Y=%d\n"),      persistent_int[O("iCornerBL_Y")]);
    fprintf(f, O("iCornerBR_X=%d\n"),      persistent_int[O("iCornerBR_X")]);
    fprintf(f, O("iCornerBR_Y=%d\n"),      persistent_int[O("iCornerBR_Y")]);

    // ── التفعيلات (Toggles) ─────────────────────────────────────────
    fprintf(f, O("bAutoPlay=%d\n"),                  persistent_bool[O("bAutoPlay")]                  ? 1 : 0);
    fprintf(f, O("bBankAllBalls=%d\n"),              persistent_bool[O("bBankAllBalls")]              ? 1 : 0);
    fprintf(f, O("bEightBallBank=%d\n"),             persistent_bool[O("bEightBallBank")]             ? 1 : 0);
    fprintf(f, O("bSuperBreak=%d\n"),                persistent_bool[O("bSuperBreak")]                ? 1 : 0);
    fprintf(f, O("bAutoQueue=%d\n"),                 persistent_bool[O("bAutoQueue")]                 ? 1 : 0);
    fprintf(f, O("bAutoAim=%d\n"),                   persistent_bool[O("bAutoAim")]                   ? 1 : 0);
    fprintf(f, O("bDrawOnOpponentTurn=%d\n"),        persistent_bool[O("bDrawOnOpponentTurn")]        ? 1 : 0);
    fprintf(f, O("bESP_DrawPocketsShotState=%d\n"),  persistent_bool[O("bESP_DrawPocketsShotState")]  ? 1 : 0);
    fprintf(f, O("bESP_DrawPredictionLine=%d\n"),    persistent_bool[O("bESP_DrawPredictionLine")]    ? 1 : 0);
    fprintf(f, O("bESP_ShowBallNumbers=%d\n"),       persistent_bool[O("bESP_ShowBallNumbers")]       ? 1 : 0);
    fprintf(f, O("bImguiAutoSave=%d\n"),             persistent_bool[O("bImguiAutoSave")]             ? 1 : 0);
    fprintf(f, O("bMoveOnlyWithTitleBar=%d\n"),      persistent_bool[O("bMoveOnlyWithTitleBar")]      ? 1 : 0);
    fprintf(f, O("bNeonTrails=%d\n"),                persistent_bool[O("bNeonTrails")]                ? 1 : 0);
    fprintf(f, O("bPocketPulse=%d\n"),               persistent_bool[O("bPocketPulse")]               ? 1 : 0);
    fprintf(f, O("bReboundBalance=%d\n"),            persistent_bool[O("bReboundBalance")]            ? 1 : 0);
    fprintf(f, O("bShow2Lines=%d\n"),                persistent_bool[O("bShow2Lines")]                ? 1 : 0);
    fprintf(f, O("bSingleLineOnly=%d\n"),            persistent_bool[O("bSingleLineOnly")]            ? 1 : 0);
    fprintf(f, O("bShowBreakPredictor=%d\n"),        persistent_bool[O("bShowBreakPredictor")]        ? 1 : 0);
    fprintf(f, O("bStartCircle=%d\n"),               IsStartCircleEnabled()                           ? 1 : 0);

    fclose(f);
}

static void svConfig_Load() {
    // اللغة الافتراضية عربية عند أول تشغيل (قبل قراءة أي ملف محفوظ).
    // إذا كان هناك ملف إعدادات محفوظ مسبقًا يحتوي على iLang، سيتم استبدال هذه القيمة بالقيمة المحفوظة بالأسفل.
    persistent_int[O("iLang")] = 1;

    std::string path = O("/data/user/0/") + PACKAGE_NAME + O("/files/svConfig.txt");
    FILE* f = fopen(path.c_str(), O("r"));
    if (!f) return;
    char line[64];
    while (fgets(line, sizeof(line), f)) {
        int v = 0;

        // ── إعدادات عامة ─────────────────────────────────────────────
        if (sscanf(line, O("iLineThickness=%d"),   &v) == 1) { persistent_int[O("iLineThickness")]  = v; continue; }
        if (sscanf(line, O("iMenuSizeOffset=%d"),  &v) == 1) { persistent_int[O("iMenuSizeOffset")] = v; continue; }
        if (sscanf(line, O("iAutoQueue_Speed=%d"), &v) == 1) { persistent_int["iAutoQueue_Speed"]   = v; continue; }
        if (sscanf(line, O("iAutoPlay_Speed=%d"),  &v) == 1) { persistent_int["iAutoPlay_Speed"]    = v; continue; }
        if (sscanf(line, O("iLineStyle=%d"),       &v) == 1) { persistent_int["iLineStyle"]         = v; continue; }
        if (sscanf(line, O("iCueSkin=%d"),         &v) == 1) { persistent_int[O("iCueSkin")]          = v; continue; }
        if (sscanf(line, O("iLang=%d"),            &v) == 1) { persistent_int["iLang"]              = v; continue; }

        // ── أنماط اللعب التلقائي والمؤثرات ──────────────────────────
        if (sscanf(line, O("iPlayStyle=%d"),       &v) == 1) { persistent_int[O("iPlayStyle")]       = v; continue; }
        if (sscanf(line, O("iCushionStyle=%d"),    &v) == 1) { persistent_int[O("iCushionStyle")]    = v; continue; }
        if (sscanf(line, O("iESP_BallSize=%d"),    &v) == 1) { persistent_int[O("iESP_BallSize")]    = v; continue; }
        if (sscanf(line, O("iStartCircleSize=%d"), &v) == 1) { persistent_int[O("iStartCircleSize")] = v; continue; }
        if (sscanf(line, O("iImpactStyle=%d"),     &v) == 1) { persistent_int[O("iImpactStyle")]     = v; continue; }
        if (sscanf(line, O("iPocketStyle=%d"),     &v) == 1) { persistent_int[O("iPocketStyle")]     = v; continue; }
        if (sscanf(line, O("iTrailStyle=%d"),      &v) == 1) { persistent_int[O("iTrailStyle")]      = v; continue; }

        // ── إعدادات الطاولة والجيوب ──────────────────────────────────
        if (sscanf(line, O("iTableWidth=%d"),      &v) == 1) { persistent_int[O("iTableWidth")]      = v; continue; }
        if (sscanf(line, O("iTableLength=%d"),     &v) == 1) { persistent_int[O("iTableLength")]     = v; continue; }
        if (sscanf(line, O("iTableSize=%d"),       &v) == 1) { persistent_int[O("iTableSize")]       = v; continue; }
        if (sscanf(line, O("iCornerTL_X=%d"),     &v) == 1) { persistent_int[O("iCornerTL_X")]     = v; continue; }
        if (sscanf(line, O("iCornerTL_Y=%d"),     &v) == 1) { persistent_int[O("iCornerTL_Y")]     = v; continue; }
        if (sscanf(line, O("iCornerTR_X=%d"),     &v) == 1) { persistent_int[O("iCornerTR_X")]     = v; continue; }
        if (sscanf(line, O("iCornerTR_Y=%d"),     &v) == 1) { persistent_int[O("iCornerTR_Y")]     = v; continue; }
        if (sscanf(line, O("iCornerBL_X=%d"),     &v) == 1) { persistent_int[O("iCornerBL_X")]     = v; continue; }
        if (sscanf(line, O("iCornerBL_Y=%d"),     &v) == 1) { persistent_int[O("iCornerBL_Y")]     = v; continue; }
        if (sscanf(line, O("iCornerBR_X=%d"),     &v) == 1) { persistent_int[O("iCornerBR_X")]     = v; continue; }
        if (sscanf(line, O("iCornerBR_Y=%d"),     &v) == 1) { persistent_int[O("iCornerBR_Y")]     = v; continue; }

        // ── التفعيلات (Toggles) ───────────────────────────────────────
        if (sscanf(line, O("bAutoPlay=%d"),                 &v) == 1) { persistent_bool[O("bAutoPlay")]                 = (v != 0); continue; }
        if (sscanf(line, O("bBankAllBalls=%d"),             &v) == 1) { persistent_bool[O("bBankAllBalls")]             = (v != 0); continue; }
        if (sscanf(line, O("bEightBallBank=%d"),            &v) == 1) { persistent_bool[O("bEightBallBank")]            = (v != 0); continue; }
        if (sscanf(line, O("bSuperBreak=%d"),               &v) == 1) { persistent_bool[O("bSuperBreak")]               = (v != 0); continue; }
        if (sscanf(line, O("bAutoQueue=%d"),                &v) == 1) { persistent_bool[O("bAutoQueue")]                = (v != 0); continue; }
        if (sscanf(line, O("bAutoAim=%d"),                  &v) == 1) { persistent_bool[O("bAutoAim")]                  = (v != 0); continue; }
        if (sscanf(line, O("bDrawOnOpponentTurn=%d"),       &v) == 1) { persistent_bool[O("bDrawOnOpponentTurn")]       = (v != 0); continue; }
        if (sscanf(line, O("bESP_DrawPocketsShotState=%d"), &v) == 1) { persistent_bool[O("bESP_DrawPocketsShotState")] = (v != 0); continue; }
        if (sscanf(line, O("bESP_DrawPredictionLine=%d"),   &v) == 1) { persistent_bool[O("bESP_DrawPredictionLine")]   = (v != 0); continue; }
        if (sscanf(line, O("bESP_ShowBallNumbers=%d"),      &v) == 1) { persistent_bool[O("bESP_ShowBallNumbers")]      = (v != 0); continue; }
        if (sscanf(line, O("bImguiAutoSave=%d"),            &v) == 1) { persistent_bool[O("bImguiAutoSave")]            = (v != 0); continue; }
        if (sscanf(line, O("bMoveOnlyWithTitleBar=%d"),     &v) == 1) { persistent_bool[O("bMoveOnlyWithTitleBar")]     = (v != 0); continue; }
        if (sscanf(line, O("bNeonTrails=%d"),               &v) == 1) { persistent_bool[O("bNeonTrails")]               = (v != 0); continue; }
        if (sscanf(line, O("bPocketPulse=%d"),              &v) == 1) { persistent_bool[O("bPocketPulse")]              = (v != 0); continue; }
        if (sscanf(line, O("bReboundBalance=%d"),           &v) == 1) { persistent_bool[O("bReboundBalance")]          = (v != 0); continue; }
        if (sscanf(line, O("bShow2Lines=%d"),               &v) == 1) { persistent_bool[O("bShow2Lines")]               = (v != 0); continue; }
        if (sscanf(line, O("bSingleLineOnly=%d"),           &v) == 1) { persistent_bool[O("bSingleLineOnly")]           = (v != 0); continue; }
        if (sscanf(line, O("bShowBreakPredictor=%d"),       &v) == 1) { persistent_bool[O("bShowBreakPredictor")]       = (v != 0); continue; }
        if (sscanf(line, O("bStartCircle=%d"),              &v) == 1) { persistent_bool[O("bStartCircle")]              = (v != 0); continue; }
    }
    fclose(f);

    // إعدادات محفوظة من إصدار أقدم: النمط غير الصالح يرجع للأول، وأرقام الكرات
    // لا تبقى مفعّلة إلا في النمط الأول.
    persistent_int["iLineStyle"] = SanitizeLineStyle(persistent_int["iLineStyle"]);
    if (persistent_int[O("iCueSkin")] < 0 || persistent_int[O("iCueSkin")] > 10) persistent_int[O("iCueSkin")] = 0;
    if (persistent_int["iLineStyle"] != 0) persistent_bool[O("bESP_ShowBallNumbers")] = false;
}

static void DrawCalculating() {
    SetNextWindowPos(ImVec2(Width * 0.5f, Height * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.02f, 0.02f, 0.03f, 0.97f));
    PushStyleColor(ImGuiCol_Border,   GOLD_VEC4);
    PushStyleVar(ImGuiStyleVar_WindowRounding,   18.0f);
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);

    if (Begin(O("##CalcOverlay"), nullptr,
              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
              ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs)) {

        SetMenuFontScale(1.4f);
        TextColored(GOLD_VEC4, O("CALCULATING..."));
        SetMenuFontScale(1.0f);
    }
    End();
    PopStyleVar(2);
    PopStyleColor(2);
}

// ================================================================
// نافذة تحذير قبل تفعيل التشغيل الفوري (اللعب التلقائي) أو التشغيل
// السريع (الدخول التلقائي). لا تُطبَّق أي قيمة إلا بعد ضغط "تفعيل"
// بعد انتهاء 3 ثوانٍ من الانتظار.
// ================================================================
static void DrawRiskWarningDialog() {
    if (!g_riskWarnOpen) return;

    auto now = std::chrono::steady_clock::now();
    long long elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - g_riskWarnStart).count();
    bool canConfirm = elapsedMs >= 3000;

    SetNextWindowPos(ImVec2(Width * 0.5f, Height * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    SetNextWindowSize(ImVec2(560.0f, 0.0f), ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.02f, 0.02f, 0.03f, 0.98f));
    PushStyleColor(ImGuiCol_Border,   IM_COL32(206, 210, 219, 255));
    PushStyleVar(ImGuiStyleVar_WindowRounding,   18.0f);
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
    PushStyleVar(ImGuiStyleVar_WindowPadding,    ImVec2(26, 22));

    if (Begin(O("##RiskWarnDialog"), nullptr,
              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
              ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {

        SetMenuFontScale(1.2f);
        TextColored(ImVec4(0.94f, 0.95f, 0.98f, 1.0f), L("Warning", "ﺮﻳﺬﺤﺗ"));
        SetMenuFontScale(1.0f);
        Dummy(ImVec2(0, 10));

        PushTextWrapPos(GetCursorPosX() + 500.0f);
        TextColored(ImVec4(0.85f, 0.85f, 0.9f, 1.0f),
            L("Enabling this option may expose your account to a ban risk.",
              "ﺮﻄﺨﻠﻟ ﺏﺎﺴﺤﻟﺍ ﺽﺮﻌﻳ ﺭﺎﻴﺨﻟﺍ ﻞﻴﻌﻔﺗ"));
        PopTextWrapPos();

        Dummy(ImVec2(0, 20));

        float availW = GetContentRegionAvail().x;
        float gap    = 12.0f;
        float bw     = (availW - gap) * 0.5f;
        float bh     = 52.0f;

        PushStyleColor(ImGuiCol_Button,        ImVec4(0.13f, 0.13f, 0.155f, 1.0f));
        PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.21f, 0.21f, 0.245f, 1.0f));
        PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.09f, 0.09f, 0.11f, 1.0f));
        if (Button(L("Cancel", "ﺀﺎﻐﻟﺍ"), ImVec2(bw, bh))) {
            g_riskWarnOpen = false;
        }
        PopStyleColor(3);

        SameLine(0, gap);

        char confirmLabel[48];
        if (canConfirm) {
            snprintf(confirmLabel, sizeof(confirmLabel), "%s", L("Enable", "ﻞﻴﻌﻔﺗ"));
        } else {
            int remain = 3 - (int)(elapsedMs / 1000);
            if (remain < 1) remain = 1;
            snprintf(confirmLabel, sizeof(confirmLabel), "%s (%d)", L("Enable", "ﻞﻴﻌﻔﺗ"), remain);
        }

        if (!canConfirm) PushStyleVar(ImGuiStyleVar_Alpha, GetStyle().Alpha * 0.45f);
        PushStyleColor(ImGuiCol_Button,        IM_COL32(64, 65, 74, 255));
        PushStyleColor(ImGuiCol_ButtonHovered,  IM_COL32(92, 94, 106, 255));
        PushStyleColor(ImGuiCol_ButtonActive,   IM_COL32(44, 45, 52, 255));
        bool confirmClicked = Button(confirmLabel, ImVec2(bw, bh));
        PopStyleColor(3);
        if (!canConfirm) PopStyleVar();

        if (confirmClicked && canConfirm) {
            if (g_riskWarnType == 0) {
                persistent_int[O("iPlayStyle")] = 1;
                AutoPlay::playStyle = AutoPlay::STYLE_WILD;
            } else if (g_riskWarnType == 1) {
                persistent_int[O("iAutoQueue_Speed")] = 0;
            }
            svConfig_Save();
            g_riskWarnOpen = false;
        }
    }
    End();
    PopStyleVar(3);
    PopStyleColor(2);
}

// ================================================================
// INLINE DrawAutoQueue
// ================================================================
INLINE void DrawAutoQueue() {
    if ((!g_Token.empty() && !g_Auth.empty() && g_Token == g_Auth) || DEBUG_BYPASS_LOGIN) {
        auto now = std::chrono::steady_clock::now();

        if (g_aqLockout) {
            auto lockElapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - g_aqLockoutStart).count();
            if (lockElapsed < 4000) return;
            g_aqLockout  = false;
            g_aqCounting = false;
        }

        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - g_aqLastCall).count() > 500)
            g_aqCounting = false;
        g_aqLastCall = now;

        if (!g_aqCounting) {
            g_aqCounting       = true;
            g_aqCountdownStart = now;
        }

        auto elapsed      = std::chrono::duration_cast<std::chrono::milliseconds>(now - g_aqCountdownStart).count();
        int  totalDelay   = GetAutoQueueDelay();
        int  remaining_ms = totalDelay - (int)elapsed;

        if (remaining_ms <= 0) {
            if (sharedMenuManager.getMenuStateId() == 13) PopMenuState(13);
            StartLastMatch();
            g_aqCounting    = false;
            g_aqLockout     = true;
            g_aqLockoutStart = now;
            return;
        }

        int displaySec = (remaining_ms / 1000) + 1;
        if (displaySec < 1) displaySec = 1;
        std::string count_str = std::to_string(displaySec);

        SetNextWindowPos(ImVec2(Width * 0.5f, Height * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        PushStyleColor(ImGuiCol_WindowBg,  ImVec4(0.02f, 0.02f, 0.03f, 0.97f));
        PushStyleColor(ImGuiCol_Border,    GOLD_VEC4);
        PushStyleVar(ImGuiStyleVar_WindowPadding,    ImVec2(40.0f, 24.0f));
        PushStyleVar(ImGuiStyleVar_WindowRounding,   28.0f);
        PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);

        if (Begin(O("##AutoQueueCD"), nullptr,
                  ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                  ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings |
                  ImGuiWindowFlags_AlwaysAutoResize)) {

            ImDrawList* dl  = GetWindowDrawList();
            ImVec2      wp  = GetWindowPos();
            ImVec2      ws  = GetWindowSize();

            dl->AddRectFilled(wp, ImVec2(wp.x + ws.x, wp.y + ws.y), BLACK_DEEP, 28.0f);
            dl->AddRect(wp, ImVec2(wp.x + ws.x, wp.y + ws.y), GOLD_MAIN, 28.0f, 0, 2.0f);

            SetMenuFontScale(4.0f);
            ImVec2 numSz = CalcTextSize(count_str.c_str());
            SetCursorPosX((ws.x - numSz.x) * 0.5f - 8.0f);
            TextColored(GOLD_VEC4, "%s", count_str.c_str());
            SetMenuFontScale(1.0f);

            float progress = 1.0f - (float)remaining_ms / (float)totalDelay;
            ImVec2 barP1 = ImVec2(wp.x + 14, wp.y + ws.y - 14);
            ImVec2 barP2 = ImVec2(wp.x + ws.x - 14, wp.y + ws.y - 8);
            dl->AddRectFilled(barP1, barP2, BLACK_ITEM, 4.0f);
            dl->AddRectFilled(barP1, ImVec2(barP1.x + (barP2.x - barP1.x) * progress, barP2.y), GOLD_MAIN, 4.0f);
        }
        End();
        PopStyleVar(3);
        PopStyleColor(2);
    }
}

#include "mod/ButtonClicker.h"

// ================================================================
// مزامنة حالة AutoPlay بين المنيو والزر العائم
// ================================================================
static void SetAutoPlayEnabled(bool enabled) {
    persistent_bool[O("bAutoPlay")] = enabled;
    AutoPlay::bAutoPlaying = enabled;

    if (enabled) {
        // Auto Play يعمل مباشرة وبلا تأخير.
        persistent_int[O("iAutoPlay_Speed")] = 0;
        AutoPlay::currentMode = AutoPlay::MODE_AUTO_PLAY;
        AutoPlay::playStyle = persistent_int[O("iPlayStyle")] == 2
            ? AutoPlay::STYLE_NINE_BALL
            : (persistent_int[O("iPlayStyle")] == 1
                ? AutoPlay::STYLE_WILD : AutoPlay::STYLE_HUMAN);
        AutoPlay::ClearState();
    } else {
        // إيقاف AutoPlay وAutoAim معاً حتى لا يعيد AutoAim تشغيل الزر تلقائياً.
        persistent_bool[O("bAutoAim")] = false;
        AutoPlay::currentMode = AutoPlay::MODE_OFF;
        AutoPlay::bAutoPlaying = false;
        AutoPlay::ClearState();
    }
}

static void DrawModeButton(const char* label, bool active, bool* pressed, float width = -1.0f) {
    const float buttonWidth = width > 0.0f ? width : GetContentRegionAvail().x;
    const float buttonHeight = ImMax(80.0f, GetFontSize() + 44.0f);
    const ImVec2 mn = GetCursorScreenPos();
    const ImVec2 mx(mn.x + buttonWidth, mn.y + buttonHeight);
    const ImGuiID id = GetCurrentWindow()->GetID(label);
    *pressed = InvisibleButton(label, ImVec2(buttonWidth, buttonHeight));
    const bool hovered = IsItemHovered();
    const bool held = IsItemActive();
    static std::map<ImGuiID, float> hoverState;
    static std::map<ImGuiID, float> pressState;
    float& hoverT = hoverState[id];
    float& pressT = pressState[id];
    hoverT += ((hovered ? 1.0f : 0.0f) - hoverT) * ImMin(1.0f, GetIO().DeltaTime * 12.0f);
    pressT += ((held ? 1.0f : 0.0f) - pressT) * ImMin(1.0f, GetIO().DeltaTime * 20.0f);
    ImDrawList* draw = GetWindowDrawList();
    const float alpha = GetStyle().Alpha;
    auto withAlpha = [&](ImU32 c) { return AlphaMul(c, alpha); };
    const float rounding = 19.0f;
    draw->AddRectFilled(ImVec2(mn.x, mn.y + 7.0f), ImVec2(mx.x, mx.y + 7.0f), withAlpha(IM_COL32(0, 0, 0, 145)), rounding);
    if (active) {
        draw->AddRectFilled(mn, mx, withAlpha(IM_COL32(233, 235, 240, 255)), rounding);
        draw->AddRectFilled(ImVec2(mn.x + rounding, mn.y + 1.0f), ImVec2(mx.x - rounding, mn.y + 4.0f), withAlpha(IM_COL32(255, 255, 255, 225)), 1.0f);
        draw->AddRectFilled(ImVec2(mn.x + rounding, mx.y - 4.0f), ImVec2(mx.x - rounding, mx.y - 2.0f), withAlpha(IM_COL32(101, 107, 119, 85)), 1.0f);
        draw->AddRect(ImVec2(mn.x + 1.0f, mn.y + 1.0f), ImVec2(mx.x - 1.0f, mx.y - 1.0f), withAlpha(IM_COL32(255, 255, 255, 255)), rounding, 0, 2.0f);
        draw->AddRect(ImVec2(mn.x + 4.0f, mn.y + 4.0f), ImVec2(mx.x - 4.0f, mx.y - 4.0f), withAlpha(IM_COL32(106, 112, 125, 145)), rounding - 3.0f, 0, 1.2f);
        const float markerW = ImMin(58.0f, buttonWidth * 0.30f);
        draw->AddRectFilled(ImVec2((mn.x + mx.x - markerW) * 0.5f, mx.y - 6.0f), ImVec2((mn.x + mx.x + markerW) * 0.5f, mx.y - 2.0f), withAlpha(IM_COL32(59, 68, 80, 235)), 2.0f);
    } else {
        const int lift = (int)(hoverT * 8.0f);
        draw->AddRectFilled(mn, mx, withAlpha(IM_COL32(18 + lift, 20 + lift, 25 + lift, 255)), rounding);
        draw->AddRectFilled(ImVec2(mn.x + rounding, mn.y + 1.0f), ImVec2(mx.x - rounding, mn.y + 3.0f), withAlpha(IM_COL32(255, 255, 255, (int)(24 + hoverT * 36))), 1.0f);
        draw->AddRect(mn, mx, withAlpha(IM_COL32(59 + (int)(hoverT * 48), 62 + (int)(hoverT * 49), 72 + (int)(hoverT * 52), 255)), rounding, 0, 1.4f + hoverT * 1.0f);
        if (hoverT > 0.02f) draw->AddRect(ImVec2(mn.x+2.0f,mn.y+2.0f),ImVec2(mx.x-2.0f,mx.y-2.0f),withAlpha(IM_COL32(197,207,218,(int)(hoverT*65))),rounding-2.0f,0,1.0f);
    }
    if (hovered) draw->AddRect(ImVec2(mn.x + 1.0f, mn.y + 1.0f), ImVec2(mx.x - 1.0f, mx.y - 1.0f), withAlpha(IM_COL32(214, 222, 231, (int)(45 + hoverT * 60))), rounding, 0, 1.5f);
    if (held) draw->AddRectFilled(mn, mx, withAlpha(IM_COL32(255, 255, 255, 12)), rounding);
    const ImVec2 labelSize = GetFont()->CalcTextSizeA(GetFontSize() * 1.06f, buttonWidth - 26.0f, buttonWidth - 26.0f, label);
    const ImVec2 textPos((mn.x + mx.x - labelSize.x) * 0.5f, (mn.y + mx.y - labelSize.y) * 0.5f - pressT);
    draw->AddText(GetFont(), GetFontSize() * 1.06f, textPos,
        withAlpha(active ? IM_COL32(19, 21, 25, 255) : IM_COL32(204 + (int)(hoverT * 19), 207 + (int)(hoverT * 18), 214 + (int)(hoverT * 16), 255)), label);
    if (active) {
        const auto langIt = persistent_int.find(O("iLang"));
        const bool rtl = langIt != persistent_int.end() && langIt->second == 1;
        const ImVec2 badge(rtl ? mn.x + 20.0f : mx.x - 20.0f, mn.y + buttonHeight * 0.5f);
        draw->AddCircleFilled(ImVec2(badge.x+1.0f,badge.y+1.5f),10.5f,withAlpha(IM_COL32(86,91,101,100)),24);
        draw->AddCircleFilled(badge, 9.0f, withAlpha(IM_COL32(37, 43, 51, 255)), 28);
        draw->AddCircle(badge,9.0f,withAlpha(IM_COL32(111,119,132,230)),28,1.1f);
        draw->AddLine(ImVec2(badge.x - 3.5f, badge.y), ImVec2(badge.x - 0.7f, badge.y + 2.8f), withAlpha(IM_COL32(250, 251, 253, 255)), 1.9f);
        draw->AddLine(ImVec2(badge.x - 0.7f, badge.y + 2.8f), ImVec2(badge.x + 4.4f, badge.y - 3.2f), withAlpha(IM_COL32(250, 251, 253, 255)), 1.9f);
    }
}

// ================================================================
// الزر العائم
// ================================================================
static void DrawToggleButton(bool cancelMode) {
    if (g_menu.isOpen) return;

    // الزر الخارجي الخاص بتشغيل/إيقاف اللعب التلقائي (play_on/play_off) مخفي بالكامل من الواجهة.
    // لا يتم حذف الوظيفة أو الصور، فقط إخفاء هذا الزر عن الظهور على الشاشة.
    // زر إلغاء الدخول التلقائي (cancelMode = true) يبقى يعمل بشكل طبيعي.
    if (!cancelMode) return;

    ImGuiIO& io = GetIO();
    static GLuint play_on_tex      = LoadTextureFromMemory(play_on_png,  play_on_png_len);
    static GLuint play_off_tex     = LoadTextureFromMemory(play_off_png, play_off_png_len);
    static GLuint queue_cancel_tex = LoadTextureFromMemory(play_on_png,  play_on_png_len);

    float button_size  = 130.f;
    float windowWidth  = button_size + GetStyle().WindowPadding.x * 2.0f;
    float windowHeight = button_size + GetStyle().WindowPadding.y * 2.0f;
    const float rightMargin = 20.0f;

    float fixedX = io.DisplaySize.x - rightMargin - windowWidth;

    SetNextWindowSize(ImVec2(windowWidth, windowHeight), ImGuiCond_Always);
    SetNextWindowPos(ImVec2(fixedX, g_sideBtnsY), ImGuiCond_Always);

    PushStyleColor(ImGuiCol_WindowBg, IM_COL32(0,0,0,0));
    PushStyleColor(ImGuiCol_Border,   IM_COL32(0,0,0,0));
    PushStyleVar(ImGuiStyleVar_WindowRounding, 99.0f);

    if (Begin(O("##ToggleBtn"), nullptr,
              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
              ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) {

        ImVec2 pos = GetCursorScreenPos();
        ImVec2 size(button_size, button_size);
        ImVec2 center(pos.x + size.x * 0.5f, pos.y + size.y * 0.5f);

        if (InvisibleButton(O("##TglBtnHit"), size)) {
            if (cancelMode) {
                persistent_bool[O("bAutoQueue")] = false;
                g_aqCounting = false;
            } else {
                SetAutoPlayEnabled(!persistent_bool[O("bAutoPlay")]);
            }
        }

        GLuint tex;
        if (cancelMode)                  tex = queue_cancel_tex;
        else if (AutoPlay::bAutoPlaying) tex = play_on_tex;
        else                             tex = play_off_tex;

        float r = size.x * 0.5f;
        ImDrawList* dl = GetWindowDrawList();
        (void)tex; (void)r; (void)dl;

        // إخفاء ظهور play_on_png على الشاشة بالكامل (بما فيها استخدامها هنا كـ queue_cancel_tex
        // عند تفعيل الدخول التلقائي). لا يتم حذف الصورة أو تحميلها أو وظيفة الإلغاء نفسها؛
        // فقط تم إيقاف رسمها على الشاشة. منطقة الضغط (InvisibleButton) أعلاه تبقى تعمل كما هي.
        // dl->AddImage((void*)(intptr_t)tex,
        //     ImVec2(center.x - r, center.y - r),
        //     ImVec2(center.x + r, center.y + r));
    }
    End();
    PopStyleVar();
    PopStyleColor(2);
}



static float g_floatingPillX  = -1.0f;  // إذا كانت قيمة سالبة تُحسب تلقائياً
static float g_floatingPillY  = 0.0f;   // يمكن تعديلها لتحريك الكبسولة لأعلى/أسفل

// ================================================================
// دالة رسم الكبسولة العائمة (Floating Pill) - محسّنة من menu2.h
// تتضمن: Toggle Switch + Play/Pause + Logo
// ================================================================
static void DrawFloatingButton(ImGuiIO& io) {
    // تصميم عمودي بسيط من زرين فقط؛ الحالات المرئية توافق مراجع (شفاف/يعمل/متوقف).
    static bool dragPending=false, dragged=false;
    static bool playStateInteracted=false;
    const float scale=ImClamp(io.DisplaySize.y/1080.0f,0.78f,1.12f);
    const float pillW=152.0f*scale, pillH=396.0f*scale;
    const float pad=17.0f*scale, slotW=pillW-pad*2.0f;
    const float slotH=112.0f*scale, slotGap=13.0f*scale;
    const float margin=14.0f*scale, hitPad=8.0f*scale;
    if(g_floatingPillX<0.0f) g_floatingPillX=io.DisplaySize.x-margin-pillW;
    if(g_floatingPillY==0.0f) g_floatingPillY=(io.DisplaySize.y-pillH)*0.5f;
    g_floatingPillX=ImClamp(g_floatingPillX,hitPad,ImMax(hitPad,io.DisplaySize.x-pillW-hitPad));
    g_floatingPillY=ImClamp(g_floatingPillY,hitPad,ImMax(hitPad,io.DisplaySize.y-pillH-hitPad));

    SetNextWindowPos(ImVec2(g_floatingPillX-hitPad,g_floatingPillY-hitPad),ImGuiCond_Always);
    SetNextWindowSize(ImVec2(pillW+hitPad*2.0f,pillH+hitPad*2.0f),ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg,ImVec4(0,0,0,0));
    PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(0,0));
    PushStyleVar(ImGuiStyleVar_WindowBorderSize,0.0f);
    if(Begin(O("##FloatPill"),nullptr,ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoBackground|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings)){
        ImDrawList* dl=GetWindowDrawList();
        const ImVec2 outerMin(g_floatingPillX,g_floatingPillY),outerMax(g_floatingPillX+pillW,g_floatingPillY+pillH);
        const ImVec2 switchMin(g_floatingPillX+pad,g_floatingPillY+pad);
        const ImVec2 switchMax(switchMin.x+slotW,switchMin.y+slotH);
        const ImVec2 playMin(switchMin.x,switchMax.y+slotGap);
        const ImVec2 playMax(playMin.x+slotW,playMin.y+slotH);
        const ImVec2 menuMin(playMin.x,playMax.y+slotGap);
        const ImVec2 menuMax(menuMin.x+slotW,menuMin.y+slotH);

        // صورة زر القائمة من icons/logo.h (تُحمّل مرة واحدة)
       static GLuint menuLogoTexture = LoadTextureFromMemory(logo_png, sizeof(logo_png));

        const ImVec2 pt=io.MousePos;
        const bool inOuter=(pt.x>=outerMin.x&&pt.x<=outerMax.x&&pt.y>=outerMin.y&&pt.y<=outerMax.y);
        const bool inSwitch=(pt.x>=switchMin.x&&pt.x<=switchMax.x&&pt.y>=switchMin.y&&pt.y<=switchMax.y);
        const bool inPlay=(pt.x>=playMin.x&&pt.x<=playMax.x&&pt.y>=playMin.y&&pt.y<=playMax.y);
        const bool inMenu=(pt.x>=menuMin.x&&pt.x<=menuMax.x&&pt.y>=menuMin.y&&pt.y<=menuMax.y);
        const bool swOn=persistent_bool[O("bAutoQueue")];
        const bool playing=AutoPlay::bAutoPlaying;
        const bool playConfigured=persistent_bool[O("bAutoPlay")];
        const bool emphasized=swOn||playConfigured||playStateInteracted;

        // السحب من حافة الإطار، والنقر على الحافة/الفاصل يفتح اللوحة كما كان يفعل زر الشعار.
        if(io.MouseClicked[0]&&inOuter&&!inSwitch&&!inPlay&&!inMenu){dragPending=true;dragged=false;}
        if(dragPending&&io.MouseDown[0]){
            if(fabsf(io.MouseDelta.x)+fabsf(io.MouseDelta.y)>0.5f) dragged=true;
            if(dragged){g_floatingPillX+=io.MouseDelta.x;g_floatingPillY+=io.MouseDelta.y;}
        }
        if(IsMouseReleased(ImGuiMouseButton_Left)){
            if(dragPending&&!dragged) g_menu.isOpen=!g_menu.isOpen;
            dragPending=false;dragged=false;
        }

        const ImU32 outerEdge=emphasized?IM_COL32(240,241,244,255):IM_COL32(34,34,37,255);
        dl->AddRectFilled(outerMin,outerMax,IM_COL32(5,5,6,248),60.0f*scale);
        dl->AddRect(outerMin,outerMax,outerEdge,60.0f*scale,0,(swOn?2.2f:1.3f)*scale);

        // ---------- زر التبديل ----------
        SetCursorScreenPos(switchMin);
        const bool swClicked=InvisibleButton(O("##PillSwitch"),ImVec2(slotW,slotH));
        const bool swHover=IsItemHovered();
        const int swFill=swOn?24:(swHover?31:20);
        dl->AddRectFilled(switchMin,switchMax,IM_COL32(swFill,swFill,swFill+3,255),32.0f*scale);
        dl->AddRect(switchMin,switchMax,swOn?IM_COL32(238,239,242,245):IM_COL32(48,48,52,255),32.0f*scale,0,swOn?1.6f*scale:1.0f*scale);
        const float trackW=72.0f*scale,trackH=43.0f*scale;
        const ImVec2 trackMin(switchMin.x+(slotW-trackW)*0.5f,switchMin.y+(slotH-trackH)*0.5f);
        const ImVec2 trackMax(trackMin.x+trackW,trackMin.y+trackH);
        dl->AddRectFilled(trackMin,trackMax,swOn?IM_COL32(247,247,249,255):IM_COL32(57,57,60,255),trackH*0.5f);
        const float knobX=swOn?trackMin.x+trackH*0.5f:trackMax.x-trackH*0.5f;
        dl->AddCircleFilled(ImVec2(knobX,(trackMin.y+trackMax.y)*0.5f),trackH*0.36f,swOn?IM_COL32(7,7,9,255):IM_COL32(150,150,154,255),28);

        // ---------- زر التشغيل/الإيقاف ----------
        SetCursorScreenPos(playMin);
        const bool playClicked=InvisibleButton(O("##PillPlay"),ImVec2(slotW,slotH));
        const bool playHover=IsItemHovered();
        const bool bright=!playing&&(playConfigured||playStateInteracted);
        const ImU32 playFill=bright?IM_COL32(246,247,249,255):IM_COL32(playHover?34:22,playHover?34:22,playHover?37:25,255);
        dl->AddRectFilled(playMin,playMax,playFill,32.0f*scale);
        dl->AddRect(playMin,playMax,bright?IM_COL32(246,247,249,255):IM_COL32(48,48,52,255),32.0f*scale,0,1.0f*scale);
        const ImVec2 cc((playMin.x+playMax.x)*0.5f,(playMin.y+playMax.y)*0.5f);
        const ImU32 sym=bright?IM_COL32(8,8,10,255):IM_COL32(242,243,246,255);
        if(playing){
            dl->AddRectFilled(ImVec2(cc.x-13.0f*scale,cc.y-22.0f*scale),ImVec2(cc.x-3.0f*scale,cc.y+22.0f*scale),sym,3.0f*scale);
            dl->AddRectFilled(ImVec2(cc.x+3.0f*scale,cc.y-22.0f*scale),ImVec2(cc.x+13.0f*scale,cc.y+22.0f*scale),sym,3.0f*scale);
        }else{
            const ImVec2 a(cc.x-14.0f*scale,cc.y-24.0f*scale),b(cc.x+22.0f*scale,cc.y),c(cc.x-14.0f*scale,cc.y+24.0f*scale);
            dl->AddLine(a,b,sym,4.0f*scale);dl->AddLine(b,c,sym,4.0f*scale);dl->AddLine(c,a,sym,4.0f*scale);
        }

        // ---------- زر القائمة (صورة من icons/logo.h) ----------
        SetCursorScreenPos(menuMin);
        const bool menuClicked=InvisibleButton(O("##PillMenu"),ImVec2(slotW,slotH));
        const bool menuHover=IsItemHovered();
        const bool menuActive=g_menu.isOpen;
        dl->AddRectFilled(menuMin,menuMax,menuActive?IM_COL32(246,247,249,255):IM_COL32(menuHover?34:22,menuHover?34:22,menuHover?37:25,255),32.0f*scale);
        dl->AddRect(menuMin,menuMax,menuActive?IM_COL32(246,247,249,255):IM_COL32(48,48,52,255),32.0f*scale,0,1.0f*scale);
        if(menuLogoTexture){
            const float logoSize=64.0f*scale;
            const ImVec2 logoMin((menuMin.x+menuMax.x-logoSize)*0.5f,(menuMin.y+menuMax.y-logoSize)*0.5f);
            const ImVec2 logoMax(logoMin.x+logoSize,logoMin.y+logoSize);
            dl->AddImageRounded((ImTextureID)(intptr_t)menuLogoTexture,logoMin,logoMax,ImVec2(0,0),ImVec2(1,1),IM_COL32_WHITE,16.0f*scale);
        } else {
            QpDrawUiIcon(dl,QP_UI_ICON_MENU_LIST,ImVec2((menuMin.x+menuMax.x)*0.5f,(menuMin.y+menuMax.y)*0.5f),38.0f*scale,menuActive?IM_COL32(8,8,10,255):IM_COL32(242,243,246,255));
        }

        // ---------- الأحداث ----------
        if(menuClicked) g_menu.isOpen=!g_menu.isOpen;
        if(swClicked){
            persistent_bool[O("bAutoQueue")]=!persistent_bool[O("bAutoQueue")];
            if(!persistent_bool[O("bAutoQueue")]) g_aqCounting=false;
        }
        if(playClicked){playStateInteracted=true;SetAutoPlayEnabled(!persistent_bool[O("bAutoPlay")]);}
    }
    End();
    PopStyleVar(2);
    PopStyleColor();
}

// ================================================================
// توقع الكسرة (Break Predictor) - منقول من jni1
// الأصل في jni1: menu.h -> UpdateAllTablesBreakProb() و DrawBreakPredictor()
// + TableManager.h (g_Tables) + مفتاح الإعداد bShowBreakPredictor.
// الكود أدناه هو نفس كود jni1 حرفياً، والفروق الوحيدة (مذكورة بالتعليقات):
//   - tr("...")  ->  L("...", "...")  لأن jni2 يستخدم نظام L للغتين
//   - اختيار الطاولة يتبع الدخول التلقائي الخاص بـ jni2 بدل تبويب jni1
// ================================================================
static void DrawHDText(ImDrawList* dl, ImVec2 pos, ImU32 col, const char* text, float size = 1.0f) {
    if (!text) return;
    dl->AddText(NULL, GetFontSize() * size, pos + ImVec2(1.0f, 1.0f), IM_COL32(0, 0, 0, 200), text);
    dl->AddText(NULL, GetFontSize() * size, pos, col, text);
}

// [jni2 adaptation] jni1 كان يقرأ g_SelectedMode/g_SelectedTableIdx من تبويب Auto Queue الخاص به.
// jni2 له دخول تلقائي مختلف (iAutoQueue_Mode / iAutoQueue_FixTable / iAutoQueue_BetPercent)،
// لذلك نحدد الطاولة التي سيدخلها فعلاً بنفس قواعد StartLastMatch() في game/inc/AutoQueue.h
// (نسخة قراءة فقط بدون بدء أي مباراة).
static int ResolveAutoQueueTableIdx() {
    auto IdxFromTier = [](const std::string& tier) -> int {
        for (int i = 0; i < (int)g_Tables.size(); i++)
            if (g_Tables[i].tier == tier) return i;
        return 0;
    };

    const int mode = persistent_int["iAutoQueue_Mode"];

    if (mode == 0) {                       // آخر طاولة
        if (lastMatchInfo.set) return IdxFromTier(lastMatchInfo.Tier);
        return 0;
    }

    auto coins = sharedUserInfo.coins();

    if (mode == 1) {                       // دخول ذكي حسب نسبة الرصيد
        auto maxBet = coins * persistent_int["iAutoQueue_BetPercent"] / 100;
        std::string selectedMode = "M1";
        for (const auto& [m, bet] : modeBets) {
            if (maxBet >= bet) selectedMode = m;
        }
        return IdxFromTier(selectedMode);
    }

    if (mode == 2) {                       // طاولة ثابتة
        int fixIdx = persistent_int["iAutoQueue_FixTable"];
        if (fixIdx < 0 || fixIdx > 16) fixIdx = 0;
        std::string desiredMode = "M" + std::to_string(fixIdx + 1);
        auto it = modeBets.find(desiredMode);
        int64_t desiredBet = (it != modeBets.end()) ? it->second : 0;
        if (coins < desiredBet) {
            std::string fallbackMode = "M1";
            int64_t fallbackBet = 50;
            for (const auto& [m, bet] : modeBets) {
                if (coins >= bet && bet >= fallbackBet) { fallbackMode = m; fallbackBet = bet; }
            }
            desiredMode = fallbackMode;
        }
        return IdxFromTier(desiredMode);
    }

    return 0;
}

static void UpdateAllTablesBreakProb() {
    if (g_menu.tableSessionSeed == 0) {
        srand((unsigned int)time(nullptr));
        g_menu.tableSessionSeed = (rand() % 100000) + 1234;
    }

    float dt = ImGui::GetIO().DeltaTime;

    for (int i = 0; i < (int)g_Tables.size(); i++) {
        auto& table = g_Tables[i];

        if (table.scanProgress < 1.0f) {
            table.scanProgress += dt * 0.8f;
            if (table.scanProgress >= 1.0f) {
                table.scanProgress = 1.0f;
                uint32_t hash = g_menu.tableSessionSeed + (i * 777);
                hash = ((hash >> 16) ^ hash) * 0x45d9f3b;
                hash = ((hash >> 16) ^ hash) * 0x45d9f3b;
                hash = (hash >> 16) ^ hash;
                float baseProb = (float)(hash % 60) + 35.0f;
                if (hash % 10 > 7) baseProb = 90.0f + (float)(hash % 9);
                table.breakProb = std::clamp(baseProb, 0.0f, 99.9f);
            }
        }
    }
}

static void DrawBreakPredictor(ImDrawList* _unused_dl) {
    if (sharedMainManager.instance == 0 || sharedMenuManager.instance == 0) return;

    int menuState = sharedMenuManager.getMenuStateId();
    bool isBrowsing1v1 = (menuState >= 5 && menuState <= 35);

    MainStateManager msm = sharedMainManager.mStateManager();
    if (msm.instance == 0 || msm.isInGame() || !isBrowsing1v1) return;

    UpdateAllTablesBreakProb();
    if (!persistent_bool[O("bShowBreakPredictor")]) return;

    // [jni2 adaptation] مزامنة اختيار الطاولة مع الدخول التلقائي في jni2
    if (sharedUserInfo.instance != 0) {
        g_SelectedMode = CUSTOM;
        g_SelectedTableIdx = ResolveAutoQueueTableIdx();
    }

    int currentIdx = 0;
    if (sharedUserInfo.instance != 0) {
        if (g_SelectedMode == SMART) currentIdx = GetSmartTableIdx(sharedUserInfo.coins());
        else currentIdx = g_SelectedTableIdx;
    }
    if (currentIdx < 0 || currentIdx >= (int)g_Tables.size()) currentIdx = 0;

    auto& table = g_Tables[currentIdx];
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    float winWidth = 380.0f;
    float winHeight = 95.0f;
    ImVec2 pos = ImVec2(Width * 0.5f - winWidth * 0.5f, Height - winHeight - 80.0f);

    // 🔥 Luxurious Sleek Dark Card Background matching Menu style (Logo-free)
    dl->AddRectFilled(pos, pos + ImVec2(winWidth, winHeight), IM_COL32(22, 22, 28, 240), 22.0f);
    dl->AddRect(pos, pos + ImVec2(winWidth, winHeight), IM_COL32(0, 255, 120, 150), 22.0f, 0, 1.5f);

    float displayVal = (table.scanProgress < 1.0f) ? table.scanProgress * 100.0f : table.breakProb;

    // Status Text (الكسر التالي معي / الكسر التالي للخصم)
    bool isMine = (displayVal >= 50.0f);
    const char* statusText = isMine ? L("Next break is mine", "ﻲﻌﻣ ﻲﻟﺎﺘﻟﺍ ﺮﺴﻜﻟﺍ") : L("Next break is opponent", "ﻢﺼﺨﻠﻟ ﻲﻟﺎﺘﻟﺍ ﺮﺴﻜﻟﺍ");
    ImU32 statusCol = isMine ? IM_COL32(0, 255, 120, 255) : IM_COL32(255, 60, 60, 255);

    DrawHDText(dl, pos + ImVec2(25, 18), statusCol, statusText, 1.2f);

    // Percentage text on the right
    char pct[32]; sprintf(pct, "%.1f%%", displayVal);
    ImVec2 pctSz = CalcTextSize(pct);
    DrawHDText(dl, pos + ImVec2(winWidth - pctSz.x - 25, 18), IM_COL32_WHITE, pct, 1.2f);

    // Progress Bar
    ImVec2 barStart = pos + ImVec2(25, 62);
    float fullBarW = winWidth - 50.0f;
    dl->AddRectFilled(barStart, barStart + ImVec2(fullBarW, 10), IM_COL32(35, 35, 45, 255), 6.0f);

    float pw = fullBarW * (displayVal / 100.0f);
    dl->AddRectFilled(barStart, barStart + ImVec2(pw, 10), statusCol, 6.0f);
}

// ================================================================
// ================================================================
// دالة DrawESP - الخطوط تبقى ظاهرة بعد التسديد
// ================================================================
INLINE void DrawESP(ImDrawList* draw) {
    if ((!g_Token.empty() && !g_Auth.empty() && g_Token == g_Auth) || DEBUG_BYPASS_LOGIN) {

        // ── Break Predictor ──────────────────────────────────────
        sharedUserInfo    = F(ptr, libmain + O(0x4e9feb8));
        sharedMainManager = F(ptr, libmain + O(0x4dde3e0));
        sharedMenuManager = F(ptr, libmain + O(0x4dfe838));
        if (sharedMainManager.instance && sharedMenuManager.instance) {
            UpdateAllTablesBreakProb();
            DrawBreakPredictor(draw);
        }

        if (!sharedGameManager) return;

        // إعدادات البنك من المنيو
        if (!persistent_bool.count(O("bEightBallBank")))
            persistent_bool[O("bEightBallBank")] = true;
        AutoPlay::bBankAllBalls  = persistent_bool[O("bBankAllBalls")];
        AutoPlay::bEightBallBank = persistent_bool[O("bEightBallBank")];

        AutoPlay::Update();

        UpdateScreenTable();

        sharedDirector = F(ptr, libmain + O(0x4f06288));
        if (!sharedDirector) return;

        sharedUserInfo = F(ptr, libmain + O(0x4e9feb8));
        if (!sharedUserInfo) return;

        F(bool, sharedUserInfo + 0x340) = true;

        sharedMainManager = F(ptr, libmain + O(0x4dde3e0));
        if (!sharedMainManager) return;

        sharedMenuManager = F(ptr, libmain + O(0x4dfe838));
        if (!sharedMenuManager) return;

        MainStateManager mainStateManager = sharedMainManager.mStateManager;
        if (!mainStateManager) return;

        if (!mainStateManager.isInGame()) {
            if (persistent_bool[O("bAutoQueue")]) {
                if (!sharedMenuManager.isInQueue()) DrawAutoQueue();
                DrawToggleButton(true);
            } else {
                DrawToggleButton(false);
            }
            return;
        }

        auto visualCue = sharedGameManager.mVisualCue();
        Ball::Classification myclass = sharedGameManager.getPlayerClassification();

        Table table = sharedGameManager.mTable;
        if (!table) return;

        auto tableProperties = table.mTableProperties();
        if (!tableProperties) return;

        auto& pockets = tableProperties.mPockets();
        UpdateTableCornerBox(pockets);
        DrawSelectedCueSkin(draw, table, visualCue);

        GameStateManager gameStateManager = sharedGameManager.mStateManager;
        if (!gameStateManager) return;

        auto stateId = gameStateManager.getCurrentStateId();

        // ── تأثيرات مستقلة (تعمل دائماً) ─────────────────────────
        if (persistent_bool[O("bPocketPulse")]) PocketEffect::Update(table, draw);
        else PocketEffect::Reset();
        ImpactEffect::Update(table, draw);

        if (stateId == 4) gPrediction->determineShotResult(false);
        if (stateId == 6 || stateId == 7 || stateId == 8) return;

        // ربط إعدادات AutoPlay
        if (persistent_bool[O("bAutoPlay")]) {
            AutoPlay::currentMode = AutoPlay::MODE_AUTO_PLAY;
            AutoPlay::playStyle = persistent_int[O("iPlayStyle")] == 2
                ? AutoPlay::STYLE_NINE_BALL
                : (persistent_int[O("iPlayStyle")] == 1
                    ? AutoPlay::STYLE_WILD : AutoPlay::STYLE_HUMAN);
            AutoPlay::bAutoPlaying = persistent_bool[O("bAutoPlay")];
        } else {
            AutoPlay::currentMode = AutoPlay::MODE_OFF;
            AutoPlay::bAutoPlaying = false;
        }

        DrawToggleButton(false);

        // جيوب حالة التسديد
        if (persistent_bool[O("bESP_DrawPocketsShotState")]) {
            float pocketRadius = 30.0f * GetTableScale();
            const bool stableHumanPlan = AutoPlay::playStyle == AutoPlay::STYLE_HUMAN &&
                                         AutoPlay::currentMode == AutoPlay::MODE_AUTO_PLAY;
            for (int i = 0; i < 6; i++) {
                const bool shouldGlow = stableHumanPlan
                    ? g_humanPlanPocketGlow[i]
                    : Prediction::pocketStatus[i];
                if (!shouldGlow) continue;
                auto screenPos = WorldToScreenAdj(pockets[i]);
                if (!std::isfinite(screenPos.x) || !std::isfinite(screenPos.y)) continue;
                const ImVec2 center(screenPos.x, screenPos.y);
                // A constant-width ring and faint fill: no pulse or frame-by-frame
                // dependence on the live prediction's transient pocketStatus.
                if (stableHumanPlan)
                    draw->AddCircleFilled(center, pocketRadius * 0.72f,
                                          IM_COL32(65, 235, 135, 36), 40);
                draw->AddCircle(center, pocketRadius,
                                stableHumanPlan ? IM_COL32(70, 255, 145, 245) : GREEN,
                                0, stableHumanPlan ? 4.0f : 5.0f);
            }
        }

        // ═══════════════════════════════════════════════════════════
        // ✅ الخطوط: تبقى ظاهرة دائماً طالما الفلاق مفعّل
        //    (لا إخفاء عند الضرب، لا تتبع لحركة الكرات)
        // ═══════════════════════════════════════════════════════════
        bool isOpponentTurn = !sharedGameManager.mStateManager().isPlayerTurn();
        bool showLines = persistent_bool[O("bESP_DrawPredictionLine")] ||
                         (persistent_bool[O("bDrawOnOpponentTurn")] && isOpponentTurn) ||
                         (g_humanPlanPreviewActive && AutoPlay::playStyle == AutoPlay::STYLE_HUMAN &&
                          AutoPlay::currentMode == AutoPlay::MODE_AUTO_PLAY);

        // ── مسارات الكرات (الدخان) - مستقلة عن الخطوط ─────────────
        const bool trailModeActive = persistent_bool[O("bNeonTrails")];
        auto& liveBalls = table.mBalls();
        const int liveCount = liveBalls ? ImMin((int)liveBalls.Count, 32) : 0;
        bool anyBallMoving = false;
        if (!trailModeActive) {
            ClearActualBallTrails();
            g_actualTrailShotActive = false;
            g_actualTrailFade = 0.0f;
            for (int i=0;i<32;++i) g_lastLiveBallPositionValid[i] = false;
        } else {
            for (int trailIndex = 0; trailIndex < liveCount; ++trailIndex) {
                Ball liveBall = liveBalls[trailIndex];
                if (!liveBall) {
                    g_actualBallTrails[trailIndex].clear();
                    g_lastLiveBallPositionValid[trailIndex] = false;
                    continue;
                }
                ImVec2 liveScreen = WorldToScreenAdj(liveBall.position());
                if (!std::isfinite(liveScreen.x) || !std::isfinite(liveScreen.y)) continue;
                if (g_lastLiveBallPositionValid[trailIndex]) {
                    const float dx = liveScreen.x - g_lastLiveBallPositions[trailIndex].x;
                    const float dy = liveScreen.y - g_lastLiveBallPositions[trailIndex].y;
                    if (dx * dx + dy * dy > 0.04f) anyBallMoving = true;
                }
                g_lastLiveBallPositions[trailIndex] = liveScreen;
                g_lastLiveBallPositionValid[trailIndex] = true;
                AppendActualBallTrail(trailIndex, liveScreen);
            }
            for (int trailIndex = liveCount; trailIndex < 32; ++trailIndex) {
                g_actualBallTrails[trailIndex].clear();
                g_lastLiveBallPositionValid[trailIndex] = false;
            }
            if (anyBallMoving && !g_actualTrailShotActive) {
                ClearActualBallTrails();
                g_actualTrailShotActive = true;
                g_actualTrailFade = 1.0f;
                for (int i=0;i<liveCount;++i) {
                    Ball b = liveBalls[i];
                    if (b) AppendActualBallTrail(i, WorldToScreenAdj(b.position()));
                }
            } else if (!anyBallMoving && g_actualTrailShotActive) {
                g_actualTrailShotActive = false;
                g_actualTrailFade = 1.0f;
            }
            if (!g_actualTrailShotActive && g_actualTrailFade > 0.0f)
                g_actualTrailFade = ImMax(0.0f, g_actualTrailFade - ImMax(ImGui::GetIO().DeltaTime, 0.001f) * 4.0f);
            if (g_actualTrailShotActive || g_actualTrailFade > 0.0f)
                DrawActualBallTrails(draw, colors, liveCount, g_actualTrailShotActive ? 1.0f : g_actualTrailFade);
        }
        g_actualTrailPreviousState = stateId;

        // تأثير الحواف
        if (persistent_bool[O("bReboundBalance")]) {
            const int impactBallCount = ImMin(gPrediction->guiData.ballsCount, 32);
            for (int impactIndex = 0; impactIndex < impactBallCount; ++impactIndex)
                DrawWallImpactSparks(draw, gPrediction->guiData.balls[impactIndex], colors[impactIndex]);
        }

        // ── رسم خطوط التنبؤ (تبقى ظاهرة دائماً) ───────────────────
        if (showLines) {
            const Prediction::SceneData& linePrediction =
                (g_humanPlanPreviewActive && AutoPlay::playStyle == AutoPlay::STYLE_HUMAN &&
                 AutoPlay::currentMode == AutoPlay::MODE_AUTO_PLAY)
                    ? g_humanPlanPreview : gPrediction->guiData;
            bool singleLine = persistent_bool[O("bSingleLineOnly")];
            bool show2Lines = persistent_bool[O("bShow2Lines")];
            int lineCount   = singleLine ? std::min(1, linePrediction.ballsCount)
                              : (show2Lines ? std::min(2, linePrediction.ballsCount)
                                            : linePrediction.ballsCount);

            // تمريرة 1: الخطوط
            for (int i = 0; i < lineCount; i++) {
                const auto& ball = linePrediction.balls[i];
                if (ball.initialPosition != ball.predictedPosition) {
                    float lineThick = (float)persistent_int[O("iLineThickness")];
                    if (lineThick < 1.f) lineThick = 1.f;
                    const int lineStyleP = SanitizeLineStyle(persistent_int["iLineStyle"]);
                    DrawPredictionLineStyle(draw, i, ball.positions, lineThick, lineStyleP);
                }
            }

            // تمريرة 2: دوائر النهاية + دائرة البداية الحمراء
            for (int i = 0; i < lineCount; i++) {
                const auto& ball = linePrediction.balls[i];
                if (ball.initialPosition != ball.predictedPosition) {

                    ImVec2 endPos = WorldToScreenAdj(ball.predictedPosition);
                    if (!std::isfinite(endPos.x) || !std::isfinite(endPos.y)) continue;

                    const float endScale = GetEndCircleScale();
                    const int   styleE   = SanitizeLineStyle(persistent_int["iLineStyle"]);

                    if (styleE != LINE_STYLE_1) persistent_bool[O("bESP_ShowBallNumbers")] = false;
                    const bool showNumbers = (styleE == LINE_STYLE_1) && persistent_bool[O("bESP_ShowBallNumbers")];

                    if (styleE == LINE_STYLE_5) {
                        // ضمن النمط 5
                    } else if (styleE == LINE_STYLE_2) {
                        Pattern2::DrawEnd(draw, endPos, i, endScale);
                    } else if (showNumbers) {
                        DrawEndBallJni1Style(draw, endPos, i, endScale);
                    } else {
                        const float circleSize = 28.8f * endScale;
                        if (!(i >= 9 && i <= 15)) {
                            draw->AddCircleFilled(endPos, circleSize, GetOriginalBallColor(i));
                        } else {
                            float thickness = 7.0f * endScale;
                            if (thickness > circleSize * 0.9f) thickness = circleSize * 0.9f;
                            const float radius = circleSize - thickness * 0.5f;
                            draw->AddCircle(endPos, radius, GetOriginalBallColor(i), 0, thickness);
                        }
                    }

                    // دائرة حمراء عند نقطة الإطلاق إذا الكرة داخلة الجيب
                    {
                        bool goingIntoPocket = false;
                        const float pocketRadiusScreen = 30.0f * GetTableScale();
                        if (std::isfinite(endPos.x) && std::isfinite(endPos.y)) {
                            for (int p = 0; p < 6; p++) {
                                ImVec2 pScreen = WorldToScreenAdj(pockets[p]);
                                if (!std::isfinite(pScreen.x) || !std::isfinite(pScreen.y)) continue;
                                float ddx = endPos.x - pScreen.x;
                                float ddy = endPos.y - pScreen.y;
                                if (ddx * ddx + ddy * ddy <= pocketRadiusScreen * pocketRadiusScreen) {
                                    goingIntoPocket = true;
                                    break;
                                }
                            }
                        }
                        const bool drawStartCircle = (styleE == LINE_STYLE_1) && IsStartCircleEnabled();
                        if (goingIntoPocket && drawStartCircle) {
                            ImVec2 startPos = WorldToScreenAdj(ball.initialPosition);
                            if (std::isfinite(startPos.x) && std::isfinite(startPos.y)) {
                                int& startSizeValue = persistent_int[O("iStartCircleSize")];
                                if (startSizeValue < 8 || startSizeValue > 40) startSizeValue = 16;
                                float redRadius = (float)startSizeValue * 1.6f;
                                float redThickness = 5.0f;
                                if (redThickness > redRadius * 0.9f) redThickness = redRadius * 0.9f;
                                if (redRadius > 0.5f && redThickness > 0.1f) {
                                    draw->AddCircle(startPos, redRadius, IM_COL32(255, 0, 0, 255), 0, redThickness);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
// أيقونات مرسومة بالكود (بدون صور) - تُستخدم في القائمة الأولى وتبويب التأثيرات
//   القائمة الأولى: 0 خطوط التنبؤ | 1 الجيوب | 2 زوايا الطاولة | 3 حجم الواجهة
//   التبويبات:      20 الرسم | 21 اللعب التلقائي | 22 الدخول التلقائي | 10 التأثيرات | 24 الحساب
// ================================================================
static void DrawUiIcon(ImDrawList* dl, int kind, ImVec2 c, float S, ImU32 col) {
    const float t = ImMax(1.6f, S * 0.075f);
    auto P = [&](float x, float y) { return ImVec2(c.x + x * S, c.y + y * S); };
    const ImU32 soft = (col & 0x00FFFFFFu) | ((((col >> 24) & 0xFFu) * 90u / 255u) << 24);

    switch (kind) {
        case 0: {   // خطوط التنبؤ: كرة + مسار يرتد من الحافة
            dl->AddLine(P(-0.42f, -0.36f), P(0.42f, -0.36f), col, t);
            dl->AddCircleFilled(P(-0.30f, 0.30f), S * 0.11f, col);
            dl->AddLine(P(-0.23f, 0.19f), P(0.04f, -0.32f), col, t);
            for (int i = 0; i < 4; ++i) {
                const float u = 0.30f + 0.30f * (float)i;
                dl->AddCircleFilled(P(0.04f + 0.26f * u, -0.34f + 0.53f * u), t * 0.62f, col);
            }
            break;
        }
        case 1: {   // الجيوب: فتحة جيب + كرة تقترب
            dl->AddCircle(P(0.06f, 0.06f), S * 0.36f, col, 0, t);
            dl->AddCircleFilled(P(0.06f, 0.06f), S * 0.19f, col);
            dl->AddCircle(P(-0.35f, -0.35f), S * 0.10f, col, 0, t);
            break;
        }
        case 2: {   // زوايا الطاولة: أقواس الزوايا الأربع
            const float a = 0.40f, l = 0.22f;
            dl->AddLine(P(-a, -a + l), P(-a, -a), col, t);  dl->AddLine(P(-a, -a), P(-a + l, -a), col, t);
            dl->AddLine(P(a - l, -a),  P(a, -a),  col, t);  dl->AddLine(P(a, -a),  P(a, -a + l),  col, t);
            dl->AddLine(P(-a, a - l),  P(-a, a),  col, t);  dl->AddLine(P(-a, a),  P(-a + l, a),  col, t);
            dl->AddLine(P(a - l, a),   P(a, a),   col, t);  dl->AddLine(P(a, a),   P(a, a - l),   col, t);
            dl->AddCircleFilled(P(0.0f, 0.0f), S * 0.06f, col);
            break;
        }
        case 3: {   // حجم الواجهة: سهم تكبير قطري داخل إطار
            dl->AddRect(P(-0.42f, -0.42f), P(0.42f, 0.42f), soft, S * 0.10f, 0, t * 0.7f);
            dl->AddLine(P(-0.28f, 0.28f), P(0.28f, -0.28f), col, t);
            dl->AddLine(P(0.28f, -0.28f), P(0.06f, -0.28f), col, t);
            dl->AddLine(P(0.28f, -0.28f), P(0.28f, -0.06f), col, t);
            dl->AddLine(P(-0.28f, 0.28f), P(-0.06f, 0.28f), col, t);
            dl->AddLine(P(-0.28f, 0.28f), P(-0.28f, 0.06f), col, t);
            break;
        }
        case 10: {  // تأثيرات: نجوم لامعة
            auto Star = [&](ImVec2 s, float R, float w) {
                ImVec2 v[4] = { ImVec2(s.x, s.y - R), ImVec2(s.x + w, s.y), ImVec2(s.x, s.y + R), ImVec2(s.x - w, s.y) };
                dl->AddConvexPolyFilled(v, 4, col);
                ImVec2 h[4] = { ImVec2(s.x - R, s.y), ImVec2(s.x, s.y - w), ImVec2(s.x + R, s.y), ImVec2(s.x, s.y + w) };
                dl->AddConvexPolyFilled(h, 4, col);
            };
            Star(P(-0.06f, 0.05f), S * 0.40f, S * 0.11f);
            Star(P(0.31f, -0.31f), S * 0.17f, S * 0.05f);
            Star(P(0.31f, 0.33f),  S * 0.12f, S * 0.04f);
            break;
        }
        case 20: {  // الرسم: هدف تصويب (حلقة + علامات + نقطة مركزية)
            dl->AddCircle(P(0.0f, 0.0f), S * 0.27f, col, 0, t);
            dl->AddCircleFilled(P(0.0f, 0.0f), S * 0.075f, col);
            dl->AddLine(P(0.0f, -0.47f), P(0.0f, -0.20f), col, t);
            dl->AddLine(P(0.0f,  0.20f), P(0.0f,  0.47f), col, t);
            dl->AddLine(P(-0.47f, 0.0f), P(-0.20f, 0.0f), col, t);
            dl->AddLine(P( 0.20f, 0.0f), P( 0.47f, 0.0f), col, t);
            break;
        }
        case 21: {  // اللعب التلقائي: زر تشغيل داخل حلقة مع قوس دوران
            dl->AddCircle(P(0.0f, 0.0f), S * 0.43f, soft, 0, t * 0.8f);
            const int   segs = 18;
            const float a0 = -1.05f, a1 = 2.05f;
            for (int i = 0; i <= segs; ++i) {
                const float a = a0 + (a1 - a0) * (float)i / (float)segs;
                dl->AddCircleFilled(P(cosf(a) * 0.43f, sinf(a) * 0.43f), t * 0.5f, col);
                if (i > 0) {
                    const float pa = a0 + (a1 - a0) * (float)(i - 1) / (float)segs;
                    dl->AddLine(P(cosf(pa) * 0.43f, sinf(pa) * 0.43f), P(cosf(a) * 0.43f, sinf(a) * 0.43f), col, t);
                }
            }
            ImVec2 tri[3] = { P(-0.11f, -0.20f), P(-0.11f, 0.20f), P(0.24f, 0.0f) };
            dl->AddConvexPolyFilled(tri, 3, col);
            break;
        }
        case 22: {  // الدخول التلقائي: قائمة انتظار (صفوف تتلاشى) + سهم تقدّم
            const float rowY[3]  = { -0.30f, 0.0f, 0.30f };
            const float rowX1[3] = { 0.20f, 0.20f, 0.20f };
            for (int i = 0; i < 3; ++i) {
                const ImU32 c = (i == 0) ? col : ((i == 1) ? ((col & 0x00FFFFFFu) | ((((col >> 24) & 0xFFu) * 190u / 255u) << 24)) : soft);
                dl->AddCircleFilled(P(-0.40f, rowY[i]), S * 0.058f, c);
                dl->AddLine(P(-0.26f, rowY[i]), P(rowX1[i] - 0.06f * (float)i, rowY[i]), c, t);
            }
            dl->AddLine(P(0.30f, -0.12f), P(0.42f, 0.0f), col, t);
            dl->AddLine(P(0.42f, 0.0f),  P(0.30f, 0.12f), col, t);
            break;
        }
        case 24: {  // الحساب: رأس + كتفان
            dl->AddCircle(P(0.0f, -0.17f), S * 0.17f, col, 0, t);
            const int   segs = 16;
            for (int i = 0; i <= segs; ++i) {
                const float a = PI + PI * (float)i / (float)segs;
                const ImVec2 q = P(cosf(a) * 0.38f, 0.44f + sinf(a) * 0.34f);
                dl->AddCircleFilled(q, t * 0.5f, col);
                if (i > 0) {
                    const float pa = PI + PI * (float)(i - 1) / (float)segs;
                    dl->AddLine(P(cosf(pa) * 0.38f, 0.44f + sinf(pa) * 0.34f), q, col, t);
                }
            }
            dl->AddLine(P(-0.38f, 0.44f), P(0.38f, 0.44f), col, t);
            break;
        }
        default: break;
    }
}

static inline int LerpI(int a, int b, float t) { return (int)((float)a + (float)(b - a) * t); }
static inline GLuint Qp8BallPoolIconTexture() {
    static GLuint texture = 0;
    if (!texture) texture = LoadTextureFromMemory(qp_8ball_pool_icon_jpg, qp_8ball_pool_icon_jpg_size);
    return texture;
}

// ================================================================
// رسم شريط التبويبات العلوي (أيقونات فقط - بدون أسماء)
// ================================================================
static void DrawMenuHeader(float winW, float winH, float railW) {
    if (g_menu.currentTab == 5) return;
    ImDrawList* dl=GetWindowDrawList();
    const ImVec2 wp=GetWindowPos();
    const float scale=winW/1460.0f;
    const float headerH=100.0f*scale;
    const float mainW=winW-railW-21.0f*scale;
    const ImU32 ink=AlphaMul(IM_COL32(239,240,243,255),g_menu.menuAlpha);
    const ImU32 muted=AlphaMul(IM_COL32(137,140,148,255),g_menu.menuAlpha);
    const ImU32 panel=AlphaMul(IM_COL32(20,21,25,255),g_menu.menuAlpha);
    const ImU32 edge=AlphaMul(IM_COL32(48,50,57,255),g_menu.menuAlpha);
    const ImU32 green=AlphaMul(IM_COL32(56,224,151,255),g_menu.menuAlpha);
    dl->AddRectFilled(wp,ImVec2(wp.x+mainW,wp.y+headerH),panel);
    dl->AddLine(ImVec2(wp.x+scale,wp.y+headerH),ImVec2(wp.x+mainW-scale,wp.y+headerH),edge,1.5f*scale);
    const float logoSize=54.0f*scale;
    const ImVec2 logoC(wp.x+43.0f*scale,wp.y+headerH*0.5f);
    ImFont* font=GetFont();
    const ImVec2 logoMin(logoC.x-logoSize*0.5f,logoC.y-logoSize*0.5f);
    const ImVec2 logoMax(logoC.x+logoSize*0.5f,logoC.y+logoSize*0.5f);
    static GLuint headerLogoTexture=0;
    if(!headerLogoTexture) headerLogoTexture=LoadTextureFromMemory(logo_png,sizeof(logo_png));
    if(headerLogoTexture) dl->AddImageRounded((ImTextureID)(intptr_t)headerLogoTexture,logoMin,logoMax,ImVec2(0,0),ImVec2(1,1),IM_COL32_WHITE,logoSize*0.5f);
    else dl->AddCircleFilled(logoC,logoSize*0.5f,IM_COL32(13,14,17,255),48);
    dl->AddCircle(logoC,logoSize*0.5f,IM_COL32(157,160,168,255),48,1.4f*scale);
    SetCursorScreenPos(logoMin);
    if(InvisibleButton("header_pool_info",ImVec2(logoSize,logoSize))) g_menu.currentTab=4;
    dl->AddText(font,26.0f*scale,ImVec2(wp.x+84.0f*scale,wp.y+15.0f*scale),ink,"VANTHOR");
    dl->AddText(font,10.0f*scale,ImVec2(wp.x+87.0f*scale,wp.y+52.0f*scale),muted,"E N G I N E");
    const ImVec2 badgeMin(wp.x+245.0f*scale,wp.y+32.0f*scale);
    const ImVec2 badgeMax(badgeMin.x+148.0f*scale,badgeMin.y+34.0f*scale);
    dl->AddRectFilled(badgeMin,badgeMax,IM_COL32(29,30,35,255),17.0f*scale);
    dl->AddRect(badgeMin,badgeMax,edge,17.0f*scale,0,1.2f*scale);
    const char* badge="PREMIUM v1.4";
    const float badgeFs=12.0f*scale;
    const ImVec2 badgeSz=font->CalcTextSizeA(badgeFs,138.0f*scale,138.0f*scale,badge);
    dl->AddText(font,badgeFs,ImVec2((badgeMin.x+badgeMax.x-badgeSz.x)*0.5f,(badgeMin.y+badgeMax.y-badgeSz.y)*0.5f),ink,badge);
    const long long expiry=g_ExpiryTime.load();
    long long remaining=expiry>0?expiry-(long long)time(nullptr):0;
    if(remaining<0)remaining=0;
    char values[4][16];
    if(expiry>0){
        snprintf(values[0],sizeof(values[0]),"%02lld",remaining/86400);
        snprintf(values[1],sizeof(values[1]),"%02lld",(remaining%86400)/3600);
        snprintf(values[2],sizeof(values[2]),"%02lld",(remaining%3600)/60);
        snprintf(values[3],sizeof(values[3]),"%02lld",remaining%60);
    }else for(int i=0;i<4;++i)snprintf(values[i],sizeof(values[i]),"--");
    const float boxW=56.0f*scale,boxH=54.0f*scale,colonW=18.0f*scale;
    const float timerW=boxW*4.0f+colonW*3.0f;
    const float timerX=mainW-timerW-28.0f*scale;
    const float timerY=wp.y+(headerH-boxH)*0.5f;
    for(int i=0;i<4;++i){
        const float x=timerX+i*(boxW+colonW);
        dl->AddRectFilled(ImVec2(wp.x+x,timerY),ImVec2(wp.x+x+boxW,timerY+boxH),IM_COL32(29,30,35,255),9.0f*scale);
        dl->AddRect(ImVec2(wp.x+x,timerY),ImVec2(wp.x+x+boxW,timerY+boxH),edge,9.0f*scale,0,1.4f*scale);
        const float fs=22.0f*scale;
        const ImVec2 ts=font->CalcTextSizeA(fs,boxW,boxW,values[i]);
        dl->AddText(font,fs,ImVec2(wp.x+x+(boxW-ts.x)*0.5f,timerY+(boxH-ts.y)*0.5f-scale),green,values[i]);
        if(i<3){
            const float cx=x+boxW+colonW*0.5f;
            dl->AddText(font,23.0f*scale,ImVec2(wp.x+cx-4.0f*scale,timerY+12.0f*scale),muted,":");
        }
    }
    (void)winH;
}

static void DrawPremiumNavGlyph(ImDrawList* dl, int page, ImVec2 c, float size, ImU32 color) {
    if (page == 4) {
        QpDrawUiIcon(dl, QP_UI_ICON_SETTINGS_GEAR, c, size * 0.68f, color);
        return;
    }
    if (page == 3) {
        const float w = size * 0.58f, h = size * 0.40f;
        dl->AddRect(ImVec2(c.x - w*0.5f, c.y - h*0.45f), ImVec2(c.x + w*0.5f, c.y + h*0.30f), color, 3.0f, 0, 2.0f);
        dl->AddLine(ImVec2(c.x, c.y + h*0.30f), ImVec2(c.x, c.y + h*0.48f), color, 2.0f);
        dl->AddLine(ImVec2(c.x - w*0.22f, c.y + h*0.49f), ImVec2(c.x + w*0.22f, c.y + h*0.49f), color, 2.0f);
        return;
    }
    if (page == 2) {
        const float r = size * 0.30f;
        dl->AddCircle(c, r, color, 32, 2.0f);
        dl->AddLine(c, ImVec2(c.x, c.y - r*0.58f), color, 2.0f);
        dl->AddLine(c, ImVec2(c.x + r*0.48f, c.y + r*0.22f), color, 2.0f);
        dl->AddCircleFilled(ImVec2(c.x, c.y-r*1.16f), size*0.045f, color, 12);
        return;
    }
    if (page == 1) {
        const float s = size * 0.28f;
        dl->AddLine(ImVec2(c.x-s, c.y-s*0.85f), ImVec2(c.x-s*0.62f, c.y+s*0.10f), color, 2.0f);
        dl->AddLine(ImVec2(c.x+s, c.y-s*0.85f), ImVec2(c.x+s*0.62f, c.y+s*0.10f), color, 2.0f);
        dl->AddLine(ImVec2(c.x-s, c.y-s*0.85f), ImVec2(c.x+s, c.y-s*0.85f), color, 2.0f);
        dl->AddLine(ImVec2(c.x-s*0.62f, c.y+s*0.10f), ImVec2(c.x+s*0.62f, c.y+s*0.10f), color, 2.0f);
        dl->AddLine(ImVec2(c.x-s*0.25f, c.y+s*0.10f), ImVec2(c.x-s*0.25f, c.y+s*0.48f), color, 2.0f);
        dl->AddLine(ImVec2(c.x+s*0.25f, c.y+s*0.10f), ImVec2(c.x+s*0.25f, c.y+s*0.48f), color, 2.0f);
        dl->AddLine(ImVec2(c.x-s*0.42f, c.y+s*0.48f), ImVec2(c.x+s*0.42f, c.y+s*0.48f), color, 2.0f);
        return;
    }
    if (page == 6) {
        const ImVec2 butt(c.x-size*0.25f, c.y+size*0.24f);
        const ImVec2 tip(c.x+size*0.25f, c.y-size*0.24f);
        const float dx=tip.x-butt.x, dy=tip.y-butt.y, len=sqrtf(dx*dx+dy*dy);
        const ImVec2 n(-dy/len,dx/len);
        dl->AddLine(butt, tip, color, size*0.12f);
        dl->AddLine(butt-n*size*0.07f, tip-n*size*0.07f, color, size*0.035f);
        dl->AddLine(tip-n*size*0.08f, tip+n*size*0.08f, color, size*0.045f);
        return;
    }
    if (page == 0) {
        for (int i=0;i<3;++i) {
            const float y=c.y+(i-1)*size*0.20f;
            dl->AddLine(ImVec2(c.x-size*0.30f,y), ImVec2(c.x+size*0.30f,y), color, 2.0f);
            const float knobX=c.x + (i==1 ? size*0.12f : -size*0.11f);
            dl->AddCircleFilled(ImVec2(knobX,y), size*0.07f, color, 12);
        }
    }
}

static void DrawTopTabs(float winW, float winH) {
    if (g_menu.currentTab == 5) return;
    ImDrawList* dl=GetWindowDrawList();
    const ImVec2 wp=GetWindowPos();
    const float scale=winW/1460.0f;
    const float railW=160.0f*scale;
    const float railX=winW-railW;
    const float inset=9.0f*scale;
    const ImU32 ink=AlphaMul(IM_COL32(239,240,243,255),g_menu.menuAlpha);
    const ImU32 edge=AlphaMul(IM_COL32(53,55,62,255),g_menu.menuAlpha);
    const ImU32 railFill=AlphaMul(IM_COL32(15,16,20,255),g_menu.menuAlpha);
    const ImU32 buttonFill=AlphaMul(IM_COL32(27,28,33,255),g_menu.menuAlpha);
    const ImVec2 railMin(wp.x+railX+inset,wp.y);
    const ImVec2 railMax(wp.x+winW-inset,wp.y+winH);
    dl->AddRectFilled(ImVec2(railMin.x+3.0f*scale,railMin.y+4.0f*scale),ImVec2(railMax.x+3.0f*scale,railMax.y+4.0f*scale),AlphaMul(IM_COL32(0,0,0,110),g_menu.menuAlpha),22.0f*scale);
    dl->AddRectFilled(railMin,railMax,railFill,22.0f*scale);
    dl->AddRect(railMin,railMax,edge,22.0f*scale,0,1.8f*scale);
    dl->AddRect(ImVec2(railMin.x+3.0f*scale,railMin.y+3.0f*scale),ImVec2(railMax.x-3.0f*scale,railMax.y-3.0f*scale),AlphaMul(IM_COL32(110,113,122,60),g_menu.menuAlpha),19.0f*scale,0,0.9f*scale);
    const float buttonSize=76.0f*scale;
    const float buttonX=railX+(railW-buttonSize)*0.5f;
    const ImVec2 brandMin(wp.x+buttonX,wp.y+27.0f*scale);
    const ImVec2 brandMax(brandMin.x+buttonSize,brandMin.y+buttonSize);
    const bool brandHot=IsMouseHoveringRect(brandMin,brandMax);
    dl->AddRectFilled(brandMin,brandMax,brandHot?IM_COL32(37,38,44,255):buttonFill,15.0f*scale);
    dl->AddRect(brandMin,brandMax,edge,15.0f*scale,0,1.5f*scale);
    const float iconInset=4.0f*scale;
    const GLuint poolIcon=Qp8BallPoolIconTexture();
    const ImVec2 poolIconMin=brandMin+ImVec2(iconInset,iconInset);
    const ImVec2 poolIconMax=brandMax-ImVec2(iconInset,iconInset);
    if(poolIcon) dl->AddImageRounded((ImTextureID)(intptr_t)poolIcon,poolIconMin,poolIconMax,ImVec2(0,0),ImVec2(1,1),IM_COL32_WHITE,12.0f*scale);
    SetCursorScreenPos(brandMin);
    if(InvisibleButton("right_rail_pool_info",ImVec2(buttonSize,buttonSize)))g_menu.currentTab=4;
    const int pages[6]={4,1,2,3,6,0};
    const char* ids[6]={"rail_settings","rail_autoplay","rail_queue","rail_effects","rail_cueskins","rail_draw"};
    const float navY=146.0f*scale;
    const float closeY=winH-22.0f*scale-buttonSize;
    const float navGap=ImMin(16.0f*scale,ImMax(3.0f*scale,(closeY-12.0f*scale-navY-6.0f*buttonSize)/5.0f));
    for(int i=0;i<6;++i){
        const int page=pages[i];
        const float y=navY+i*(buttonSize+navGap);
        const ImVec2 mn(wp.x+buttonX,wp.y+y),mx(mn.x+buttonSize,mn.y+buttonSize);
        const bool selected=g_menu.currentTab==page;
        const bool hovered=IsMouseHoveringRect(mn,mx);
        const ImU32 fill=selected?IM_COL32(246,247,250,255):(hovered?IM_COL32(39,40,46,255):buttonFill);
        const ImU32 glyph=selected?IM_COL32(18,19,22,255):ink;
        dl->AddRectFilled(ImVec2(mn.x,mn.y+4.0f*scale),ImVec2(mx.x,mx.y+4.0f*scale),AlphaMul(IM_COL32(0,0,0,selected?145:105),g_menu.menuAlpha),16.0f*scale);
        dl->AddRectFilled(mn,mx,AlphaMul(fill,g_menu.menuAlpha),15.0f*scale);
        dl->AddRect(mn,mx,AlphaMul(selected?IM_COL32(255,255,255,255):edge,g_menu.menuAlpha),15.0f*scale,0,selected?2.0f*scale:1.3f*scale);
        if(selected) dl->AddRect(ImVec2(mn.x+3.0f*scale,mn.y+3.0f*scale),ImVec2(mx.x-3.0f*scale,mx.y-3.0f*scale),AlphaMul(IM_COL32(113,119,131,165),g_menu.menuAlpha),12.0f*scale,0,1.0f*scale);
        else if(hovered) dl->AddRect(ImVec2(mn.x+2.0f*scale,mn.y+2.0f*scale),ImVec2(mx.x-2.0f*scale,mx.y-2.0f*scale),AlphaMul(IM_COL32(164,169,179,100),g_menu.menuAlpha),13.0f*scale,0,1.0f*scale);
        DrawPremiumNavGlyph(dl,page,ImVec2((mn.x+mx.x)*0.5f,(mn.y+mx.y)*0.5f),buttonSize*0.84f,AlphaMul(glyph,g_menu.menuAlpha));
        SetCursorScreenPos(mn);
        if(InvisibleButton(ids[i],ImVec2(buttonSize,buttonSize)))g_menu.currentTab=page;
    }
    const ImVec2 closeMin(wp.x+buttonX,wp.y+closeY),closeMax(closeMin.x+buttonSize,closeMin.y+buttonSize);
    const bool closeHot=IsMouseHoveringRect(closeMin,closeMax);
    dl->AddRectFilled(closeMin,closeMax,closeHot?IM_COL32(38,39,45,255):buttonFill,15.0f*scale);
    dl->AddRect(closeMin,closeMax,edge,15.0f*scale,0,1.5f*scale);
    const float cr=buttonSize*0.20f;
    const ImVec2 cc((closeMin.x+closeMax.x)*0.5f,(closeMin.y+closeMax.y)*0.5f);
    dl->AddLine(ImVec2(cc.x-cr,cc.y-cr),ImVec2(cc.x+cr,cc.y+cr),ink,2.6f*scale);
    dl->AddLine(ImVec2(cc.x+cr,cc.y-cr),ImVec2(cc.x-cr,cc.y+cr),ink,2.6f*scale);
    SetCursorScreenPos(closeMin);
    if(InvisibleButton("right_rail_close",ImVec2(buttonSize,buttonSize)))g_menu.isOpen=false;
    (void)winH;
}

// ================================================================
// مساحة التذييل: لا تحتوي على عناصر تحكم بعد نقل اللغة وحذف الخروج.
// ================================================================
static void DrawMenuFooter(float winW, float winH) {
    (void)winW;
    (void)winH;
}

static void DrawLuxurySectionTitle(const char* title) {
    Dummy(ImVec2(0, 12.0f));
    const ImVec2 p = GetCursorScreenPos();
    const float w = GetContentRegionAvail().x;
    const float h = ImMax(49.0f, GetFontSize() + 25.0f);
    const ImVec2 q(p.x + w, p.y + h);
    const float alpha = GetStyle().Alpha;
    ImDrawList* draw = GetWindowDrawList();
    draw->AddRectFilled(ImVec2(p.x, p.y + 5.0f), ImVec2(q.x, q.y + 5.0f), AlphaMul(IM_COL32(0, 0, 0, 112), alpha), 16.0f);
    draw->AddRectFilled(p, q, AlphaMul(IM_COL32(21, 22, 27, 255), alpha), 16.0f);
    draw->AddRectFilled(ImVec2(p.x+2.0f,p.y+2.0f),ImVec2(q.x-2.0f,p.y+5.0f),AlphaMul(IM_COL32(255,255,255,15),alpha),13.0f);
    draw->AddRect(p, q, AlphaMul(IM_COL32(72, 75, 84, 255), alpha), 16.0f, 0, 1.5f);
    draw->AddRect(ImVec2(p.x+3.0f,p.y+3.0f),ImVec2(q.x-3.0f,q.y-3.0f),AlphaMul(IM_COL32(124,128,139,70),alpha),13.0f,0,0.8f);
    const auto langIt = persistent_int.find(O("iLang"));
    const bool rtl = langIt != persistent_int.end() && langIt->second == 1;
    const float iconX = rtl ? q.x - 35.0f : p.x + 35.0f;
    const ImVec2 iconCenter(iconX, p.y + h * 0.5f);
    draw->AddCircleFilled(ImVec2(iconCenter.x+1.0f,iconCenter.y+2.0f),22.0f,AlphaMul(IM_COL32(0,0,0,110),alpha),36);
    draw->AddCircleFilled(iconCenter, 21.0f, AlphaMul(IM_COL32(35, 38, 45, 255), alpha), 36);
    draw->AddCircle(iconCenter, 21.0f, AlphaMul(IM_COL32(113, 117, 128, 235), alpha), 36, 1.4f);
    draw->AddCircle(ImVec2(iconCenter.x-1.0f,iconCenter.y-1.0f),17.5f,AlphaMul(IM_COL32(255,255,255,25),alpha),32,0.8f);
    unsigned hash = 2166136261u;
    for (const unsigned char* c = (const unsigned char*)title; *c; ++c) { hash ^= *c; hash *= 16777619u; }
    DrawPremiumUiIcon(draw, (int)(hash % 20u), iconCenter, 31.0f, alpha * 0.92f);
    const float titleFs=GetFontSize()*1.10f;
    const ImVec2 textSize=GetFont()->CalcTextSizeA(titleFs,w*0.8f,w*0.8f,title);
    const float textX = rtl ? q.x - 67.0f - textSize.x : p.x + 67.0f;
    draw->AddText(GetFont(), titleFs, ImVec2(textX, p.y + (h - textSize.y) * 0.5f), AlphaMul(IM_COL32(240, 241, 245, 255), alpha), title);
    Dummy(ImVec2(w, h + 8.0f));
}

static void DrawPremiumHintCard(const char* title, const char* detail, int iconIndex) {
    const ImVec2 p=GetCursorScreenPos();
    const float w=GetContentRegionAvail().x;
    const float h=86.0f;
    const ImVec2 q(p.x+w,p.y+h);
    const float a=GetStyle().Alpha;
    ImDrawList* draw=GetWindowDrawList();
    draw->AddRectFilled(ImVec2(p.x,p.y+6.0f),ImVec2(q.x,q.y+6.0f),AlphaMul(IM_COL32(0,0,0,125),a),17.0f);
    draw->AddRectFilled(p,q,AlphaMul(IM_COL32(22,23,28,255),a),17.0f);
    draw->AddRectFilled(ImVec2(p.x+3.0f,p.y+2.0f),ImVec2(q.x-3.0f,p.y+5.0f),AlphaMul(IM_COL32(255,255,255,20),a),13.0f);
    draw->AddRect(p,q,AlphaMul(IM_COL32(77,81,91,255),a),17.0f,0,1.5f);
    draw->AddRect(ImVec2(p.x+3.0f,p.y+3.0f),ImVec2(q.x-3.0f,q.y-3.0f),AlphaMul(IM_COL32(134,138,148,75),a),14.0f,0,0.8f);
    const auto langIt=persistent_int.find(O("iLang"));
    const bool rtl=langIt!=persistent_int.end()&&langIt->second==1;
    const float cx=rtl?q.x-37.0f:p.x+37.0f;
    const ImVec2 iconCenter(cx,p.y+h*0.5f);
    draw->AddCircleFilled(ImVec2(iconCenter.x+1.0f,iconCenter.y+2.0f),25.0f,AlphaMul(IM_COL32(0,0,0,115),a),36);
    draw->AddCircleFilled(iconCenter,24.0f,AlphaMul(IM_COL32(39,42,50,255),a),36);
    draw->AddCircle(iconCenter,24.0f,AlphaMul(IM_COL32(121,125,136,235),a),36,1.4f);
    draw->AddCircle(ImVec2(iconCenter.x-1.0f,iconCenter.y-1.0f),20.0f,AlphaMul(IM_COL32(255,255,255,28),a),32,0.8f);
    DrawPremiumUiIcon(draw,iconIndex,iconCenter,37.0f,a);
    const float titleFs=GetFontSize()*1.00f;
    const float detailFs=GetFontSize()*0.82f;
    const ImVec2 titleSize=CalcTextSize(title);
    const float tx=rtl?q.x-78.0f-titleSize.x:p.x+78.0f;
    draw->AddText(GetFont(),titleFs,ImVec2(tx,p.y+12.0f),AlphaMul(IM_COL32(231,233,238,255),a),title);
    const float detailX=rtl?p.x+16.0f:p.x+78.0f;
    const float detailW=w-98.0f;
    draw->AddText(GetFont(),detailFs,ImVec2(detailX,p.y+46.0f),AlphaMul(IM_COL32(168,171,180,255),a),detail,nullptr,detailW);
    Dummy(ImVec2(w,h+10.0f));
}

static ImU32 EffectCardColor(int kind, int mode) {
    static const ImU32 trails[14] = {
        IM_COL32(80,80,90,190), IM_COL32(170,170,185,210), IM_COL32(255,210,60,230),
        IM_COL32(255,120,45,230), IM_COL32(255,35,75,235), IM_COL32(255,40,180,235),
        IM_COL32(70,170,255,235), IM_COL32(170,70,255,235), IM_COL32(255,225,70,235),
        IM_COL32(255,80,25,235), IM_COL32(150,235,255,235), IM_COL32(235,245,255,235),
        IM_COL32(45,120,255,235), IM_COL32(125,65,255,235)
    };
    static const ImU32 impacts[8] = {
        IM_COL32(75,75,90,190), IM_COL32(255,205,60,235), IM_COL32(60,210,255,235),
        IM_COL32(255,245,150,235), IM_COL32(80,255,170,235), IM_COL32(185,240,255,235),
        IM_COL32(255,55,225,235), IM_COL32(80,145,255,235)
    };
    static const ImU32 cushions[8] = {
        IM_COL32(75,75,90,190), IM_COL32(255,195,55,235), IM_COL32(70,215,255,235),
        IM_COL32(255,80,180,235), IM_COL32(255,240,135,235), IM_COL32(175,240,255,235),
        IM_COL32(255,60,225,235), IM_COL32(90,140,255,235)
    };
    static const ImU32 pockets[6] = {
        IM_COL32(75,75,90,190), IM_COL32(150,70,255,235), IM_COL32(255,215,70,235),
        IM_COL32(50,190,255,235), IM_COL32(255,155,35,235), IM_COL32(105,45,190,235)
    };
    if (kind == 0 && mode >= 0 && mode < 14) return trails[mode];
    if (kind == 1 && mode >= 0 && mode < 8) return impacts[mode];
    if (kind == 2 && mode >= 0 && mode < 8) return cushions[mode];
    if (kind == 3 && mode >= 0 && mode < 6) return pockets[mode];
    return IM_COL32(80,80,90,190);
}

// معاينة بصرية متحركة داخل بطاقات Effects: ذيل/أفعى، كرة، شرارات، حلقة جيب.
static void DrawEffectPreview(ImDrawList* dl, ImVec2 mn, ImVec2 mx, int kind, int mode, float time) {
    if (!dl) return;
    const ImVec2 c((mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.50f);
    const float w = mx.x - mn.x;
    const float pulse = 0.65f + 0.35f * (0.5f + 0.5f * sinf(time * 4.0f + mode));
    ImU32 red = IM_COL32(255, 50, 72, 235);
    ImU32 ice = IM_COL32(180, 235, 255, 235);
    ImU32 gold = IM_COL32(255, 210, 92, 235);
    ImU32 blue = IM_COL32(80, 160, 255, 235);
    if (kind == 0) {
        // ذيل متعرج يشبه الأفعى خلف كرة مضيئة.
        ImVec2 pts[12];
        for (int i=0;i<12;++i) {
            float x = mn.x + 13.0f + i * (w - 30.0f) / 11.0f;
            float y = c.y + sinf(time * 5.0f - i * 0.72f + mode) * (3.0f + mode % 3);
            pts[i] = ImVec2(x, y);
            if (i > 0) dl->AddLine(pts[i-1], pts[i], EffectCardColor(0, mode), 7.0f);
        }
        dl->AddPolyline(pts, 12, EffectCardColor(0, mode), false, 2.3f);
        ImVec2 head(mn.x + w - 18.0f, c.y + sinf(time * 5.0f + mode) * 3.0f);
        dl->AddCircle(head, 8.0f + pulse * 2.0f, EffectCardColor(0, mode), 24, 4.0f);
        dl->AddCircleFilled(head, 4.0f, IM_COL32(255,255,255,245), 20);
        if (mode==6 || mode==11 || mode==13) {
            for (int i=0;i<4;++i) dl->AddCircleFilled(pts[2+i*2], 1.5f + pulse, IM_COL32(255,255,255,190), 8);
        }
    } else if (kind == 1) {
        // انفجار صورة مصغرة عند اصطدام كرتين.
        ImVec2 p(mn.x + w * 0.5f + sinf(time*3.0f)*2.0f, c.y);
        ImU32 col = EffectCardColor(1, mode);
        dl->AddCircle(p, 10.0f + pulse*4.0f, col, 24, 3.0f);
        dl->AddCircleFilled(p, 3.0f, IM_COL32(255,255,255,245), 12);
        for(int i=0;i<8;++i){ float a=time*4.0f+i*0.785f; float r=9.0f+pulse*9.0f; dl->AddLine(p+ImVec2(cosf(a)*4,sinf(a)*4),p+ImVec2(cosf(a)*r,sinf(a)*r),col,1.8f); }
    } else if (kind == 2) {
        // ومضة على الحافة مع شظايا ثلجية.
        float y = c.y + sinf(time*4.0f)*2.0f;
        dl->AddLine(ImVec2(mn.x+14,y), ImVec2(mx.x-14,y), IM_COL32(90,100,120,100), 2.0f);
        ImVec2 p(mx.x-25.0f,y);
        ImU32 col = EffectCardColor(2, mode);
        for(int i=0;i<7;++i){ float a=-1.25f+i*0.42f+sinf(time*3+i)*0.12f; float r=7+pulse*8; dl->AddLine(p,p+ImVec2(cosf(a)*r,sinf(a)*r),col,2.0f); }
        dl->AddCircleFilled(p,3.0f,col,12);
    } else {
        // بوابة/نبضة داخل الجيب.
        ImVec2 p(c.x,c.y);
        ImU32 col = EffectCardColor(3, mode);
        for(int i=0;i<3;++i) dl->AddCircle(p, 5.0f+i*5.0f+fmodf(time*18.0f,8.0f), col, 28, 1.8f);
        dl->AddCircleFilled(p, 3.0f, mode==5 ? IM_COL32(8,3,20,255) : IM_COL32(255,255,255,230), 16);
    }
}

// Events exposed for the future panel adapter. They do not perform network or installer work themselves.
enum QpSystemPanelAction : int {
    QP_SYSTEM_ACTION_NONE = 0,
    QP_SYSTEM_ACTION_REFRESH_STATUS = 1,
    QP_SYSTEM_ACTION_REQUEST_UPDATE = 2,
    QP_SYSTEM_ACTION_ACK_NOTICE = 3,
    QP_SYSTEM_ACTION_OPEN_UPDATES_CHANNEL = 4
};
using QpSystemPanelActionHandler = void (*)(QpSystemPanelAction);
static QpSystemPanelActionHandler g_qpSystemPanelActionHandler = nullptr;
static QpSystemPanelAction g_qpPendingSystemPanelAction = QP_SYSTEM_ACTION_NONE;
static inline void QpSetSystemPanelActionHandler(QpSystemPanelActionHandler handler) { g_qpSystemPanelActionHandler = handler; }
static inline void QpRequestSystemPanelAction(QpSystemPanelAction action) {
    if (g_qpSystemPanelActionHandler) g_qpSystemPanelActionHandler(action);
    else g_qpPendingSystemPanelAction = action;
}
static inline bool QpTakePendingSystemPanelAction(QpSystemPanelAction* action) {
    if (!action || g_qpPendingSystemPanelAction == QP_SYSTEM_ACTION_NONE) return false;
    *action = g_qpPendingSystemPanelAction;
    g_qpPendingSystemPanelAction = QP_SYSTEM_ACTION_NONE;
    return true;
}

// State shared by the remote gate and the three full-screen service pages.
static int g_qpSystemPage = 0;
static int g_qpSelectedNotice = -1;
// The first remote notice is shown before login and acknowledged for this session.
static int g_qpAcknowledgedGateNotificationId = 0;
static std::string g_qpAcknowledgedGateNotice;
static bool QpHasUnacknowledgedRemoteNotice(const QpRemotePanelSnapshot& remote) {
    if (!remote.notifications.empty()) {
        const int id = remote.notifications.front().id;
        return id > 0 && id != g_qpAcknowledgedGateNotificationId;
    }
    return !remote.notice.empty() && remote.notice != g_qpAcknowledgedGateNotice;
}

// ================================================================
// محتوى المنطقة الرئيسية
// ================================================================
static void DrawContentArea(float winW, float winH, float sidebarW) {
    (void)sidebarW;
    bool need_save = false;

    ImGuiContext& g  = *GImGui;
    ImDrawList*   dl = GetWindowDrawList();
    ImVec2        wp = GetWindowPos();
    const float   uiA = GetStyle().Alpha;

    // انتقال ناعم عند تبديل التبويب (تلاشي + انزلاق خفيف)
    static int   s_lastTab = -1;
    static float s_tabAnim = 1.0f;
    if (s_lastTab != g_menu.currentTab) { s_lastTab = g_menu.currentTab; s_tabAnim = 0.0f; }
    s_tabAnim = ImMin(1.0f, s_tabAnim + GetIO().DeltaTime * 5.5f);
    const float tabE = EaseOutQuart(s_tabAnim);

    const float sx = winW / 1460.0f;
    const float sy = winH / 820.0f;
    const bool fullSystemPage = (g_menu.currentTab == 5);
    const float headerH = 100.0f * sy;
    const float mainRight = fullSystemPage ? winW : winW - sidebarW - 21.0f * sx;
    const float contentX = fullSystemPage ? 0.0f : 18.0f * sx;
    const float contentRight = fullSystemPage ? winW : mainRight - 15.0f * sx;
    const float contentTop = fullSystemPage ? 0.0f : headerH + 12.0f * sy;
    const float footerH = fullSystemPage ? 0.0f : 14.0f * sy;
    const float contentBottom = winH - footerH;
    const float innerX = fullSystemPage ? 0.0f : contentX + 12.0f * sx;
    const float innerY = fullSystemPage ? 0.0f : contentTop + 12.0f * sy;
    const float innerW = fullSystemPage ? winW : contentRight - innerX - 21.0f * sx;
    const float innerH = fullSystemPage ? winH : contentBottom - innerY - 8.0f * sy;

    if (!fullSystemPage) {
        const ImU32 panelFill = IM_COL32(18,19,23,255);
        const ImU32 panelEdge = IM_COL32(48,50,57,230);
        dl->AddRectFilled(ImVec2(wp.x + contentX, wp.y + contentTop),
                          ImVec2(wp.x + contentRight, wp.y + contentBottom),
                          AlphaMul(panelFill, uiA), 16.0f * sx);
        dl->AddRect(ImVec2(wp.x + contentX, wp.y + contentTop),
                    ImVec2(wp.x + contentRight, wp.y + contentBottom),
                    AlphaMul(panelEdge, uiA), 16.0f * sx, 0, 1.5f*sx);
    }

    // المحتوى: صفحات النظام تملأ الإطار كما في الصور، وبقية التبويبات تبدأ أسفل الشريط.
    SetCursorPos(ImVec2(innerX, innerY));
    PushStyleColor(ImGuiCol_ChildBg, ImVec4(0,0,0,0));
    PushStyleColor(ImGuiCol_Button,        ImVec4(0.105f,0.11f,0.13f,1.0f));
    PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.15f,0.17f,0.16f,1.0f));
    PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.20f,0.23f,0.21f,1.0f));
    PushStyleColor(ImGuiCol_FrameBg,        ImVec4(0.075f,0.08f,0.095f,1.0f));
    PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.11f,0.13f,0.12f,1.0f));
    PushStyleColor(ImGuiCol_FrameBgActive,  ImVec4(0.14f,0.18f,0.15f,1.0f));
    PushStyleColor(ImGuiCol_SliderGrab,       ImVec4(0.83f,0.84f,0.87f,1.0f));
    PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.96f,0.97f,0.99f,1.0f));
    PushStyleColor(ImGuiCol_CheckMark,        ImVec4(0.22f,0.88f,0.59f,1.0f));
    PushStyleColor(ImGuiCol_ScrollbarGrab,        ImVec4(0.30f,0.31f,0.35f,0.8f));
    PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
    PushStyleVar(ImGuiStyleVar_GrabRounding, 10.0f);
    PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(12.0f,9.0f));
    PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(12.0f,10.0f));
    BeginChild(O("##ContentArea"), ImVec2(innerW, innerH), false);
    if (g_menu.currentTab != 5) SetCursorPosY(GetCursorPosY() + (1.0f - tabE) * 14.0f);

    auto DrawSection = [&](const char* title) {
        Dummy(ImVec2(0, 10));
        ImDrawList* sdl = GetWindowDrawList();
        ImVec2 sPos = GetCursorScreenPos();
        float sW = GetContentRegionAvail().x;
        float sH = 38.0f;
        sdl->AddRectFilled(sPos, ImVec2(sPos.x + sW, sPos.y + sH),
            IM_COL32(27, 23, 30, 225), 10.0f);
        sdl->AddLine(ImVec2(sPos.x, sPos.y + 4), ImVec2(sPos.x, sPos.y + sH - 4), GOLD_BRIGHT, 3.0f);
        SetCursorPosX(GetCursorPosX() + 14);
        SetCursorPosY(GetCursorPosY() + (sH - GImGui->FontSize) * 0.5f);
        TextColored(GOLD_VEC4, "%s", title);
        Dummy(ImVec2(0, 8));
    };
    (void)DrawSection;

    switch (g_menu.currentTab) {
        case 7: { // مدخل قديم يحوّل مباشرة إلى معلومات اللعبة داخل الإعدادات.
            g_menu.currentTab = 4;
            break;
        }
        case 0: {   // Draw - 4 خانات رئيسية بتوزيع مرتب حسب الصورة المرجعية
            // ═══════════════════════════════════════════════════════════
            // التبويب الأول مقسّم إلى 4 خانات رئيسية:
            //   0) خطوط التنبؤ   1) الجيوب   2) زوايا الطاولة   3) حجم الواجهة
            // الفئات على اليمين والمحتوى التفاعلي على اليسار، كما في المرجع.
            // جميع الوظائف السابقة محفوظة بالكامل بدون أي حذف.
            // ═══════════════════════════════════════════════════════════
            static int s_drawSection = 0;
            if (s_drawSection < 0 || s_drawSection > 3) s_drawSection = 0;

            const char* catLabels[4] = {
                L("Prediction Lines",  "ﻂﻄﺨﻟﺍ ﻢﺳﺭ"),
                L("Pockets",           "ﺏﻮﻴﺠﻟﺍ ﻢﺳﺭ"),
                L("Table Corners",     "ﺔﻟﻭﺎﻄﻟﺍ ﺎﻳﺍﻭﺯ"),
                L("UI Size",           "ﺔﺟﺎﻬﻟﺍ ﻢﺠﺣ")
            };

            // نسب وأبعاد مأخوذة من لقطة الشاشة الرئيسية (996×626): خيارات المحتوى يسارًا والفئات يمينًا.
            const float sx = winW / 996.0f;
            const float sy = winH / 626.0f;
            const float availW0  = GetContentRegionAvail().x;
            const float availH0  = GetContentRegionAvail().y;
            const float gapMain  = 14.0f * sx;
            float catW = availW0 * 0.235f;
            if (catW < 104.0f * sx) catW = 104.0f * sx;
            if (catW > 232.0f * sx) catW = 232.0f * sx;
            float panelW = availW0 - catW - gapMain;
            if (panelW < 180.0f * sx) { panelW = availW0 * 0.72f; catW = availW0 - panelW - gapMain; }
            float panelH = availH0 - 4.0f * sy;
            if (panelH < 140.0f * sy) panelH = 140.0f * sy;
            const ImVec2 drawOrigin = GetCursorScreenPos();

            // ——— أدوات رسم موحّدة داخل الخانات ———
            auto SubTitle = [&](const char* txt) {
                const ImVec2 p=GetCursorScreenPos();
                const float w=GetContentRegionAvail().x;
                const float h=39.0f;
                const ImVec2 q(p.x+w,p.y+h);
                const ImVec2 ts=CalcTextSize(txt);
                const auto langIt=persistent_int.find(O("iLang"));
                const bool rtl=langIt!=persistent_int.end()&&langIt->second==1;
                ImDrawList* draw=GetWindowDrawList();
                const float a=GetStyle().Alpha;
                draw->AddRectFilled(ImVec2(p.x,p.y+2.0f),ImVec2(q.x,q.y+2.0f),AlphaMul(IM_COL32(0,0,0,65),a),12.0f);
                draw->AddRectFilled(p,q,AlphaMul(IM_COL32(22,23,28,255),a),12.0f);
                draw->AddRect(p,q,AlphaMul(IM_COL32(58,61,69,255),a),12.0f,0,1.0f);
                const float cx=rtl?q.x-22.0f:p.x+22.0f;
                draw->AddCircleFilled(ImVec2(cx,p.y+h*0.5f),11.5f,AlphaMul(IM_COL32(46,49,57,255),a),24);
                draw->AddCircle(ImVec2(cx,p.y+h*0.5f),11.5f,AlphaMul(IM_COL32(112,116,128,220),a),24,1.0f);
                const float tx=rtl?q.x-43.0f-ts.x:p.x+43.0f;
                draw->AddText(GetFont(),GetFontSize()*0.96f,ImVec2(tx,p.y+(h-ts.y)*0.5f),AlphaMul(IM_COL32(218,220,226,255),a),txt);
                Dummy(ImVec2(w,h+8.0f));
            };

            auto SliderRow = [&](const char* id, int& value, int vmin, int vmax, const char* fmt) {
                const ImVec2 p=GetCursorScreenPos();
                const float w=GetContentRegionAvail().x;
                const float frameH=GetFrameHeight();
                const float cardH=frameH+30.0f;
                const ImVec2 q(p.x+w,p.y+cardH);
                ImDrawList* draw=GetWindowDrawList();
                draw->AddRectFilled(ImVec2(p.x,p.y+4.0f),ImVec2(q.x,q.y+4.0f),IM_COL32(0,0,0,94),15.0f);
                draw->AddRectFilled(p,q,IM_COL32(23,24,29,255),15.0f);
                draw->AddRect(p,q,IM_COL32(69,72,81,255),15.0f,0,1.2f);
                draw->AddLine(ImVec2(p.x+15.0f,p.y+2.0f),ImVec2(q.x-15.0f,p.y+2.0f),IM_COL32(106,109,119,110),1.0f);
                const float ratio=vmax>vmin?ImClamp((float)(value-vmin)/(float)(vmax-vmin),0.0f,1.0f):0.0f;
                draw->AddRectFilled(ImVec2(p.x+12.0f,p.y+cardH-3.0f),ImVec2(p.x+12.0f+(w-24.0f)*ratio,p.y+cardH-1.0f),IM_COL32(224,228,236,230),1.0f);
                PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
                PushStyleVar(ImGuiStyleVar_GrabRounding,  10.0f);
                PushStyleColor(ImGuiCol_FrameBg,          ImVec4(0.09f, 0.09f, 0.11f, 1.0f));
                PushStyleColor(ImGuiCol_FrameBgHovered,   ImVec4(0.13f, 0.13f, 0.155f, 1.0f));
                PushStyleColor(ImGuiCol_SliderGrab,       ImVec4(0.82f,0.84f,0.88f,1.0f));
                PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.96f, 0.97f, 1.0f, 1.0f));
                SetCursorScreenPos(ImVec2(p.x+14.0f,p.y+(cardH-frameH)*0.5f));
                SetNextItemWidth(w-28.0f);
                need_save |= SliderInt(id, &value, vmin, vmax, fmt);
                PopStyleColor(4);
                PopStyleVar(2);
                SetCursorScreenPos(ImVec2(p.x,p.y+cardH+12.0f));
                Dummy(ImVec2(0,1));
            };

            // ═══════════ الفئات على اليمين كما في المرجع ═══════════
            SetCursorScreenPos(ImVec2(drawOrigin.x + panelW + gapMain, drawOrigin.y));
            PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
            PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
            BeginChild(O("##DrawSectionTabs"), ImVec2(catW, panelH), false);
            {
                const float btnH = 70.0f * sy;
                const float btnGap = 13.0f * sy;
                const float catA   = GetStyle().Alpha;
                const float catDt  = ImMin(1.0f, GetIO().DeltaTime * 12.0f);
                static float s_catSel[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
                static float s_catHov[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
                ImDrawList* cdl = GetWindowDrawList();
                for (int i = 0; i < 4; ++i) {
                    ImVec2 mn = GetCursorScreenPos();
                    float  bw = GetContentRegionAvail().x;
                    ImVec2 mx = ImVec2(mn.x + bw, mn.y + btnH);

                    PushID(i);
                    if (InvisibleButton(O("##draw_cat"), ImVec2(bw, btnH))) s_drawSection = i;
                    const bool hov = IsItemHovered();
                    PopID();

                    s_catSel[i] += ((s_drawSection == i ? 1.0f : 0.0f) - s_catSel[i]) * catDt;
                    s_catHov[i] += ((hov ? 1.0f : 0.0f) - s_catHov[i]) * catDt;
                    const float sv = s_catSel[i];
                    const float hv = s_catHov[i];

                    // بطاقة مسطحة؛ الفئة المختارة بيضاء كما في لقطة الشاشة.
                    cdl->AddRectFilled(mn, mx,
                        AlphaMul(sv > 0.5f ? IM_COL32(246,247,249,255) : IM_COL32(hv > 0.1f ? 34 : 22, hv > 0.1f ? 34 : 22, hv > 0.1f ? 37 : 25, 255), catA), 14.0f * sx);
                    cdl->AddRect(mn, mx,
                        AlphaMul(sv > 0.5f ? IM_COL32(246,247,249,255) : IM_COL32(49,49,53,255), catA), 14.0f * sx, 0, 1.0f * sx);

                    // أيقونة صغيرة في الطرف الأيمن، والنص بمحاذاة اليمين إلى يسارها.
                    const float chipR = ImMin(17.0f * sx, btnH * 0.27f);
                    const ImVec2 chipC(mx.x - 22.0f * sx, mn.y + btnH * 0.5f);
                    static const int chipIcons[4] = { QP_UI_ICON_DRAW_AIM, QP_UI_ICON_TARGET, QP_UI_ICON_MENU_LIST, QP_UI_ICON_SETTINGS_GEAR };
                    QpDrawUiIcon(cdl, chipIcons[i], chipC, chipR * 1.75f,
                        AlphaMul(sv > 0.5f ? IM_COL32(16,16,18,255) : IM_COL32(162,164,170,255), catA));
                    const char* lbl = catLabels[i];
                    ImFont* catFont = GetFont();
                    const float catFontSize = GetFontSize() * 1.10f;
                    const float rightEdge = chipC.x - chipR - 13.0f * sx;
                    const float leftEdge = mn.x + 12.0f * sx;
                    const float maxTextW = ImMax(20.0f * sx, rightEdge - leftEdge);
                    const ImVec2 tsz = catFont->CalcTextSizeA(catFontSize, maxTextW, maxTextW, lbl);
                    const float tx = ImMax(leftEdge, rightEdge - tsz.x);
                    const float ty = mn.y + (btnH - tsz.y) * 0.5f;
                    cdl->PushClipRect(ImVec2(mn.x + 8.0f*sx, mn.y + 4.0f*sy), ImVec2(mx.x - 8.0f*sx, mx.y - 4.0f*sy), true);
                    cdl->AddText(catFont, catFontSize, ImVec2(tx, ty),
                        AlphaMul(sv > 0.5f ? IM_COL32(12,12,14,255) : IM_COL32(151,153,159,255), catA), lbl);
                    cdl->PopClipRect();

                    if (i < 3) Dummy(ImVec2(0, btnGap));
                }
            }
            EndChild();
            PopStyleVar();
            PopStyleColor();

            // ابدأ لوحة الإعدادات عند اليسار؛ الفئات مرسومة في العمود الأيمن.
            SetCursorScreenPos(drawOrigin);
            // انتقال ناعم عند تبديل الخانة (يُحسب بعد معالجة النقر وقبل رسم المحتوى)
            static int   s_secPrev = -1;
            static float s_secAnim = 1.0f;
            if (s_secPrev != s_drawSection) { s_secPrev = s_drawSection; s_secAnim = 0.0f; }
            s_secAnim = ImMin(1.0f, s_secAnim + GetIO().DeltaTime * 6.0f);
            const float secE = EaseOutQuart(s_secAnim);

            // ═══════════ المحتوى (يسار) ═══════════
            PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.063f, 0.063f, 0.078f, 0.94f));
            PushStyleColor(ImGuiCol_Border,  ImVec4(0.24f, 0.24f, 0.27f, 0.75f));
            PushStyleVar(ImGuiStyleVar_ChildRounding, 14.0f);
            PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
            BeginChild(O("##DrawSectionBody"), ImVec2(panelW, panelH), false);
            SetMenuFontScale(1.12f);
            SetCursorPosY(GetCursorPosY() + (1.0f - secE) * 12.0f);

            switch (s_drawSection) {
                case 0: {   // Precision Line Studio: redesigned, responsive, original charcoal/silver palette.
                    const float sx = winW / 996.0f;
                    const float sy = winH / 626.0f;
                    const float rw = GetContentRegionAvail().x;
                    const float alpha = GetStyle().Alpha;
                    const bool rtl = persistent_int.find(O("iLang")) != persistent_int.end() && persistent_int[O("iLang")] == 1;
                    ImDrawList* rdl = GetWindowDrawList();

                    bool& drawLines = persistent_bool[O("bESP_DrawPredictionLine")];
                    bool& opponentLines = persistent_bool[O("bDrawOnOpponentTurn")];
                    bool& singleLine = persistent_bool[O("bSingleLineOnly")];
                    bool& showNumbers = persistent_bool[O("bESP_ShowBallNumbers")];
                    int& lineStyle = persistent_int[O("iLineStyle")];
                    lineStyle = SanitizeLineStyle(lineStyle);

                    // Hero banner.
                    const ImVec2 hero = GetCursorScreenPos();
                    const float heroH = 58.0f * sy;
                    const ImVec2 heroMax(hero.x + rw, hero.y + heroH);
                    rdl->AddRectFilled(ImVec2(hero.x, hero.y + 3.0f * sy), ImVec2(heroMax.x, heroMax.y + 3.0f * sy), AlphaMul(IM_COL32(0, 0, 0, 92), alpha), 18.0f * sx);
                    rdl->AddRectFilled(hero, heroMax, AlphaMul(IM_COL32(22, 24, 29, 255), alpha), 18.0f * sx);
                    rdl->AddRectFilled(ImVec2(hero.x + 1.0f, hero.y + 1.0f), ImVec2(heroMax.x - 1.0f, hero.y + 2.5f * sy), AlphaMul(IM_COL32(255, 255, 255, 26), alpha), 1.0f);
                    rdl->AddRect(hero, heroMax, AlphaMul(IM_COL32(69, 73, 83, 255), alpha), 18.0f * sx, 0, 1.25f * sx);
                    const ImVec2 heroIcon(rtl ? heroMax.x - 42.0f * sx : hero.x + 42.0f * sx, hero.y + heroH * 0.5f);
                    rdl->AddCircleFilled(heroIcon, 27.0f * sx, AlphaMul(IM_COL32(37, 40, 47, 255), alpha), 32);
                    rdl->AddCircle(heroIcon, 27.0f * sx, AlphaMul(IM_COL32(113, 119, 132, 170), alpha), 32, 1.2f * sx);
                    DrawPremiumUiIcon(rdl, 10, heroIcon, 40.0f * sx, alpha);
                    const char* heroTitle = L("PRECISION LINE STUDIO", "ﺔﻘﻴﻗﺪﻟﺍ ﻂﻄﺨﻟﺍ ﻢﺳﺭ");
                    const char* heroSub = L("AIM  •  TRAJECTORY  •  CONTROL", "ﻢﻜﺤﺘﻟﺍ  •  ﺭﺎﺴﻤﻟﺍ  •  ﻒﺪﻬﻟﺍ");
                    const float heroTextRight = rtl ? heroMax.x - 82.0f * sx : hero.x + rw - 18.0f * sx;
                    const float heroTextLeft = rtl ? hero.x + 82.0f * sx : hero.x + 82.0f * sx;
                    const ImVec2 heroTitleSize = GetFont()->CalcTextSizeA(GetFontSize() * 1.17f, rw - 108.0f * sx, rw - 108.0f * sx, heroTitle);
                    const float heroTitleX = rtl ? heroTextRight - heroTitleSize.x : heroTextLeft;
                    rdl->AddText(GetFont(), GetFontSize() * 1.17f, ImVec2(heroTitleX, hero.y + 8.0f * sy), AlphaMul(IM_COL32(236, 238, 243, 255), alpha), heroTitle);
                    const ImVec2 heroSubSize = GetFont()->CalcTextSizeA(GetFontSize() * 0.75f, rw - 108.0f * sx, rw - 108.0f * sx, heroSub);
                    const float heroSubX = rtl ? heroTextRight - heroSubSize.x : heroTextLeft;
                    rdl->AddText(GetFont(), GetFontSize() * 0.75f, ImVec2(heroSubX, hero.y + heroH - heroSubSize.y - 7.0f * sy), AlphaMul(IM_COL32(154, 159, 169, 255), alpha), heroSub);
                    const char* countText = "05 STYLES";
                    const ImVec2 countSize = CalcTextSize(countText);
                    const float chipW = countSize.x + 22.0f * sx;
                    const float chipRight = rtl ? hero.x + 12.0f * sx + chipW : heroMax.x - 12.0f * sx;
                    const ImVec2 chipMax(chipRight, hero.y + heroH * 0.5f + 13.0f * sy);
                    const ImVec2 chipMin(chipMax.x - chipW, chipMax.y - countSize.y - 10.0f * sy);
                    rdl->AddRectFilled(chipMin, chipMax, AlphaMul(IM_COL32(33, 36, 43, 255), alpha), 10.0f * sx);
                    rdl->AddRect(chipMin, chipMax, AlphaMul(IM_COL32(81, 86, 97, 210), alpha), 10.0f * sx, 0, 1.0f * sx);
                    rdl->AddText(ImVec2(chipMin.x + 11.0f * sx, chipMin.y + 5.0f * sy), AlphaMul(IM_COL32(199, 203, 211, 255), alpha), countText);
                    SetCursorScreenPos(ImVec2(hero.x, heroMax.y + 10.0f * sy));
                    Dummy(ImVec2(rw, 1.0f));

                    // Four large, animated feature cards in a balanced two-column layout.
                    auto DrawLineOption = [&](const char* id, const char* label, bool& value, bool enabled, int iconIndex, float x, float y, float cardW, float cardH) {
                        const ImVec2 mn(x, y), mx(x + cardW, y + cardH);
                        SetCursorScreenPos(mn);
                        const bool pressed = InvisibleButton(id, ImVec2(cardW, cardH));
                        const bool hovered = IsItemHovered();
                        const bool held = IsItemActive();
                        if (pressed && enabled) { value = !value; need_save = true; }
                        const bool on = enabled && value;
                        static std::map<ImGuiID, float> optionAnim;
                        const ImGuiID optionId = GetCurrentWindow()->GetID(id);
                        float& hoverT = optionAnim[optionId];
                        hoverT += ((hovered ? 1.0f : 0.0f) - hoverT) * ImMin(1.0f, GetIO().DeltaTime * 13.0f);
                        rdl->AddRectFilled(ImVec2(mn.x, mn.y + 3.0f * sy), ImVec2(mx.x, mx.y + 3.0f * sy), AlphaMul(IM_COL32(0, 0, 0, 98), alpha), 16.0f * sx);
                        const int lift = (int)(hoverT * 5.0f);
                        const ImU32 fill = on ? IM_COL32(29, 31, 36, 255) : IM_COL32(18 + lift, 20 + lift, 24 + lift, 255);
                        rdl->AddRectFilled(mn, mx, AlphaMul(fill, alpha), 16.0f * sx);
                        rdl->AddRectFilled(ImVec2(mn.x + 17.0f * sx, mn.y + 1.0f), ImVec2(mx.x - 17.0f * sx, mn.y + 2.2f * sy), AlphaMul(IM_COL32(255, 255, 255, on ? 25 : 14), alpha), 1.0f);
                        const ImU32 edge = on ? IM_COL32(153, 159, 171, 245) : IM_COL32(51 + lift * 2, 54 + lift * 2, 62 + lift * 2, 255);
                        rdl->AddRect(mn, mx, AlphaMul(edge, alpha), 16.0f * sx, 0, on ? 1.6f * sx : 1.1f * sx);
                        if (hovered) rdl->AddRect(ImVec2(mn.x + 1.5f, mn.y + 1.5f), ImVec2(mx.x - 1.5f, mx.y - 1.5f), AlphaMul(IM_COL32(211, 218, 228, (int)(24 + hoverT * 58)), alpha), 15.0f * sx, 0, 1.0f * sx);
                        if (held) rdl->AddRectFilled(mn, mx, AlphaMul(IM_COL32(255, 255, 255, 10), alpha), 16.0f * sx);

                        const float sw = 53.0f * sx, sh = 29.0f * sy;
                        const ImVec2 swMin(rtl ? mn.x + 15.0f * sx : mx.x - sw - 15.0f * sx, mn.y + (cardH - sh) * 0.5f);
                        const ImVec2 swMax(swMin.x + sw, swMin.y + sh);
                        rdl->AddRectFilled(ImVec2(swMin.x, swMin.y + 2.0f * sy), ImVec2(swMax.x, swMax.y + 2.0f * sy), AlphaMul(IM_COL32(0, 0, 0, 115), alpha), sh * 0.5f);
                        const ImU32 track = on ? IM_COL32(222, 225, 232, 255) : IM_COL32(47, 49, 56, 255);
                        rdl->AddRectFilled(swMin, swMax, AlphaMul(track, alpha), sh * 0.5f);
                        rdl->AddRect(swMin, swMax, AlphaMul(on ? IM_COL32(247, 249, 252, 230) : IM_COL32(91, 95, 105, 230), alpha), sh * 0.5f, 0, 1.0f * sx);
                        const float kr = sh * 0.34f;
                        const float kx = on ? swMax.x - sh * 0.5f : swMin.x + sh * 0.5f;
                        const float ky = (swMin.y + swMax.y) * 0.5f;
                        rdl->AddCircleFilled(ImVec2(kx + 1.0f, ky + 1.5f), kr + 1.5f, AlphaMul(IM_COL32(0, 0, 0, 92), alpha), 24);
                        rdl->AddCircleFilled(ImVec2(kx, ky), kr, AlphaMul(on ? IM_COL32(25, 27, 31, 255) : IM_COL32(208, 211, 218, 255), alpha), 24);
                        rdl->AddCircle(ImVec2(kx, ky), kr, AlphaMul(IM_COL32(255, 255, 255, 80), alpha), 24, 1.0f);

                        const ImVec2 iconC(rtl ? mx.x - 39.0f * sx : mn.x + 39.0f * sx, mn.y + cardH * 0.5f);
                        rdl->AddCircleFilled(iconC, 17.0f * sx, AlphaMul(IM_COL32(33, 36, 42, 255), alpha), 28);
                        rdl->AddCircle(iconC, 17.0f * sx, AlphaMul(IM_COL32(87, 92, 104, 180), alpha), 28, 1.0f * sx);
                        DrawPremiumUiIcon(rdl, iconIndex, iconC, 27.0f * sx, alpha * (enabled ? 0.92f : 0.35f));
                        const float textMin = rtl ? swMax.x + 12.0f * sx : iconC.x + 24.0f * sx;
                        const float textMax = rtl ? iconC.x - 23.0f * sx : swMin.x - 12.0f * sx;
                        const float labelW = ImMax(32.0f * sx, textMax - textMin);
                        const float fs = GetFontSize() * 1.02f;
                        const ImVec2 ts = GetFont()->CalcTextSizeA(fs, labelW, labelW, label);
                        const float tx = rtl ? textMax - ts.x : textMin;
                        rdl->AddText(GetFont(), fs, ImVec2(tx, mn.y + (cardH - ts.y) * 0.5f), AlphaMul(enabled ? IM_COL32(225, 228, 234, 255) : IM_COL32(120, 122, 128, 255), alpha), label);
                    };
                    const float cardGap = 11.0f * sx;
                    const float cardW = (rw - cardGap) * 0.5f;
                    const float cardH = 77.0f * sy;
                    const ImVec2 optionOrigin = GetCursorScreenPos();
                    DrawLineOption(O("##refDrawLines"), L("Draw lines", "ﻂﻄﺨﻟﺍ ﻢﺳﺭ"), drawLines, true, 3, optionOrigin.x, optionOrigin.y, cardW, cardH);
                    DrawLineOption(O("##refOpponent"), L("Lines on opponent turn", "ﻢﺼﺨﻟﺍ ﺪﻨﻋ ﻂﻄﺧ"), opponentLines, true, 1, optionOrigin.x + cardW + cardGap, optionOrigin.y, cardW, cardH);
                    const float row2Y = optionOrigin.y + cardH + 10.0f * sy;
                    DrawLineOption(O("##refSingleLine"), L("Single line only", "ﻂﻘﻓ ﺪﺣﺍﻭ ﻂﺧ"), singleLine, true, 9, optionOrigin.x, row2Y, cardW, cardH);
                    DrawLineOption(O("##refNumbers"), L("Show ball numbers", "ﺕﺍﺮﻜﻟﺍ ﻡﺎﻗﺭﺃ ﺭﺎﻬﻇﺇ"), showNumbers, lineStyle == LINE_STYLE_1, 11, optionOrigin.x + cardW + cardGap, row2Y, cardW, cardH);
                    SetCursorScreenPos(ImVec2(optionOrigin.x, row2Y + cardH + 11.0f * sy));
                    Dummy(ImVec2(rw, 1.0f));

                    // Thickness: tactile slider with a large value capsule and numbered tick marks.
                    const float sliderH = 70.0f * sy;
                    const ImVec2 smn = GetCursorScreenPos();
                    const ImVec2 smx(smn.x + rw, smn.y + sliderH);
                    const bool sliderPressed = InvisibleButton(O("##refThickness"), ImVec2(rw, sliderH));
                    const bool sliderActive = IsItemActive();
                    int& thickness = persistent_int[O("iLineThickness")];
                    if (thickness < 1 || thickness > 10) thickness = 10;
                    const char* thicknessLabel = L("LINE THICKNESS", "ﻂﺨﻟﺍ ﺔﻛﺎﻤﺳ");
                    const float valueBoxW = 64.0f * sx;
                    const float labelW = ImMin(148.0f * sx, rw * 0.28f);
                    const float trackX0 = rtl ? smn.x + labelW + 28.0f * sx : smn.x + valueBoxW + 22.0f * sx;
                    const float trackX1 = rtl ? smx.x - valueBoxW - 22.0f * sx : smx.x - labelW - 28.0f * sx;
                    if ((sliderPressed || sliderActive) && GetIO().MouseDown[0] && trackX1 > trackX0) {
                        const float t = ImClamp((GetIO().MousePos.x - trackX0) / (trackX1 - trackX0), 0.0f, 1.0f);
                        const int next = 1 + (int)(t * 9.0f + 0.5f);
                        if (next != thickness) { thickness = next; need_save = true; }
                    }
                    rdl->AddRectFilled(ImVec2(smn.x, smn.y + 3.0f * sy), ImVec2(smx.x, smx.y + 3.0f * sy), AlphaMul(IM_COL32(0, 0, 0, 83), alpha), 16.0f * sx);
                    rdl->AddRectFilled(smn, smx, AlphaMul(IM_COL32(22, 24, 29, 255), alpha), 16.0f * sx);
                    rdl->AddRect(smn, smx, AlphaMul(IM_COL32(59, 63, 73, 255), alpha), 16.0f * sx, 0, 1.15f * sx);
                    const float trackY = smn.y + sliderH * 0.58f;
                    const float ratio = (float)(thickness - 1) / 9.0f;
                    const float thicknessPx = trackX1 > trackX0 ? (trackX1 - trackX0) : 1.0f;
                    rdl->AddRectFilled(ImVec2(trackX0, trackY - 4.0f * sy), ImVec2(trackX1, trackY + 4.0f * sy), AlphaMul(IM_COL32(56, 59, 67, 255), alpha), 5.0f * sy);
                    rdl->AddRectFilled(ImVec2(trackX0, trackY - 4.0f * sy), ImVec2(trackX0 + thicknessPx * ratio, trackY + 4.0f * sy), AlphaMul(IM_COL32(207, 212, 221, 255), alpha), 5.0f * sy);
                    for (int i = 0; i < 10; ++i) {
                        const float x = trackX0 + thicknessPx * (float)i / 9.0f;
                        rdl->AddCircleFilled(ImVec2(x, trackY), i < thickness ? 2.3f * sx : 1.7f * sx, AlphaMul(i < thickness ? IM_COL32(246, 248, 251, 245) : IM_COL32(124, 128, 138, 220), alpha), 12);
                    }
                    const float knobX = trackX0 + thicknessPx * ratio;
                    rdl->AddCircleFilled(ImVec2(knobX + 1.2f, trackY + 1.8f), 10.5f * sx, AlphaMul(IM_COL32(0, 0, 0, 110), alpha), 28);
                    rdl->AddCircleFilled(ImVec2(knobX, trackY), 9.0f * sx, AlphaMul(IM_COL32(240, 242, 246, 255), alpha), 28);
                    rdl->AddCircle(ImVec2(knobX, trackY), 9.0f * sx, AlphaMul(IM_COL32(255, 255, 255, 230), alpha), 28, 1.2f * sx);
                    char thicknessText[16]; snprintf(thicknessText, sizeof(thicknessText), "%02d", thickness);
                    const ImVec2 valueMin = rtl ? ImVec2(smx.x - valueBoxW - 17.0f * sx, smn.y + 9.0f * sy) : ImVec2(smn.x + 17.0f * sx, smn.y + 9.0f * sy);
                    const ImVec2 valueMax(valueMin.x + valueBoxW, valueMin.y + sliderH - 18.0f * sy);
                    rdl->AddRectFilled(valueMin, valueMax, AlphaMul(IM_COL32(35, 38, 45, 255), alpha), 11.0f * sx);
                    rdl->AddRect(valueMin, valueMax, AlphaMul(IM_COL32(94, 99, 111, 220), alpha), 11.0f * sx, 0, 1.0f * sx);
                    const ImVec2 valSize = CalcTextSize(thicknessText);
                    rdl->AddText(ImVec2((valueMin.x + valueMax.x - valSize.x) * 0.5f, (valueMin.y + valueMax.y - valSize.y) * 0.5f), AlphaMul(IM_COL32(242, 244, 248, 255), alpha), thicknessText);
                    const ImVec2 labelSize = GetFont()->CalcTextSizeA(GetFontSize() * 0.82f, labelW, labelW, thicknessLabel);
                    const float labelX = rtl ? smn.x + 17.0f * sx : smx.x - labelW - 17.0f * sx;
                    rdl->AddText(GetFont(), GetFontSize() * 0.82f, ImVec2(labelX, smn.y + 9.0f * sy), AlphaMul(IM_COL32(183, 187, 196, 255), alpha), thicknessLabel);
                    SetCursorScreenPos(ImVec2(smn.x, smn.y + sliderH + 8.0f * sy));
                    Dummy(ImVec2(rw, 1.0f));

                    SubTitle(L("CHOOSE YOUR LINE STYLE", "ﻂﺨﻟﺍ ﻂﻤﻧ ﺮﺘﺧﺍ"));
                    const float styleGap = 10.0f * sx;
                    const float styleW = (rw - styleGap * 2.0f) / 3.0f;
                    const float styleH = 83.0f * sy;
                    const int styleIds[5] = {LINE_STYLE_1, LINE_STYLE_2, LINE_STYLE_3, LINE_STYLE_4, LINE_STYLE_5};
                    const char* styleNames[5] = {"SOLID", "SHRINK", "AURORA", "PRISM", "QX GLOW"};
                    const ImVec2 gridOrigin = GetCursorScreenPos();
                    for (int i = 0; i < 5; ++i) {
                        const int row = i / 3, col = i % 3;
                        const ImVec2 mn(gridOrigin.x + col * (styleW + styleGap), gridOrigin.y + row * (styleH + styleGap));
                        const ImVec2 mx(mn.x + styleW, mn.y + styleH);
                        const bool selected = lineStyle == styleIds[i];
                        PushID(i);
                        SetCursorScreenPos(mn);
                        const bool pressed = InvisibleButton("##line_style_card", ImVec2(styleW, styleH));
                        const bool hovered = IsItemHovered();
                        const bool held = IsItemActive();
                        PopID();
                        if (pressed) {
                            if (styleIds[i] != LINE_STYLE_1) persistent_bool[O("bESP_ShowBallNumbers")] = false;
                            lineStyle = styleIds[i];
                            need_save = true;
                        }
                        const ImU32 cardFill = selected ? IM_COL32(39, 42, 49, 255) : IM_COL32(18 + (hovered ? 5 : 0), 20 + (hovered ? 5 : 0), 25 + (hovered ? 6 : 0), 255);
                        rdl->AddRectFilled(ImVec2(mn.x, mn.y + 3.0f * sy), ImVec2(mx.x, mx.y + 3.0f * sy), AlphaMul(IM_COL32(0, 0, 0, 91), alpha), 15.0f * sx);
                        rdl->AddRectFilled(mn, mx, AlphaMul(cardFill, alpha), 15.0f * sx);
                        rdl->AddRectFilled(ImVec2(mn.x + 16.0f * sx, mn.y + 1.0f), ImVec2(mx.x - 16.0f * sx, mn.y + 2.2f * sy), AlphaMul(IM_COL32(255, 255, 255, selected ? 32 : 15), alpha), 1.0f);
                        rdl->AddRect(mn, mx, AlphaMul(selected ? IM_COL32(177, 184, 197, 255) : IM_COL32(54 + (hovered ? 25 : 0), 57 + (hovered ? 25 : 0), 66 + (hovered ? 28 : 0), 255), alpha), 15.0f * sx, 0, selected ? 1.7f * sx : 1.1f * sx);
                        if (held) rdl->AddRectFilled(mn, mx, AlphaMul(IM_COL32(255, 255, 255, 12), alpha), 15.0f * sx);

                        // Distinct line sample for each visual effect; active preview gets a silver/emerald glow.
                        const float centerX = (mn.x + mx.x) * 0.5f;
                        const float previewY = mn.y + styleH * 0.36f;
                        const float halfLine = ImMin(styleW * 0.31f, 74.0f * sx);
                        const ImU32 silver = AlphaMul(selected ? IM_COL32(235, 239, 246, 255) : IM_COL32(182, 188, 199, 245), alpha);
                        const ImU32 mint = AlphaMul(IM_COL32(104, 195, 148, selected ? 220 : 170), alpha);
                        if (i == 0) {
                            rdl->AddLine(ImVec2(centerX - halfLine, previewY), ImVec2(centerX + halfLine, previewY), silver, 3.0f * sx);
                        } else if (i == 1) {
                            for (int seg = 0; seg < 5; ++seg) {
                                const float xa = centerX - halfLine + 2.0f * halfLine * seg / 5.0f;
                                const float xb = centerX - halfLine + 2.0f * halfLine * (seg + 1) / 5.0f;
                                const float width = (4.5f - seg * 0.65f) * sx;
                                rdl->AddLine(ImVec2(xa, previewY), ImVec2(xb, previewY), seg < 2 ? silver : mint, width);
                            }
                        } else if (i == 2) {
                            rdl->AddLine(ImVec2(centerX - halfLine, previewY + 2.0f * sy), ImVec2(centerX + halfLine, previewY + 2.0f * sy), AlphaMul(IM_COL32(84, 166, 129, 95), alpha), 8.0f * sx);
                            rdl->AddLine(ImVec2(centerX - halfLine, previewY), ImVec2(centerX + halfLine, previewY), silver, 2.8f * sx);
                            rdl->AddCircleFilled(ImVec2(centerX, previewY), 4.0f * sx, mint, 20);
                        } else if (i == 3) {
                            const ImVec2 p0(centerX - halfLine, previewY + 4.0f * sy), p1(centerX - halfLine * 0.33f, previewY - 4.0f * sy), p2(centerX + halfLine * 0.24f, previewY + 4.0f * sy), p3(centerX + halfLine, previewY - 4.0f * sy);
                            rdl->AddLine(p0, p1, silver, 2.6f * sx); rdl->AddLine(p1, p2, mint, 2.6f * sx); rdl->AddLine(p2, p3, silver, 2.6f * sx);
                            rdl->AddCircleFilled(p1, 2.4f * sx, mint, 16); rdl->AddCircleFilled(p2, 2.4f * sx, silver, 16);
                        } else {
                            rdl->AddLine(ImVec2(centerX - halfLine, previewY), ImVec2(centerX + halfLine, previewY), AlphaMul(IM_COL32(109, 183, 145, 82), alpha), 10.0f * sx);
                            rdl->AddLine(ImVec2(centerX - halfLine, previewY), ImVec2(centerX + halfLine, previewY), mint, 5.0f * sx);
                            rdl->AddLine(ImVec2(centerX - halfLine, previewY), ImVec2(centerX + halfLine, previewY), silver, 1.8f * sx);
                            rdl->AddCircleFilled(ImVec2(centerX + halfLine, previewY), 4.0f * sx, silver, 18);
                        }
                        const ImVec2 nameSize = CalcTextSize(styleNames[i]);
                        rdl->AddText(ImVec2(centerX - nameSize.x * 0.5f, mn.y + styleH * 0.66f), AlphaMul(selected ? IM_COL32(244, 246, 250, 255) : IM_COL32(181, 185, 194, 255), alpha), styleNames[i]);
                        if (selected) {
                            rdl->AddCircleFilled(ImVec2(mx.x - 14.0f * sx, mn.y + 14.0f * sy), 5.0f * sx, AlphaMul(IM_COL32(231, 235, 242, 255), alpha), 20);
                        }
                    }
                    SetCursorScreenPos(ImVec2(gridOrigin.x, gridOrigin.y + 2.0f * styleH + styleGap));
                    Dummy(ImVec2(rw, 1.0f));
                    break;
                }
                case 1: {   // الجيوب
                    need_save |= ToggleSwitch(L("Draw Pockets",    "ﺏﻮﻴﺠﻟﺍ ﻢﺳﺭ"),      &persistent_bool[O("bESP_DrawPocketsShotState")]);
                    need_save |= ToggleSwitch(L("Rebound Balance", " ﺩﺍﺪﺗﺭﻻﺍ ﺔﻧﺯﺍﻮﻣ"), &persistent_bool[O("bReboundBalance")]);
                    IsStartCircleEnabled();   // يضبط القيمة الافتراضية (مفعّل) عند أول استخدام
                    need_save |= ToggleSwitch(L("Start Circle", "ﺔﻳﺍﺪﺒﻟﺍ ﺓﺮﺋﺍﺩ"), &persistent_bool[O("bStartCircle")]);

                    Dummy(ImVec2(0, 8));
                    SubTitle(L("End Circle Size", "ﺔﻳﺎﻬﻨﻟﺍ ﺓﺮﺋﺍﺩ ﻢﺠﺣ"));
                    {
                        int& ballSizeValue = persistent_int[O("iESP_BallSize")];
                        if (ballSizeValue < 8 || ballSizeValue > 40) ballSizeValue = 16;
                        SliderRow(O("##ballSize"), ballSizeValue, 8, 40, "%d");
                    }

                    SubTitle(L("Start Circle Size", "ﺔﻳﺍﺪﺒﻟﺍ ﺓﺮﺋﺍﺩ ﻢﺠﺣ"));
                    {
                        int& startSizeValue = persistent_int[O("iStartCircleSize")];
                        if (startSizeValue < 8 || startSizeValue > 40) startSizeValue = 16;
                        SliderRow(O("##startCircleSize"), startSizeValue, 8, 40, "%d");
                    }
                    break;
                }

                case 2: {   // زوايا الطاولة
                    // لكل زاوية شريطان (X أفقي / Y عمودي) لمحاذاة الخطوط والجيوب مع حدود الطاولة.
                    auto CornerBlock = [&](const char* title, int corner, const char* idX, const char* idY) {
                        int vx = TableCornerValue(corner, 0);
                        int vy = TableCornerValue(corner, 1);
                        if (vx < -TABLE_CORNER_RANGE || vx > TABLE_CORNER_RANGE) vx = 0;
                        if (vy < -TABLE_CORNER_RANGE || vy > TABLE_CORNER_RANGE) vy = 0;

                        const ImVec2 cardMin=GetCursorScreenPos();
                        const float cardW=GetContentRegionAvail().x;
                        const float frameH=GetFrameHeight();
                        const float cardH=frameH+GetFontSize()+34.0f;
                        const ImVec2 cardMax(cardMin.x+cardW,cardMin.y+cardH);
                        ImDrawList* cardDraw=GetWindowDrawList();
                        cardDraw->AddRectFilled(ImVec2(cardMin.x,cardMin.y+3.0f),ImVec2(cardMax.x,cardMax.y+3.0f),IM_COL32(0,0,0,72),12.0f);
                        cardDraw->AddRectFilled(cardMin,cardMax,IM_COL32(22,23,28,255),12.0f);
                        cardDraw->AddRect(cardMin,cardMax,IM_COL32(54,56,63,255),12.0f,0,1.0f);
                        const ImVec2 titleSize=CalcTextSize(title);
                        const auto langIt=persistent_int.find(O("iLang"));
                        const bool rtl=langIt!=persistent_int.end()&&langIt->second==1;
                        const float titleX=rtl?cardMax.x-15.0f-titleSize.x:cardMin.x+15.0f;
                        cardDraw->AddText(ImVec2(titleX,cardMin.y+7.0f),IM_COL32(221,223,229,255),title);
                        const float gapC=12.0f;
                        const float innerX=cardMin.x+14.0f;
                        const float halfW=(cardW-28.0f-gapC)*0.5f;
                        PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
                        PushStyleVar(ImGuiStyleVar_GrabRounding,  10.0f);
                        PushStyleColor(ImGuiCol_FrameBg,          ImVec4(0.09f, 0.09f, 0.11f, 1.0f));
                        PushStyleColor(ImGuiCol_FrameBgHovered,   ImVec4(0.13f, 0.13f, 0.155f, 1.0f));
                        PushStyleColor(ImGuiCol_SliderGrab,       ImVec4(0.82f,0.84f,0.88f,1.0f));
                        PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.96f, 0.97f, 1.0f, 1.0f));
                        SetCursorScreenPos(ImVec2(innerX,cardMin.y+GetFontSize()+15.0f));
                        SetNextItemWidth(halfW);
                        if (SliderInt(idX, &vx, -TABLE_CORNER_RANGE, TABLE_CORNER_RANGE, "X  %d")) {
                            TableCornerValue(corner, 0) = vx; need_save = true;
                        }
                        SameLine(0, gapC);
                        SetNextItemWidth(halfW);
                        if (SliderInt(idY, &vy, -TABLE_CORNER_RANGE, TABLE_CORNER_RANGE, "Y  %d")) {
                            TableCornerValue(corner, 1) = vy; need_save = true;
                        }
                        PopStyleColor(4);
                        PopStyleVar(2);
                        SetCursorScreenPos(ImVec2(cardMin.x,cardMax.y+10.0f));
                        Dummy(ImVec2(0,1));
                    };

                    CornerBlock(L("Top Left",     "ﺭﺎﺴﻴﻟﺍ ﻰﻠﻋﺃ"), 0, O("##cornerTL_X"), O("##cornerTL_Y"));
                    CornerBlock(L("Top Right",    "ﻦﻴﻤﻴﻟﺍ ﻰﻠﻋﺃ"), 1, O("##cornerTR_X"), O("##cornerTR_Y"));
                    CornerBlock(L("Bottom Left",  "ﺭﺎﺴﻴﻟﺍ ﻞﻔﺳﺃ"), 2, O("##cornerBL_X"), O("##cornerBL_Y"));
                    CornerBlock(L("Bottom Right", "ﻦﻴﻤﻴﻟﺍ ﻞﻔﺳﺃ"), 3, O("##cornerBR_X"), O("##cornerBR_Y"));

                    // زر إعادة ضبط كل الزوايا إلى الصفر بنفس خامة الأزرار الفاخرة.
                    if (QpIconButton(L("Reset Corners", "ﻂﺒﺿ ﺓﺩﺎﻋﺇ"), QP_UI_ICON_REFRESH_STATUS,
                                     ImVec2(GetContentRegionAvail().x, 60.0f), IM_COL32(24,24,28,255))) {
                        for (int c = 0; c < 4; ++c) {
                            TableCornerValue(c, 0) = 0;
                            TableCornerValue(c, 1) = 0;
                        }
                        need_save = true;
                    }
                    Dummy(ImVec2(0, 10));
                    break;
                }

                case 3: {   // حجم الواجهة
                    SubTitle(L("Menu Size", "ﺔﻤﺋﺎﻘﻟﺍ ﻢﺠﺣ"));
                    {
                        int& menuSz = persistent_int[O("iMenuSizeOffset")];
                        if (menuSz < -10 || menuSz > 10) menuSz = 0;
                        SliderRow(O("##menuSize"), menuSz, -10, 10, menuSz == 0 ? O("Normal") : "%d");
                    }
                    break;
                }
            }

            SetMenuFontScale(1.0f);
            EndChild();
            {
                const ImVec2 bMin = GetItemRectMin();
                const ImVec2 bMax = GetItemRectMax();
                if (s_secAnim < 1.0f) {
                    GetForegroundDrawList()->AddRectFilled(
                        ImVec2(bMin.x + 2.0f, bMin.y + 2.0f), ImVec2(bMax.x - 2.0f, bMax.y - 2.0f),
                        AlphaMul(IM_COL32(16, 16, 20, 255), (1.0f - secE) * GetStyle().Alpha), 12.0f);
                }
            }
            PopStyleVar(2);
            PopStyleColor(2);

            break;
        }

        case 1: {   // Auto Play
            DrawLuxurySectionTitle(L("AUTO PLAY STUDIO", "ﻲﺋﺎﻘﻠﺘﻟﺍ ﺐﻌﻠﻟﺍ ﺔﺷﺭﻭ"));
            Dummy(ImVec2(0, 4));
            
            // ═══════════════════════════════════════════════════════════
            // ربط زر AutoPlay مباشرة بالحالة المحفوظة، بدون static state
            // حتى لا يبقى الزر عالقاً على ON بعد تغييره من مكان آخر.
            // ═══════════════════════════════════════════════════════════
            bool autoPlayEnabled = persistent_bool[O("bAutoPlay")];
            if (ToggleSwitch(L("Auto Play", "ﻲﺋﺎﻘﻠﺘﻟﺍ ﺐﻌﻠﻟﺍ"), &autoPlayEnabled)) {
                SetAutoPlayEnabled(autoPlayEnabled);
                need_save = true;
            }
            if (!persistent_bool.count(O("bBankAllBalls")))
                persistent_bool[O("bBankAllBalls")] = false;
            if (!persistent_bool.count(O("bEightBallBank")))
                persistent_bool[O("bEightBallBank")] = true;
            if (!persistent_bool.count(O("bSuperBreak")))
                persistent_bool[O("bSuperBreak")] = false;
            AutoPlay::bBankAllBalls = persistent_bool[O("bBankAllBalls")];
            AutoPlay::bEightBallBank = persistent_bool[O("bEightBallBank")];
            AutoPlay::bSuperBreak = persistent_bool[O("bSuperBreak")];

            Dummy(ImVec2(0, 10));
            bool eightBallBank = persistent_bool[O("bEightBallBank")];
            if (ToggleSwitch(L("Bank The Black Ball", "ﻞﺑﺩ ﺀﺍﺩﻮﺴﻟﺍ ﻩﺮﻜﻟﺍ ﻞﺧﺩﺍ"), &eightBallBank)) {
                persistent_bool[O("bEightBallBank")] = eightBallBank;
                AutoPlay::bEightBallBank = eightBallBank;
                need_save = true;
                AutoPlay::ClearState();
            }
            Dummy(ImVec2(0, 8));
            bool superBreak = persistent_bool[O("bSuperBreak")];
            if (ToggleSwitch(L("Super Break — target 3+ balls", "ﺮﺜﻛﺃ ﻭﺃ ﺕﺍﺮﻛ 3 :ﺔﻘﻣﺎﻌﻟﺍ ﺓﺮﺴﻜﻟﺍ"), &superBreak)) {
                persistent_bool[O("bSuperBreak")] = superBreak;
                AutoPlay::bSuperBreak = superBreak;
                need_save = true;
                AutoPlay::ClearState();
            }
            TextColored(GREY_GOLD_VEC4,
                L("Only activates on a full rack; the simulator searches for a 3+ pot.",
                  "ﻦﻜﻤﻣ ﺮﺜﻛﺃ ﻭﺃ ﺕﺍﺮﻛ 3 ﻝﺎﺧﺩﻹ ﺓﺮﺴﻜﻟﺍ ﻲﻓ ﺚﺤﺒﻳﻭ ،ﻞﻣﺎﻛ ﻑﺭ ﻊﻣ ﻂﻘﻓ ﻞﻤﻌﻳ"));
            // ═══════════════════════════════════════════════════════════

            // ═══════════════════════════════════════════════════════════
            // اختيار أسلوب اللعب: البشري هو الوضع الافتراضي والأكثر طبيعية.
            if (!persistent_int.count(O("iPlayStyle"))) {
                persistent_int[O("iPlayStyle")] = 0;
            }
            const int savedPlayStyle = persistent_int[O("iPlayStyle")];
            AutoPlay::playStyle = savedPlayStyle == 2
                ? AutoPlay::STYLE_NINE_BALL
                : (savedPlayStyle == 1 ? AutoPlay::STYLE_WILD : AutoPlay::STYLE_HUMAN);

            DrawLuxurySectionTitle(L("Play Style", "ﻲﺋﺎﻘﻠﺘﻟﺍ ﺐﻌﻠﻟﺍ ﻂﻤﻧ"));
            Dummy(ImVec2(0, 8));

            const float styleGap = 8.0f;
            const float styleWidth = std::max(1.0f,
                (GetContentRegionAvail().x - styleGap * 2.0f) / 3.0f);

            bool humanPressed = false;
            DrawModeButton(L("Human Play", "ﻱﺮﺸﺒﻟﺍ ﺐﻌﻠﻟﺍ"),
                           AutoPlay::playStyle == AutoPlay::STYLE_HUMAN, &humanPressed,
                           styleWidth);
            if (humanPressed) {
                persistent_int[O("iPlayStyle")] = 0;
                AutoPlay::playStyle = AutoPlay::STYLE_HUMAN;
                AutoPlay::ClearState();
                need_save = true;
            }

            SameLine(0.0f, styleGap);
            bool instantPressed = false;
            DrawModeButton(L("Instant Play", "ﻱﺭﻮﻔﻟﺍ ﺐﻌﻠﻟﺍ"),
                           AutoPlay::playStyle == AutoPlay::STYLE_WILD, &instantPressed,
                           styleWidth);
            if (instantPressed && AutoPlay::playStyle != AutoPlay::STYLE_WILD) {
                g_riskWarnOpen  = true;
                g_riskWarnType  = 0;
                g_riskWarnStart = std::chrono::steady_clock::now();
            }

            SameLine(0.0f, styleGap);
            bool nineBallPressed = false;
            DrawModeButton("9 Ball", AutoPlay::playStyle == AutoPlay::STYLE_NINE_BALL,
                           &nineBallPressed, styleWidth);
            if (nineBallPressed) {
                persistent_int[O("iPlayStyle")] = 2;
                AutoPlay::playStyle = AutoPlay::STYLE_NINE_BALL;
                AutoPlay::ClearState();
                need_save = true;
            }

            DrawPremiumHintCard(L("SMART PLAY", "ﻲﻛﺬﻟﺍ ﺐﻌﻠﻟﺍ"),
                L("Automatically aims and shoots for you", "ﻚﻨﻋ ﺔﺑﺎﻴﻧ ﺏﺮﻀﻟﺍﻭ ﺏﻮﻴﺼﺘﻟﺍ ﻲﺋﺎﻘﻠﺗ ﻞﻜﺸﺑ ﻲﻟﻮﺘﻳ"),
                10);

            break;
        }

        case 2: {   // Auto Queue
            DrawLuxurySectionTitle(L("AUTO-QUEUE STUDIO", "ﻲﺋﺎﻘﻠﺘﻟﺍ ﻝﻮﺧﺪﻟﺍ ﺔﺷﺭﻭ"));
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(L("Enable AutoQueue", "ﻲﺋﺎﻘﻠﺘﻟﺍ ﻝﻮﺧﺪﻟﺍ ﻞﻴﻌﻔﺗ"), &persistent_bool[O("bAutoQueue")]);

            // ═══════════════════════════════════════════════════════════
            // اختيار سرعة الدخول التلقائي - يتحكم فقط بوقت الانتظار
            // قبل تنفيذ الدخول، ولا يؤثر على باقي وظائف الدخول التلقائي.
            // ═══════════════════════════════════════════════════════════
            DrawLuxurySectionTitle(L("Entry Speed", "ﻝﻮﺧﺪﻟﺍ ﺔﻋﺮﺳ"));
            Dummy(ImVec2(0, 8));

            const float speedGap=10.0f;
            const float speedWidth=std::max(1.0f,(GetContentRegionAvail().x-speedGap*2.0f)/3.0f);
            bool fastPressed = false;
            DrawModeButton(L("Fast", "ﻊﻳﺮﺳ"),
                           persistent_int[O("iAutoQueue_Speed")] == 0, &fastPressed,speedWidth);
            if (fastPressed && persistent_int[O("iAutoQueue_Speed")] != 0) {
                g_riskWarnOpen  = true;
                g_riskWarnType  = 1;
                g_riskWarnStart = std::chrono::steady_clock::now();
            }

            SameLine(0.0f,speedGap);
            bool mediumPressed = false;
            DrawModeButton(L("Medium", "ﻂﺳﻮﺘﻣ"),
                           persistent_int[O("iAutoQueue_Speed")] == 1, &mediumPressed,speedWidth);
            if (mediumPressed) {
                persistent_int[O("iAutoQueue_Speed")] = 1;
                need_save = true;
            }

            SameLine(0.0f,speedGap);
            bool slowPressed = false;
            DrawModeButton(L("Slow", "ﺀﻲﻄﺑ"),
                           persistent_int[O("iAutoQueue_Speed")] == 2, &slowPressed,speedWidth);
            if (slowPressed) {
                persistent_int[O("iAutoQueue_Speed")] = 2;
                need_save = true;
            }
            DrawPremiumHintCard(L("ENTRY TIMING", "ﻝﻮﺧﺪﻟﺍ ﺖﻴﻗﻮﺗ"),
                L("Choose the delay before joining the next match", "ﺔﻴﻟﺎﺘﻟﺍ ﺓﺍﺭﺎﺒﻤﻠﻟ ﻝﻮﺧﺪﻟﺍ ﻞﺒﻗ ﺮﻴﺧﺄﺘﻟﺍ ﺩﺪﺣ"),
                7);

            break;
        }

        case 3: {   // Effects - image only reference layout
            DrawLuxurySectionTitle("EFFECTS");
            Dummy(ImVec2(0, 3));
            // البطاقات المصورة هي التحكم الوحيد؛ لا توجد عناوين أو كلمات على الخيارات.
            Dummy(ImVec2(0, 2));
            DrawLuxurySectionTitle(L("BALL TRAIL EFFECT", "ﺮﺜﺧﺃ ﺭﺎﺴﻣ ﺮﻴﺛﺄﺗ"));
            Dummy(ImVec2(0, 6));

            auto DrawImageGrid = [&](const char* id, int count, int& selected, int kind, float cardH) {
                const int cols = 3; const float gap = 10.0f;
                const float bw = (GetContentRegionAvail().x - gap * (cols - 1)) / (float)cols;
                PushID(id);
                for (int i = 0; i < count; ++i) {
                    if (i % cols) SameLine(0, gap);
                    ImVec2 mn = GetCursorScreenPos();
                    ImVec2 mx = ImVec2(mn.x + bw, mn.y + cardH);
                    ImDrawList* grid = GetWindowDrawList();
                    SetCursorScreenPos(mn);
                    PushID(i);
                    const bool pressed = InvisibleButton("##effect_card", ImVec2(bw, cardH));
                    const bool hovered = IsItemHovered();
                    if (pressed) { selected = i; need_save = true; }
                    PopID();
                    // بطاقة معاينة مرتفعة بظل خارجي وإطار معدني ناعم.
                    grid->AddRectFilled(ImVec2(mn.x,mn.y+4.0f),ImVec2(mx.x,mx.y+4.0f),IM_COL32(0,0,0,135),16.0f);
                    grid->AddRectFilled(mn,mx,IM_COL32(18,19,23,255),16.0f);
                    grid->AddRectFilled(ImVec2(mn.x+2,mn.y+2),ImVec2(mx.x-2,mn.y+7),IM_COL32(255,255,255,8),14.0f);
                    DrawEffectPreview(grid, mn, mx, kind, i, g_menu.animProgress);
                    if (selected == i) {
                        grid->AddRect(mn, mx, IM_COL32(246,248,251,255), 16.0f, 0, 2.4f);
                        grid->AddRect(ImVec2(mn.x+3,mn.y+3), ImVec2(mx.x-3,mx.y-3), IM_COL32(176,181,191,205), 13.0f, 0, 1.0f);
                        const ImVec2 badge(mx.x-13.0f,mn.y+13.0f);
                        grid->AddCircleFilled(badge,7.0f,IM_COL32(246,247,250,255),20);
                        grid->AddLine(ImVec2(badge.x-3.2f,badge.y),ImVec2(badge.x-0.5f,badge.y+2.4f),IM_COL32(27,29,33,255),1.5f);
                        grid->AddLine(ImVec2(badge.x-0.5f,badge.y+2.4f),ImVec2(badge.x+3.5f,badge.y-3.0f),IM_COL32(27,29,33,255),1.5f);
                    }else{
                        grid->AddRect(mn,mx,hovered?IM_COL32(165,169,179,255):IM_COL32(65,67,75,235),16.0f,0,hovered?1.8f:1.0f);
                        if(hovered) grid->AddRectFilled(mn,mx,IM_COL32(255,255,255,5),16.0f);
                    }
                }
                PopID();
                Dummy(ImVec2(0, 8));
            };

            int& trailMode = persistent_int[O("iTrailStyle")];
            if (trailMode < 0 || trailMode > 13) trailMode = 12;
            DrawImageGrid("trail_images", 14, trailMode, 0, 96.0f);
            DrawLuxurySectionTitle(L("BALL IMPACT EFFECT", "ﺕﺍﺮﻜﻟﺍ ﻡﺍﺪﻄﺻﺍ ﺮﻴﺛﺄﺗ"));
            Dummy(ImVec2(0, 6));
            persistent_bool[O("bNeonTrails")] = trailMode != 0;

            int& impactMode = persistent_int[O("iImpactStyle")];
            if (impactMode < 0 || impactMode > 7) impactMode = 1;
            DrawImageGrid("impact_images", 8, impactMode, 1, 122.0f);
            DrawLuxurySectionTitle(L("CUSHION IMPACT EFFECT", "ﺔﻓﺎﺤﻟﺎﺑ ﻡﺍﺪﻄﺻﻻﺍ ﺮﻴﺛﺄﺗ"));
            Dummy(ImVec2(0, 6));

            int& cushionMode = persistent_int[O("iCushionStyle")];
            if (cushionMode < 0 || cushionMode > 7) cushionMode = 5;
            DrawImageGrid("cushion_images", 8, cushionMode, 2, 122.0f);
            DrawLuxurySectionTitle(L("POCKET EFFECT", "ﺐﻴﺠﻟﺍ ﺮﻴﺛﺄﺗ"));
            Dummy(ImVec2(0, 6));
            persistent_bool[O("bReboundBalance")] = cushionMode != 0;

            int& pocketMode = persistent_int[O("iPocketStyle")];
            if (pocketMode < 0 || pocketMode > 5) pocketMode = 2;
            DrawImageGrid("pocket_images", 6, pocketMode, 3, 122.0f);
            persistent_bool[O("bPocketPulse")] = pocketMode != 0;
            break;
        }

        case 4: {   // Account / الحساب
            auto DrawSectionHeader = [&](const char* title) {
                DrawLuxurySectionTitle(title);
            };

            auto DrawInfoRow = [&](const char* key, const char* val) {
                const ImVec2 p=GetCursorScreenPos();
                const float w=GetContentRegionAvail().x;
                const float h=ImMax(49.0f,GetFontSize()+22.0f);
                const ImVec2 q(p.x+w,p.y+h);
                ImDrawList* rowDraw=GetWindowDrawList();
                rowDraw->AddRectFilled(ImVec2(p.x,p.y+3.0f),ImVec2(q.x,q.y+3.0f),IM_COL32(0,0,0,92),14.0f);
                rowDraw->AddRectFilled(p,q,IM_COL32(22,23,28,255),14.0f);
                rowDraw->AddRect(p,q,IM_COL32(66,69,78,255),14.0f,0,1.2f);
                rowDraw->AddLine(ImVec2(p.x+12.0f,p.y+1.0f),ImVec2(q.x-12.0f,p.y+1.0f),IM_COL32(105,108,118,95),1.0f);
                const auto langIt=persistent_int.find(O("iLang"));
                const bool rtl=langIt!=persistent_int.end()&&langIt->second==1;
                ImFont* rowFont=GetFont();
                const float rowFs=GetFontSize()*0.96f;
                const float labelMax=w*0.36f,valueMax=w*0.56f;
                const ImVec2 keySize=rowFont->CalcTextSizeA(rowFs,labelMax,labelMax,key);
                const ImVec2 valSize=rowFont->CalcTextSizeA(rowFs,valueMax,valueMax,val);
                const float keyX=rtl?q.x-14.0f-keySize.x:p.x+14.0f;
                const float valX=rtl?p.x+14.0f:q.x-14.0f-valSize.x;
                const float textY=p.y+(h-rowFs)*0.5f;
                rowDraw->PushClipRect(p,q,true);
                rowDraw->AddText(rowFont,rowFs,ImVec2(keyX,textY),IM_COL32(146,150,159,255),key);
                rowDraw->AddText(rowFont,rowFs,ImVec2(valX,textY),IM_COL32(233,235,239,255),val);
                rowDraw->PopClipRect();
                Dummy(ImVec2(w,h+6.0f));
            };

            DrawSectionHeader(L("Game information", "ﺔﺒﻌﻠﻟﺍ ﺕﺎﻣﻮﻠﻌﻣ"));
            {
                const float infoScale = winW / 1460.0f;
                const float infoW = GetContentRegionAvail().x;
                const float appCardH = 112.0f * infoScale;
                const ImVec2 appMin = GetCursorScreenPos();
                const ImVec2 appMax(appMin.x + infoW, appMin.y + appCardH);
                ImDrawList* infoDraw = GetWindowDrawList();
                infoDraw->AddRectFilled(ImVec2(appMin.x,appMin.y+4.0f),ImVec2(appMax.x,appMax.y+4.0f),IM_COL32(0,0,0,105),16.0f*infoScale);
                infoDraw->AddRectFilled(appMin, appMax, IM_COL32(22,23,28,255), 16.0f*infoScale);
                infoDraw->AddRect(appMin, appMax, IM_COL32(67,70,79,255), 16.0f*infoScale, 0, 1.5f*infoScale);
                const float iconSize = 84.0f * infoScale;
                const ImVec2 iconMin(appMin.x+13.0f*infoScale, appMin.y+(appCardH-iconSize)*0.5f);
                const ImVec2 iconMax(iconMin.x+iconSize, iconMin.y+iconSize);
                const GLuint infoIcon = Qp8BallPoolIconTexture();
                if (infoIcon) infoDraw->AddImageRounded((ImTextureID)(intptr_t)infoIcon,iconMin,iconMax,ImVec2(0,0),ImVec2(1,1),IM_COL32_WHITE,12.0f*infoScale);
                ImFont* infoFont = GetFont();
                const float titleFs = 23.0f * infoScale;
                const float subFs = 15.0f * infoScale;
                const float textX = iconMax.x + 15.0f*infoScale;
                const float titleY = appMin.y + 27.0f*infoScale;
                infoDraw->AddText(infoFont,titleFs,ImVec2(textX,titleY),IM_COL32(237,239,243,255),"8 BALL POOL");
                infoDraw->AddText(infoFont,subFs,ImVec2(textX,titleY+28.0f*infoScale),IM_COL32(145,148,156,255),"com.eightballpool.bp");
                Dummy(ImVec2(infoW,appCardH));
                Dummy(ImVec2(0,8.0f*infoScale));

                char expiryText[64];
                snprintf(expiryText,sizeof(expiryText),"%s",L("Not provided","ﺮﻓﻮﺘﻣ ﺮﻴﻏ"));
                const long long expiry=g_ExpiryTime.load();
                if(expiry>0){
                    const time_t expiryTime=(time_t)expiry;
                    struct tm expiryTm{};
                    if(localtime_r(&expiryTime,&expiryTm)) strftime(expiryText,sizeof(expiryText),"%Y-%m-%d %H:%M:%S",&expiryTm);
                }
                const float rowH=52.0f*infoScale;
                const float detailsH=rowH*2.0f;
                const ImVec2 detailsMin=GetCursorScreenPos();
                const ImVec2 detailsMax(detailsMin.x+infoW,detailsMin.y+detailsH);
                infoDraw->AddRectFilled(detailsMin,detailsMax,IM_COL32(22,23,27,255),12.0f*infoScale);
                infoDraw->AddRect(detailsMin,detailsMax,IM_COL32(49,51,58,255),12.0f*infoScale,0,1.4f*infoScale);
                infoDraw->AddLine(ImVec2(detailsMin.x+14.0f*infoScale,detailsMin.y+rowH),ImVec2(detailsMax.x-14.0f*infoScale,detailsMin.y+rowH),IM_COL32(48,50,56,255),1.0f*infoScale);
                const char* infoLabels[2]={L("Seller","ﺮﺟﺎﺘﻟﺍ"),L("Expiry Date","ﺀﺎﻬﺘﻧﻻﺍ ﺦﻳﺭﺎﺗ")};
                const char* infoValues[2]={"VANTHOR",expiryText};
                const float infoFs=16.0f*infoScale;
                for(int i=0;i<2;++i){
                    const float rowY=detailsMin.y+i*rowH;
                    infoDraw->AddText(infoFont,infoFs,ImVec2(detailsMin.x+17.0f*infoScale,rowY+(rowH-19.0f*infoScale)*0.5f),IM_COL32(151,154,162,255),infoLabels[i]);
                    const ImVec2 valueSize=infoFont->CalcTextSizeA(infoFs,infoW*0.65f,infoW*0.65f,infoValues[i]);
                    infoDraw->AddText(infoFont,infoFs,ImVec2(detailsMax.x-17.0f*infoScale-valueSize.x,rowY+(rowH-valueSize.y)*0.5f),IM_COL32(237,239,243,255),infoValues[i]);
                }
                Dummy(ImVec2(infoW,detailsH));
                Dummy(ImVec2(0,14.0f*infoScale));
            }
            DrawSectionHeader(L("System Status", "ﻡﺎﻀﻨﻟﺍ ﺔﻟﺎﺣ"));
                static char s_manufacturer[PROP_VALUE_MAX] = {};
                static char s_model[PROP_VALUE_MAX] = {};
                static char s_abi[PROP_VALUE_MAX] = {};
                static char s_android[PROP_VALUE_MAX] = {};
                static bool s_props_loaded = false;

                if (!s_props_loaded) {
                    __system_property_get("ro.product.manufacturer", s_manufacturer);
                    __system_property_get("ro.product.model",        s_model);
                    __system_property_get("ro.product.cpu.abi",      s_abi);
                    __system_property_get("ro.build.version.release", s_android);
                    s_props_loaded = true;
                }

                DrawInfoRow(L("Manufacturer: ", "ﺔﻛﺮﺸﻟﺍ: "), s_manufacturer);
                DrawInfoRow(L("Model: ", "ﺯﺍﺮﻄﻟﺍ: "),        s_model);
                DrawInfoRow(L("ABI: ", "ﻡﺎﻀﻨﻟﺍ ﻉﻮﻧ: "),          s_abi);
                DrawInfoRow(L("Android: ", " ﺪﻳﻭﺭﺪﻧﺍ: "),      s_android);
                DrawInfoRow(L("Key: ", "ﻞﻴﻌﻔﺘﻟﺍ ﺡﺎﺘﻔﻣ: "),          persistent_string["key"].c_str());
            DrawSectionHeader(L("Account", " ﺏﺎﺴﺤﻟﺍ"));
            // اختيار اللغة يظهر في نهاية تبويب الحساب فقط.
            {
                int& lang = persistent_int[O("iLang")];
                if (lang < 0 || lang > 1) lang = 0;
                static const char* langLabels[2] = { "English", "ﺔﻐﻠﻟﺍ" };
                const float gap = 10.0f;
                const float bw = (GetContentRegionAvail().x - gap) * 0.5f;
                DrawSectionHeader(L("Language", "ﺔﻐﻠﻟﺍ"));
                PushStyleVar(ImGuiStyleVar_FrameRounding, 12.0f);
                for (int i = 0; i < 2; ++i) {
                    if (i > 0) SameLine(0, gap);
                    const bool selected = (lang == i);
                    PushStyleColor(ImGuiCol_Button, selected ? ImVec4(0.94f,0.95f,0.97f,1.0f) : ImVec4(0.13f, 0.13f, 0.155f, 1.0f));
                    PushStyleColor(ImGuiCol_ButtonHovered, selected ? ImVec4(0.96f, 0.97f, 1.0f, 1.0f) : ImVec4(0.21f, 0.21f, 0.245f, 1.0f));
                    PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.78f,0.80f,0.84f,1.0f));
                    PushStyleColor(ImGuiCol_Text, selected ? ImVec4(0,0,0,1) : ImVec4(0.72f, 0.73f, 0.77f, 1.0f));
                    const ImU32 languageIconTint = selected ? IM_COL32(24,24,28,255) : IM_COL32(226,229,238,255);
                    if (QpIconButton(langLabels[i], QP_UI_ICON_LANGUAGE_GLOBE, ImVec2(bw, 64.0f), languageIconTint)) { lang = i; need_save = true; }
                    PopStyleColor(4);
                }
                PopStyleVar();
            }
            DrawPremiumHintCard(L("SYSTEM SERVICES", "ﺔﻤﻈﻧﻷﺍ ﺕﺎﻣﺪﺧ"),
                L("Maintenance, updates and notifications", "ﺕﺎﻬﻴﺒﻨﺘﻟﺍﻭ ﺕﺎﺜﻳﺪﺤﺘﻟﺍﻭ ﺔﻧﺎﻴﺼﻟﺍ"),
                16);
            PushStyleVar(ImGuiStyleVar_FrameRounding, 13.0f);
            PushStyleColor(ImGuiCol_Button, ImVec4(0.88f,0.89f,0.92f,1.0f));
            PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.98f,0.98f,1.0f,1.0f));
            PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.72f,0.74f,0.78f,1.0f));
            PushStyleColor(ImGuiCol_Text, ImVec4(0.04f,0.04f,0.05f,1.0f));
            if (QpIconButton(L("OPEN SYSTEM CENTER", "ﺔﻤﻈﻧﻷﺍ ﺰﻛﺮﻣ ﺢﺘﻓ"), QP_UI_ICON_MENU_LIST, ImVec2(GetContentRegionAvail().x, 66.0f), IM_COL32(24,24,28,255))) g_menu.currentTab = 5;
            PopStyleColor(4);
            PopStyleVar();
            break;
        }
        case 6: { // VANTHOR Cue Skins
            int& selectedSkin=persistent_int[O("iCueSkin")];
            if(selectedSkin<0||selectedSkin>10)selectedSkin=0;
            const char* names[11]={
                L("ORIGINAL CUE","ﺔﻴﻠﺻﻷﺍ ﺎﺼﻌﻟﺍ"),"ARCHANGEL","ARCHON","VALKYRIE","FIRESTORM","ATLANTIS","CRYSTAL BLADE","EXCALIBUR","KRAKEN","MECHATRONIC","PHOENIX"
            };
            const char* details[11]={
                L("Keep the game's cue","ﺔﺒﻌﻠﻟﺍ ﺎﺼﻋ ﻰﻠﻋ ﻆﻓﺎﺣ"),
                "Celestial wings · radiant core","Blue sigil · royal steel","Violet wings · arcane crystal","Inferno edge · blazing core","Ocean relic · luminous orb","Frozen crystal · ice facets","Golden blade · royal guard","Void serpent · purple pulse","Cyber alloy · neon reactor","Phoenix flame · reborn edge"
            };
            DrawLuxurySectionTitle(L("VANTHOR CUE COLLECTION","VANTHOR ﺎﺼﻋ ﺕﺎﻨﻜﺳ"));
            TextDisabled("%s",L("Choose a finish","ًﺎﻤﻴﻤﺼﺗ ﺮﺘﺧﺍ"));
            TextWrapped("%s",L("Ten legendary high-detail cue skins. The full cue follows the power stroke while the game physics stay original.","ﺔﻴﻠﺻﻷﺍ ﺔﻛﺮﺤﻟﺍﻭ ﺏﻮﻴﺠﻟﺍﻭ ﺓﺮﻜﻟﺍ ﻰﻠﻋ ﻆﻓﺎﺤﺗﻭ ﺔﻴﻟﺎﻄﺳﺃ ﺔﻴﻟﺎﻌﻟﺍ ﺔﻗﺪﻟﺍ ﺕﺍﺰﻛﺎﺑ ﺮﺸﻋ"));
            Dummy(ImVec2(0,6));
            ImDrawList* cueDraw=GetWindowDrawList();
            const float gapX=14.0f,gapY=12.0f;
            const float cardW=(GetContentRegionAvail().x-gapX)*0.5f,cardH=148.0f;
            const GLuint brandLogo=CueSkinLogoTexture();
            for(int i=0;i<11;++i){
                if(i%2)SameLine(0,gapX);
                const ImVec2 p=GetCursorScreenPos(),cardMax(p.x+cardW,p.y+cardH);
                const bool selected=selectedSkin==i;
                const ImU32 accent=i?CueSkinAccent(i):IM_COL32(211,214,221,255);
                PushID(i);
                const bool clicked=InvisibleButton("##cue_skin",ImVec2(cardW,cardH));
                const bool hovered=IsItemHovered();
                cueDraw->AddRectFilled(ImVec2(p.x,p.y+4.0f),ImVec2(cardMax.x,cardMax.y+4.0f),IM_COL32(0,0,0,135),16.0f);
                cueDraw->AddRectFilled(p,cardMax,selected?IM_COL32(26,27,32,255):IM_COL32(17,18,22,255),16.0f);
                cueDraw->AddRect(p,cardMax,selected?IM_COL32(246,247,250,255):(hovered?IM_COL32(137,141,151,255):IM_COL32(61,63,71,255)),16.0f,0,selected?2.3f:1.1f);
                cueDraw->AddLine(ImVec2(p.x+15.0f,p.y+2.0f),ImVec2(cardMax.x-15.0f,p.y+2.0f),IM_COL32(116,119,128,95),1.0f);
                const ImVec2 shaftA(p.x+18.0f,p.y+49.0f),shaftB(p.x+cardW-18.0f,p.y+49.0f);
                if(i==0){
                    cueDraw->AddLine(shaftA,shaftB,IM_COL32(24,25,28,255),7.0f);
                    cueDraw->AddLine(ImVec2(shaftA.x,shaftA.y-1.0f),ImVec2(shaftB.x,shaftB.y-1.0f),IM_COL32(210,211,215,220),1.2f);
                    cueDraw->AddCircleFilled(shaftA,4.0f,IM_COL32(168,168,174,255),16);
                }else DrawLegendaryCuePreview(cueDraw,shaftA,shaftB,i);
                cueDraw->AddText(GetFont(),GetFontSize()*0.82f,ImVec2(p.x+14.0f,p.y+89.0f),selected?IM_COL32(247,248,250,255):IM_COL32(212,214,220,255),names[i]);
                cueDraw->AddText(GetFont(),GetFontSize()*0.66f,ImVec2(p.x+14.0f,p.y+119.0f),IM_COL32(158,161,170,255),details[i]);
                if(brandLogo){
                    const float logoSize=19.0f;
                    cueDraw->AddCircleFilled(ImVec2(cardMax.x-18.0f,p.y+17.0f),12.0f,accent,20);
                    cueDraw->AddImage((ImTextureID)(intptr_t)brandLogo,ImVec2(cardMax.x-18.0f-logoSize*.5f,p.y+17.0f-logoSize*.5f),ImVec2(cardMax.x-18.0f+logoSize*.5f,p.y+17.0f+logoSize*.5f),ImVec2(0,0),ImVec2(1,1),IM_COL32(255,255,255,235));
                }
                if(selected){
                    cueDraw->AddCircleFilled(ImVec2(cardMax.x-15.0f,cardMax.y-14.0f),5.0f,IM_COL32(244,246,249,255),16);
                    cueDraw->AddCircleFilled(ImVec2(cardMax.x-15.0f,cardMax.y-14.0f),2.2f,IM_COL32(28,30,34,255),12);
                }
                if(clicked&&selectedSkin!=i){selectedSkin=i;need_save=true;}
                PopID();
            }
            Dummy(ImVec2(0,gapY));
            TextDisabled("%s",L("Full-cue skin follows the shaft naturally during the power stroke.","ﺓﻮﻘﻟﺍ ﺪﺷ ﺀﺎﻨﺛﺃ ﻲﻌﻴﺒﻄﺑ ﻙﺮﺤﺘﻳ ﻞﻣﺎﻜﻟﺍ ﺎﺼﻌﻟﺍ ﻢﻴﻤﺼﺗ"));
            break;
        }
        case 5: { // شاشات النظام كاملة المساحة، بياناتها من لوحة التحكم
            int& systemPage = g_qpSystemPage; // 0=الإشعارات، 1=التحديث، 2=التنبيه المهم
            const QpRemotePanelSnapshot remote = QpGetRemotePanelSnapshot();
            const ImVec2 origin = GetCursorScreenPos();
            const ImVec2 avail = GetContentRegionAvail();
            const float W = avail.x, H = avail.y;
            const float refW = (systemPage == 1) ? 991.0f : ((systemPage == 0) ? 990.0f : 992.0f);
            const float refH = (systemPage == 1) ? 550.0f : ((systemPage == 0) ? 643.0f : 628.0f);
            const float scale = ImMin(W / refW, H / refH);
            const float offX = (W - refW*scale)*0.5f;
            const float offY = (H - refH*scale)*0.5f;
            ImDrawList* sdl = GetWindowDrawList();
            ImFont* font = GetFont();
            const float baseFont = GetFontSize();
            const float alpha = GetStyle().Alpha;
            auto P = [&](float x, float y) { return ImVec2(origin.x+offX+x*scale, origin.y+offY+y*scale); };
            auto MakeRect = [&](float x, float y, float w, float h) { return ImRect(P(x,y), P(x+w,y+h)); };
            auto TextAt = [&](float x, float y, const char* text, float sz, ImU32 color, float maxWidth=900.0f) {
                sdl->AddText(font, sz*scale, P(x,y), AlphaMul(color,alpha), text, nullptr, maxWidth*scale);
            };
            auto TextRight = [&](float right, float y, const char* text, float sz, ImU32 color, float maxWidth=800.0f) {
                const ImVec2 m=font->CalcTextSizeA(sz*scale, maxWidth*scale, maxWidth*scale, text);
                TextAt(right-m.x/scale,y,text,sz,color,maxWidth);
            };
            auto Hit = [&](const char* id, float x, float y, float w, float h) {
                SetCursorScreenPos(P(x,y));
                return InvisibleButton(id, ImVec2(w*scale,h*scale));
            };
            auto DrawIconTile = [&](float x, float y, float size, int icon, bool white) {
                const ImRect r=MakeRect(x,y,size,size);
                sdl->AddRectFilled(ImVec2(r.Min.x,r.Min.y+4.0f*scale),ImVec2(r.Max.x,r.Max.y+4.0f*scale),AlphaMul(IM_COL32(0,0,0,115),alpha),19.0f*scale);
                sdl->AddRectFilled(r.Min,r.Max,AlphaMul(white?IM_COL32(246,247,249,255):IM_COL32(8,8,10,255),alpha),19.0f*scale);
                sdl->AddRect(r.Min,r.Max,AlphaMul(white?IM_COL32(255,255,255,255):IM_COL32(74,76,84,255),alpha),19.0f*scale,0,1.3f*scale);
                QpDrawUiIcon(sdl,icon,ImVec2((r.Min.x+r.Max.x)*0.5f,(r.Min.y+r.Max.y)*0.5f),size*0.48f*scale,
                    AlphaMul(white?IM_COL32(12,12,14,255):IM_COL32(232,233,237,255),alpha));
            };
            auto DrawButton = [&](const char* id,float x,float y,float w,float h,const char* label,int icon,bool white,bool enabled,int iconSide) {
                const ImRect r=MakeRect(x,y,w,h);
                const bool clicked=Hit(id,x,y,w,h);
                const bool hovered=IsItemHovered();
                const ImU32 fill=white?IM_COL32(246,247,249,255):IM_COL32(24,24,26,255);
                const ImU32 edge=white?IM_COL32(246,247,249,255):IM_COL32(57,57,61,255);
                sdl->AddRectFilled(ImVec2(r.Min.x,r.Min.y+4.0f*scale),ImVec2(r.Max.x,r.Max.y+4.0f*scale),AlphaMul(IM_COL32(0,0,0,125),alpha*(enabled?1.0f:0.42f)),h*0.40f*scale);
                sdl->AddRectFilled(r.Min,r.Max,AlphaMul(fill,alpha*(enabled?1.0f:0.42f)),h*0.40f*scale);
                sdl->AddRect(r.Min,r.Max,AlphaMul(edge,alpha*(enabled?1.0f:0.4f)),h*0.40f*scale,0,1.25f*scale);
                sdl->AddLine(ImVec2(r.Min.x+13.0f*scale,r.Min.y+2.0f*scale),ImVec2(r.Max.x-13.0f*scale,r.Min.y+2.0f*scale),AlphaMul(IM_COL32(255,255,255,36),alpha),1.0f*scale);
                if(hovered&&enabled) sdl->AddRectFilled(r.Min,r.Max,IM_COL32(255,255,255,10),h*0.40f*scale);
                const ImVec2 iconCenter((r.Min.x+r.Max.x)*0.5f+iconSide*80.0f*scale,(r.Min.y+r.Max.y)*0.5f);
                const ImU32 iconColor=AlphaMul(white?IM_COL32(14,14,16,255):IM_COL32(221,222,226,255),alpha*(enabled?1.0f:0.5f));
                if(icon>=0) QpDrawUiIcon(sdl,icon,iconCenter,25.0f*scale,iconColor);
                else if(icon==-2) {
                    const ImVec2 a(iconCenter.x-9.0f*scale,iconCenter.y-2.0f*scale),b(iconCenter.x+9.0f*scale,iconCenter.y+12.0f*scale);
                    sdl->AddRect(a,b,iconColor,2.0f*scale,0,1.8f*scale);
                    sdl->AddLine(ImVec2(iconCenter.x-6.0f*scale,iconCenter.y-2.0f*scale),ImVec2(iconCenter.x-6.0f*scale,iconCenter.y-9.0f*scale),iconColor,1.8f*scale);
                    sdl->AddLine(ImVec2(iconCenter.x+6.0f*scale,iconCenter.y-2.0f*scale),ImVec2(iconCenter.x+6.0f*scale,iconCenter.y-9.0f*scale),iconColor,1.8f*scale);
                    sdl->AddLine(ImVec2(iconCenter.x-6.0f*scale,iconCenter.y-9.0f*scale),ImVec2(iconCenter.x+6.0f*scale,iconCenter.y-9.0f*scale),iconColor,1.8f*scale);
                }
                const float sz=baseFont*1.02f;
                const ImVec2 ts=font->CalcTextSizeA(sz*scale,w*scale,w*scale,label);
                const float textCenter=(r.Min.x+r.Max.x)*0.5f-(iconSide!=0?iconSide*25.0f*scale:0.0f);
                sdl->AddText(font,sz*scale,ImVec2(textCenter-ts.x*0.5f,(r.Min.y+r.Max.y-ts.y)*0.5f),
                    AlphaMul(white?IM_COL32(12,12,14,255):IM_COL32(222,222,225,255),alpha*(enabled?1.0f:0.45f)),label);
                return clicked&&enabled;
            };
            auto DrawBadge = [&](float x,float y,const char* text,bool green) {
                const float fs=baseFont*0.9f;
                const ImVec2 ts=font->CalcTextSizeA(fs*scale,130.0f*scale,130.0f*scale,text);
                const float w=ts.x/scale+37.0f;
                const ImRect r=MakeRect(x,y,w,46.0f);
                sdl->AddRect(r.Min,r.Max,AlphaMul(IM_COL32(77,77,81,255),alpha),24.0f*scale,0,1.0f*scale);
                sdl->AddCircleFilled(P(x+16.0f,y+23.0f),4.0f*scale,AlphaMul(green?IM_COL32(52,207,143,255):IM_COL32(250,185,54,255),alpha),20);
                TextAt(x+27.0f,y+12.0f,text,fs,IM_COL32(221,221,224,255),100.0f);
            };

            if(systemPage==0) {
                TextAt(59,37,L("Notifications","ﺕﺍﺭﺎﻌﺷﻹﺍ"),baseFont*0.9f,IM_COL32(169,169,173,255),180.0f);
                TextRight(935,38,"N O T I F I C A T I O N S",baseFont*0.92f,IM_COL32(160,160,165,255),420.0f);
                if(Hit(O("##statusBack"),42,24,155,43)) g_menu.currentTab=4;
                if(Hit(O("##statusUpdateScreen"),698,24,254,44)) systemPage=1;

                const bool maintenanceOn = remote.available && remote.maintenance;
                const std::string maintenanceTitle = !remote.maintenanceTitle.empty() ? remote.maintenanceTitle : L("No active maintenance","ﻻ ﺗﻮﺟﺪ ﺔﻧﺎﻴﺻ ﺔﻴﻟﺎﺣ");
                const std::string maintenanceDetail = !remote.maintenanceMessage.empty() ? remote.maintenanceMessage :
                    (maintenanceOn ? L("Service temporarily unavailable","ﺎًﺘﻗﺆﻣ ﺔﻣﺪﺨﻟﺍ ﻒﻗﻮﺘﻣ") : L("Service is operating normally","ﻲﻌﻴﺒﻃ ﻞﻜﺸﺑ ﻞﻤﻌﻳ ﻡﺎﻈﻨﻟﺍ"));
                std::string progressLabel = std::to_string(remote.maintenanceProgress) + "%";
                if (remote.maintenanceEtaMinutes >= 0) progressLabel += " · " + std::to_string(remote.maintenanceEtaMinutes) + " min";
                else progressLabel += " · " + std::string(L("in progress","ﻱﺭﺎﺟ"));

                auto StatusCard=[&](float y,float h,const char* title,const char* detail,const char* badge,int icon,const char* cardId,bool active,bool green,bool hasProgress,float percent,int noticeIndex) {
                    const float x=33.0f,w=924.0f;
                    const ImRect card=MakeRect(x,y,w,h);
                    const bool clicked=Hit(cardId,x,y,w,h);
                    sdl->AddRectFilled(ImVec2(card.Min.x,card.Min.y+5.0f*scale),ImVec2(card.Max.x,card.Max.y+5.0f*scale),AlphaMul(IM_COL32(0,0,0,120),alpha),29.0f*scale);
                    sdl->AddRectFilled(card.Min,card.Max,AlphaMul(IM_COL32(22,23,27,255),alpha),29.0f*scale);
                    sdl->AddRect(card.Min,card.Max,AlphaMul(active?IM_COL32(236,238,243,255):IM_COL32(64,66,74,255),alpha),29.0f*scale,0,active?2.0f*scale:1.1f*scale);
                    if(active) sdl->AddRect(ImVec2(card.Min.x+4.0f*scale,card.Min.y+4.0f*scale),ImVec2(card.Max.x-4.0f*scale,card.Max.y-4.0f*scale),AlphaMul(IM_COL32(161,165,176,110),alpha),25.0f*scale,0,0.8f*scale);
                    const float tile=72.0f, ix=x+w-99.0f, iy=y+(hasProgress?27.0f:(h-tile)*0.5f);
                    DrawIconTile(ix,iy,tile,icon,active);
                    TextRight(ix-22.0f,y+25.0f,title,baseFont*1.12f,IM_COL32(229,229,232,255),490.0f);
                    TextRight(ix-22.0f,y+65.0f,detail,baseFont*0.92f,IM_COL32(145,145,150,255),520.0f);
                    DrawBadge(x+27.0f,y+(hasProgress?39.0f:(h-46.0f)*0.5f),badge,green);
                    if(hasProgress) {
                        TextAt(x+28.0f,y+h-42.0f,progressLabel.c_str(),baseFont*0.9f,IM_COL32(159,159,163,255),245.0f);
                        const float bx=x+270.0f, by=y+h-40.0f, bw=w-297.0f;
                        sdl->AddRectFilled(P(bx,by),P(bx+bw,by+11.0f),IM_COL32(52,52,55,255),6.0f*scale);
                        const float clamped=std::max(0.0f,std::min(1.0f,percent));
                        if(clamped>0.0f) sdl->AddRectFilled(P(bx+bw*(1.0f-clamped),by),P(bx+bw,by+11.0f),IM_COL32(246,246,248,255),6.0f*scale);
                    }
                    if(active&&clicked) { g_qpSelectedNotice=noticeIndex; systemPage=2; }
                };

                const char* maintenanceBadge = maintenanceOn ? L("NOW","ﻥﻵﺍ") : L("ONLINE","ﻞﻤﻌﻳ");
                StatusCard(83,174,maintenanceTitle.c_str(),maintenanceDetail.c_str(),maintenanceBadge,QP_UI_ICON_MAINTENANCE_WRENCH,
                    O("##activeNotice"),maintenanceOn,!maintenanceOn,maintenanceOn,remote.maintenanceProgress/100.0f,-2);

                const bool hasNotification0 = remote.available && !remote.notifications.empty();
                const bool hasNotification1 = remote.available && remote.notifications.size()>1;
                std::string secondTitle, secondDetail, thirdTitle, thirdDetail;
                if(hasNotification0) {
                    secondTitle=remote.notifications[0].title;
                    secondDetail=remote.notifications[0].body;
                } else if(remote.maintenanceScheduled) {
                    secondTitle=L("Scheduled maintenance","ﺔﻟﻭﺪﺠﻣ ﺔﻧﺎﻴﺻ");
                    secondDetail=remote.maintenanceStartsAt;
                } else {
                    secondTitle=L("No new notifications","ﺓﺪﻳﺪﺟ ﺕﺍﺭﺎﻌﺷﺇ ﺪﺟﻮﺗ ﻻ");
                    secondDetail=L("Refresh to check the panel","ﺔﺣﻮﻠﻟﺍ ﻦﻣ ﻖﻘﺤﺘﻠﻟ ﺚﻳﺪﺤﺘﻟﺍ ﻂﻐﺿﺍ");
                }
                if(hasNotification1) {
                    thirdTitle=remote.notifications[1].title;
                    thirdDetail=remote.notifications[1].body;
                } else if(!remote.notice.empty()) {
                    thirdTitle=remote.noticeTitle.empty()?std::string(L("Important notice","ﻢﻬﻣ ﻪﻴﺒﻨﺗ")):remote.noticeTitle;
                    thirdDetail=remote.notice;
                } else {
                    thirdTitle=remote.maintenanceScheduled?std::string(L("Scheduled maintenance","ﺔﻟﻭﺪﺠﻣ ﺔﻧﺎﻴﺻ")):std::string(L("Service status","ﺔﻣﺪﺨﻟﺍ ﺔﻟﺎﺣ"));
                    thirdDetail=remote.maintenanceScheduled?remote.maintenanceStartsAt:std::string(L("No current notices","ﺔﻴﻟﺎﺣ ﺕﺍﺭﺎﻌﺷﺇ ﺪﺟﻮﺗ ﻻ"));
                }
                const bool secondIsMessage=hasNotification0;
                const bool thirdIsMessage=hasNotification1||!remote.notice.empty();
                StatusCard(271,120,secondTitle.c_str(),secondDetail.c_str(),hasNotification0?L("NEW","ﺪﻳﺪﺟ"):L("STATUS","ﺔﻟﺎﺣ"),
                    hasNotification0?QP_UI_ICON_NOTIFICATION_BELL:QP_UI_ICON_SCHEDULED_CALENDAR,O("##scheduledStatus"),secondIsMessage||remote.maintenanceScheduled,true,false,0.0f,hasNotification0?0:(remote.maintenanceScheduled?-4:-1));
                StatusCard(405,120,thirdTitle.c_str(),thirdDetail.c_str(),thirdIsMessage?L("NOTICE","ﻪﻴﺒﻨﺗ"):L("INFO","ﺕﺎﻣﻮﻠﻌﻣ"),
                    thirdIsMessage?QP_UI_ICON_NOTICE_MEGAPHONE:QP_UI_ICON_COMPLETED_CHECK,O("##completedStatus"),thirdIsMessage,thirdIsMessage,false,0.0f,hasNotification1?1:-1);
                if(DrawButton(O("##updatesChannel"),33,542,456,72,L("Updates channel","ﺕﺎﺜﻳﺪﺤﺘﻟﺍ ﺓﺎﻨﻗ"),QP_UI_ICON_UPDATES_CHANNEL,false,true,1)) QpRequestSystemPanelAction(QP_SYSTEM_ACTION_OPEN_UPDATES_CHANNEL);
                if(DrawButton(O("##refreshStatus"),503,542,454,72,L("Refresh status","ﺔﻟﺎﺤﻟﺍ ﺚﻳﺪﺤﺗ"),QP_UI_ICON_REFRESH_STATUS,true,true,1)) QpRequestSystemPanelAction(QP_SYSTEM_ACTION_REFRESH_STATUS);
            } else if(systemPage==1) {
                // لوحة التحديث مقسومة رأسيًا تمامًا مثل الصورة ذات القسمين.
                const ImVec2 dividerA=P(610,6), dividerB=P(610,544);
                sdl->AddLine(dividerA,dividerB,IM_COL32(57,57,60,255),1.0f*scale);
                TextAt(207,50,L("WHAT'S NEW · New in the update","ﺚﻳﺪﺤﺘﻟﺍ ﻲﻓ ﺪﻳﺪﺠﻟﺍ · WHAT'S NEW"),baseFont*0.92f,IM_COL32(142,142,147,255),400.0f);
                if(Hit(O("##updateBack"),48,25,520,44)) systemPage=0;
                const float rowX=53.0f,rowW=514.0f,rowH=64.0f;
                auto UpdateRow=[&](float y,const char* label,int icon) {
                    const ImRect r=MakeRect(rowX,y,rowW,rowH);
                    sdl->AddRectFilled(ImVec2(r.Min.x,r.Min.y+3.0f*scale),ImVec2(r.Max.x,r.Max.y+3.0f*scale),IM_COL32(0,0,0,110),22.0f*scale);
                    sdl->AddRectFilled(r.Min,r.Max,IM_COL32(22,23,27,255),22.0f*scale);
                    sdl->AddRect(r.Min,r.Max,IM_COL32(63,65,73,255),22.0f*scale,0,1.2f*scale);
                    QpDrawUiIcon(sdl,icon,P(rowX+rowW-34.0f,y+rowH*0.5f),23.0f*scale,IM_COL32(225,226,230,255));
                    TextRight(rowX+rowW-62.0f,y+20.0f,label,baseFont*0.95f,IM_COL32(220,220,224,255),rowW-83.0f);
                };
                std::vector<std::string> updateRows;
                std::istringstream changelogStream(remote.updateChangelog);
                std::string changeLine;
                while (std::getline(changelogStream, changeLine) && updateRows.size() < 3) {
                    const std::size_t first=changeLine.find_first_not_of(" \t•-*\r");
                    if(first!=std::string::npos) updateRows.push_back(changeLine.substr(first));
                }
                while(updateRows.size()<3) updateRows.push_back(std::string(L("Release note not set","ﻞﻳﺪﺒﺘﻟﺍ ﻞﻴﺼﻔﺗ ﺪﺟﻮﺗ ﻻ")));
                UpdateRow(91,updateRows[0].c_str(),QP_UI_ICON_SECURITY_SHIELD);
                UpdateRow(170,updateRows[1].c_str(),QP_UI_ICON_PERFORMANCE_BOLT);
                UpdateRow(248,updateRows[2].c_str(),QP_UI_ICON_BUG_FIX);
                const ImRect prog=MakeRect(53,328,514,75);
                sdl->AddRect(prog.Min,prog.Max,IM_COL32(225,225,228,255),17.0f*scale,0,1.2f*scale);
                const std::string packageLabel=remote.updateSize.empty()?std::string(L("Package size not set","ﻒﻠﻤﻟﺍ ﻢﺠﺣ ﺩﺪﺤﻳ ﻢﻟ")):remote.updateSize;
                TextAt(77,353,packageLabel.c_str(),baseFont*1.0f,IM_COL32(229,229,232,255),180.0f);
                TextRight(551,353,L("Package details","ﻒﻠﻤﻟﺍ ﻞﻴﺻﺎﻔﺗ"),baseFont*0.92f,IM_COL32(176,176,180,255),160.0f);
                const bool updateEnabled=!remote.updateUrl.empty();
                DrawButton(O("##cannotSkip"),53,415,167,88,remote.forceUpdate?L("Can't skip","ﻲﻄﺨﺘﻟﺍ ﻦﻜﻤﻳ ﻻ"):L("Optional","ﻱﺭﺎﻴﺘﺧﺍ"),-2,false,remote.forceUpdate,1);
                if(DrawButton(O("##updateNow"),234,415,333,88,remote.forceUpdate?L("Update now","ﻥﻵﺍ ﺚﻳﺪﺤﺗ"):L("Open update","ﺚﻳﺪﺤﺘﻟﺍ ﺢﺘﻓ"),QP_UI_ICON_UPDATE_DOWNLOAD,true,updateEnabled,1)) QpRequestSystemPanelAction(QP_SYSTEM_ACTION_REQUEST_UPDATE);
                DrawIconTile(852,49,91,QP_UI_ICON_UPDATE_DOWNLOAD,true);
                TextAt(650,169,remote.forceUpdate?"M A N D A T O R Y  U P D A T E":"A P P  U P D A T E",baseFont*0.83f,IM_COL32(145,145,150,255),320.0f);
                TextRight(943,219,remote.forceUpdate?L("Mandatory update","ﻱﺭﺎﺒﺟﺇ ﺚﻳﺪﺤﺗ"):L("Update information","ﺚﻳﺪﺤﺘﻟﺍ ﺕﺎﻣﻮﻠﻌﻣ"),baseFont*1.8f,IM_COL32(242,242,244,255),330.0f);
                const std::string updateMessage=remote.updateMessage.empty()?std::string(L("Update details are managed from the control panel.","ﺔﺣﻮﻠﻟﺍ ﻦﻣ ﺚﻳﺪﺤﺘﻟﺍ ﻞﻴﺻﺎﻔﺗ ﺭﺍﺩﺇ ﻢﺘﻳ")):remote.updateMessage;
                TextRight(943,281,updateMessage.c_str(),baseFont*0.92f,IM_COL32(148,148,153,255),310.0f);
                const std::string currentVersion=!remote.localVersion.empty()?remote.localVersion:(remote.currentVersion.empty()?"—":remote.currentVersion);
                const std::string requiredVersion=remote.requiredVersion.empty()?currentVersion:remote.requiredVersion;
                sdl->AddRect(MakeRect(704,448,92,49).Min,MakeRect(704,448,92,49).Max,IM_COL32(55,55,58,255),25.0f*scale,0,1.0f*scale);
                const std::string oldVersion="v"+currentVersion;
                TextAt(725,462,oldVersion.c_str(),baseFont*0.9f,IM_COL32(156,156,160,255),90.0f);
                TextAt(811,458,"→",baseFont*1.35f,IM_COL32(170,170,174,255),40.0f);
                const ImRect newVersion=MakeRect(848,448,96,49);
                sdl->AddRectFilled(newVersion.Min,newVersion.Max,IM_COL32(246,247,249,255),25.0f*scale);
                const std::string newVersionText="v"+requiredVersion;
                TextAt(868,462,newVersionText.c_str(),baseFont*0.9f,IM_COL32(12,12,14,255),90.0f);
            } else {
                // التنبيه المهم: بطاقة الرسالة والزرين وفق المرجع.
                const ImRect close=MakeRect(51,43,84,84);
                const bool closeClick=Hit(O("##noticeClose"),51,43,84,84);
                sdl->AddRectFilled(close.Min,close.Max,IM_COL32(6,6,7,255),42.0f*scale);
                sdl->AddRect(close.Min,close.Max,IM_COL32(230,230,233,255),42.0f*scale,0,2.0f*scale);
                QpDrawUiIcon(sdl,QP_UI_ICON_CLOSE_X,P(93,85),34.0f*scale,IM_COL32(245,245,247,255));
                if(closeClick) systemPage=0;
                DrawIconTile(810,43,130,QP_UI_ICON_NOTICE_MEGAPHONE,true);
                const ImRect pill=MakeRect(632,46,149,48);
                sdl->AddRect(pill.Min,pill.Max,IM_COL32(214,214,218,255),24.0f*scale,0,1.2f*scale);
                sdl->AddCircleFilled(P(754,70),5.0f*scale,IM_COL32(246,185,57,255),20);
                TextAt(652,60,L("Important notice","ﻢﻬﻣ ﻪﻴﺒﻨﺗ"),baseFont*0.88f,IM_COL32(224,224,227,255),105.0f);
                std::string shownNoticeTitle=remote.noticeTitle;
                std::string shownNoticeBody=remote.notice;
                if(g_qpSelectedNotice==-2) {
                    shownNoticeTitle=remote.maintenanceTitle;
                    shownNoticeBody=remote.maintenanceMessage;
                } else if(g_qpSelectedNotice==-3) {
                    shownNoticeTitle=L("Application disabled","ﻖﻴﺒﻄﺘﻟﺍ ﻒﻗﻭﺃ");
                    shownNoticeBody=remote.notice.empty()?std::string(L("The application is temporarily disabled by the administrator.","ﺮﻳﺪﻤﻟﺍ ﻞﺒﻗ ﻦﻣ ﺎًﺘﻗﺆﻣ ﻖﻴﺒﻄﺘﻟﺍ ﻒﻴﻗﻭﺇ ﻢﺗ")):remote.notice;
                } else if(g_qpSelectedNotice==-4) {
                    shownNoticeTitle=remote.maintenanceTitle.empty()?std::string(L("Scheduled maintenance","ﺔﻟﻭﺪﺠﻣ ﺔﻧﺎﻴﺻ")):remote.maintenanceTitle;
                    shownNoticeBody=remote.maintenanceMessage;
                    if(shownNoticeBody.empty()) shownNoticeBody=std::string(L("Scheduled to start:","ﺃﺪﺒﻴﺳ ﺪﻋﻮﻤﻟﺍ:"))+" "+remote.maintenanceStartsAt;
                } else if(g_qpSelectedNotice>=0 && g_qpSelectedNotice<(int)remote.notifications.size()) {
                    shownNoticeTitle=remote.notifications[g_qpSelectedNotice].title;
                    shownNoticeBody=remote.notifications[g_qpSelectedNotice].body;
                }
                if(shownNoticeTitle.empty()) shownNoticeTitle=L("Important notice","ﻢﻬﻣ ﻪﻴﺒﻨﺗ");
                if(shownNoticeBody.empty()) shownNoticeBody=L("No notice has been published from the control panel yet.","ﻦﻣ ﻪﻴﺒﻨﺗ ﻱﺃ ﺮﺸﻨﻳ ﻢﻟ ﺪﻌﺑ ﺔﺣﻮﻠﻟﺍ");
                TextRight(781,117,shownNoticeTitle.c_str(),baseFont*1.65f,IM_COL32(246,246,248,255),350.0f);
                const ImRect message=MakeRect(51,205,888,177);
                sdl->AddRectFilled(ImVec2(message.Min.x,message.Min.y+5.0f*scale),ImVec2(message.Max.x,message.Max.y+5.0f*scale),IM_COL32(0,0,0,120),34.0f*scale);
                sdl->AddRectFilled(message.Min,message.Max,IM_COL32(22,23,27,255),34.0f*scale);
                sdl->AddRect(message.Min,message.Max,IM_COL32(65,67,75,255),34.0f*scale,0,1.3f*scale);
                sdl->AddLine(ImVec2(message.Min.x+22.0f*scale,message.Min.y+2.0f*scale),ImVec2(message.Max.x-22.0f*scale,message.Min.y+2.0f*scale),IM_COL32(121,124,133,90),1.0f*scale);
                const std::string noticeText=ArabicFix::FixArabicText(shownNoticeBody);
                sdl->AddText(font,baseFont*1.18f*scale,P(91,249),IM_COL32(220,220,223,255),noticeText.c_str(),nullptr,808.0f*scale);
                if(DrawButton(O("##noticeChannel"),51,415,349,101,L("@WATANEEngine","@WATANEEngine"),QP_UI_ICON_UPDATES_CHANNEL,false,true,-1)) QpRequestSystemPanelAction(QP_SYSTEM_ACTION_OPEN_UPDATES_CHANNEL);
                const bool hasMoreNotice=g_qpSelectedNotice>=0 && g_qpSelectedNotice+1<(int)remote.notifications.size();
                const char* noticeActionLabel=hasMoreNotice?L("Next notice","ﻲﻟﺎﺘﻟﺍ ﻪﻴﺒﻨﺘﻟﺍ"):L("Understood, continue","ﺐﻌﻠﻟﺍ ﺔﻌﺑﺎﺘﻣ ،ﺖﻤﻬﻓ");
                if(g_qpSelectedNotice>=0) {
                    const std::string countLabel="NOTICE "+std::to_string(g_qpSelectedNotice+1)+" / "+std::to_string(remote.notifications.size());
                    TextAt(93,169,countLabel.c_str(),baseFont*0.82f,IM_COL32(145,145,150,255),230.0f);
                }
                if(DrawButton(O("##noticeUnderstood"),418,415,521,101,noticeActionLabel,QP_UI_ICON_COMPLETED_CHECK,true,true,1)) {
                    if(hasMoreNotice) ++g_qpSelectedNotice;
                    else {
                        if (g_qpSelectedNotice >= 0 && g_qpSelectedNotice < (int)remote.notifications.size())
                            g_qpAcknowledgedGateNotificationId = remote.notifications[g_qpSelectedNotice].id;
                        else if (g_qpSelectedNotice == -1)
                            g_qpAcknowledgedGateNotice = remote.notice;
                        g_qpSelectedNotice=-1;
                        systemPage=0;
                    }
                }
                TextAt(349,557,L("You can review active notices here","ﺎﻨﻫ ﺔﻟﺎﻌﻔﻟﺍ ﺕﺎﻬﻴﺒﻨﺘﻟﺍ ﺔﻌﺟﺍﺮﻣ ﻚﻨﻜﻤﻳ"),baseFont*0.82f,IM_COL32(113,113,118,255),380.0f);
            }
            break;
        }
    }

    if (need_save) {
        save_persistence();
        svConfig_Save();
    }

    EndChild();
    PopStyleVar(4);
    PopStyleColor(11);

    // طبقة التلاشي أثناء الانتقال بين التبويبات (تغطي كل شيء بلون اللوحة ثم تختفي)
    if (s_tabAnim < 1.0f) {
        GetForegroundDrawList()->AddRectFilled(
            ImVec2(wp.x + contentX, wp.y + contentTop + 2.0f),
            ImVec2(wp.x + contentRight, wp.y + contentBottom - 2.0f),
            AlphaMul(IM_COL32(11, 11, 14, 255), (1.0f - tabE) * uiA), 18.0f);
    }
}

// ================================================================
// المنيو الرئيسي DrawMenu
// ================================================================
INLINE void DrawMenu(ImGuiIO& io) {
    const QpRemotePanelSnapshot remoteGate = QpGetRemotePanelSnapshot();
    const bool remoteGateActive = remoteGate.available &&
        (!remoteGate.appEnabled || remoteGate.maintenance || remoteGate.forceUpdate);
    if (remoteGateActive) {
        // Use the existing full-screen System Center pages (the three supplied designs),
        // not a separate login-blocking dialog.
        g_menu.currentTab = 5;
        if (!remoteGate.appEnabled) {
            g_qpSystemPage = 2;
            g_qpSelectedNotice = -3;
        } else if (remoteGate.maintenance) {
            g_qpSystemPage = 0;
            g_qpSelectedNotice = -2;
        } else if (remoteGate.forceUpdate) {
            g_qpSystemPage = 1;
            g_qpSelectedNotice = -1;
        } else {
            g_qpSystemPage = 2;
            g_qpSelectedNotice = remoteGate.notifications.empty() ? -1 : 0;
        }
        g_menu.isOpen = true;
    }
    const bool authenticated = ((!g_Token.empty() && !g_Auth.empty() && g_Token == g_Auth) || DEBUG_BYPASS_LOGIN);
    if (authenticated || remoteGateActive) {
        
        // ═══════════════════════════════════════════════════════════
        // ✅ التحقق من sharedGameManager قبل استدعاء AutoPlay
        // ═══════════════════════════════════════════════════════════
        if (!remoteGateActive && sharedGameManager) {
            AutoPlay::Update();
        }
        // ═══════════════════════════════════════════════════════════
        
        // شاشة الطاولات تظهر قبل إنشاء GameManager؛ نحدّدها من MainStateManager مباشرة.
        if (is_segv_handler_active()) {
            jump_buffer_active = 1;
            if (!sigsetjmp(jump_buffer, 1)) DrawESP(GetBackgroundDrawList());
            jump_buffer_active = 0;
        }

        g_menu.animProgress += io.DeltaTime;
        if (g_menu.animProgress > 10000.0f) g_menu.animProgress = 0.0f;
        if (g_menu.isOpen) {
            g_menu.menuAlpha += (1.0f - g_menu.menuAlpha) * io.DeltaTime * 12.0f;
            g_menu.menuScale += (1.0f - g_menu.menuScale) * io.DeltaTime * 10.0f;
        } else {
            g_menu.menuAlpha = 0.0f;
            g_menu.menuScale = 0.92f;
        }

        if (g_menu.menuAlpha > 0.01f) {
            float sizeScale = 1.16f + (float)persistent_int[O("iMenuSizeOffset")] * 0.03f;
            sizeScale = ImClamp(sizeScale, 0.82f, 1.22f);
            float entranceScale = 0.94f + 0.06f * g_menu.menuScale;
            const float baseW = 1460.0f;
            const float baseH = 820.0f;
            const float fitW = (io.DisplaySize.x - 14.0f) / (baseW * sizeScale);
            const float fitH = (io.DisplaySize.y - 12.0f) / (baseH * sizeScale);
            const float fitScale = ImMin(1.0f, ImMin(fitW, fitH));
            float winW = baseW * sizeScale * entranceScale * fitScale;
            float winH = baseH * sizeScale * entranceScale * fitScale;
            float sidebarW = 160.0f * (winW / baseW);

            SetNextWindowSize(ImVec2(winW, winH), ImGuiCond_Always);
            SetNextWindowPos(ImVec2(Width / 2.0f, Height / 2.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

            PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
            PushStyleColor(ImGuiCol_Text,                 ImVec4(0.91f, 0.92f, 0.95f, 1.0f));
            PushStyleColor(ImGuiCol_ScrollbarBg,          ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
            PushStyleColor(ImGuiCol_ScrollbarGrab,        ImVec4(0.36f, 0.37f, 0.41f, 0.85f));
            PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImVec4(0.58f, 0.60f, 0.66f, 1.0f));
            PushStyleColor(ImGuiCol_ScrollbarGrabActive,  ImVec4(0.82f, 0.84f, 0.89f, 1.0f));
            PushStyleVar(ImGuiStyleVar_WindowRounding,   24.0f);
            PushStyleVar(ImGuiStyleVar_WindowPadding,    ImVec2(0, 0));
            PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
            PushStyleVar(ImGuiStyleVar_Alpha,            g_menu.menuAlpha);
            PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

            ImGuiWindowFlags winFlags =
                ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar |
                ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
                ImGuiWindowFlags_NoResize    | ImGuiWindowFlags_NoMove;

            if (Begin(O("##MainMenu"), &g_menu.isOpen, winFlags)) {
                ImDrawList* dlm = GetWindowDrawList();
                ImVec2 wPos = GetWindowPos();
                ImVec2 wSz  = GetWindowSize();

                // اللوحة الرئيسية إطار مستقل؛ يظل شريط الأيقونات في بطاقة منفصلة إلى اليمين.
                const bool fullSystemPage = g_menu.currentTab == 5;
                if (fullSystemPage) {
                    dlm->AddRectFilled(wPos+ImVec2(4.0f,5.0f),ImVec2(wPos.x+wSz.x+4.0f,wPos.y+wSz.y+5.0f),AlphaMul(IM_COL32(0,0,0,110),g_menu.menuAlpha),22.0f);
                    dlm->AddRectFilled(wPos,ImVec2(wPos.x+wSz.x,wPos.y+wSz.y),AlphaMul(IM_COL32(10,11,14,255),g_menu.menuAlpha),22.0f);
                    dlm->AddRect(wPos+ImVec2(1.0f,1.0f),ImVec2(wPos.x+wSz.x-1.0f,wPos.y+wSz.y-1.0f),AlphaMul(IM_COL32(43,45,52,255),g_menu.menuAlpha),22.0f,0,1.7f);
                } else {
                    const float shellScale = winW / baseW;
                    const float mainPanelW = winW - sidebarW - 21.0f * shellScale;
                    const ImVec2 mainMax(wPos.x + mainPanelW, wPos.y + wSz.y);
                    dlm->AddRectFilled(wPos+ImVec2(4.0f,5.0f),mainMax+ImVec2(4.0f,5.0f),AlphaMul(IM_COL32(0,0,0,110),g_menu.menuAlpha),22.0f);
                    dlm->AddRectFilled(wPos,mainMax,AlphaMul(IM_COL32(10,11,14,255),g_menu.menuAlpha),22.0f);
                    dlm->AddRect(wPos+ImVec2(1.0f,1.0f),mainMax-ImVec2(1.0f,1.0f),AlphaMul(IM_COL32(43,45,52,255),g_menu.menuAlpha),22.0f,0,1.7f);
                }
                if (g_menu.currentTab != 5) DrawMenuHeader(winW, winH, sidebarW);
                DrawContentArea(winW, winH, sidebarW);
                DrawTopTabs(winW, winH);
                DrawMenuFooter(winW, winH);
            }
            End();

            PopStyleVar(5);
            PopStyleColor(6);

            DrawRiskWarningDialog();
        }
    }
}

// ================================================================
// شاشة تسجيل الدخول
// ================================================================
static bool first_time = true;
static void DrawRemoteGateScreen(ImGuiIO& io, const QpRemotePanelSnapshot& remote) {
    const ImVec2 center(io.DisplaySize.x*0.5f, io.DisplaySize.y*0.5f);
    const float width=std::min(780.0f,io.DisplaySize.x-40.0f);
    const float height=std::min(520.0f,io.DisplaySize.y-40.0f);
    SetNextWindowPos(center,ImGuiCond_Always,ImVec2(0.5f,0.5f));
    SetNextWindowSize(ImVec2(width,height),ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg,ImVec4(0.025f,0.025f,0.03f,1.0f));
    PushStyleVar(ImGuiStyleVar_WindowRounding,24.0f);
    PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(34.0f,30.0f));
    Begin(O("##RemotePanelGate"),nullptr,ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoScrollbar);
    const bool appDisabled=!remote.appEnabled;
    const bool maintenance=remote.maintenance;
    const bool update=!appDisabled&&!maintenance&&remote.forceUpdate;
    const bool noticeGate=!appDisabled&&!maintenance&&!update&&QpHasUnacknowledgedRemoteNotice(remote);
    const QpRemoteNotification* firstNotification = remote.notifications.empty() ? nullptr : &remote.notifications.front();
    const char* title=appDisabled?L("Application disabled","ﻖﻴﺒﻄﺘﻟﺍ ﻒﻗﻭﺃ"):
        (maintenance?(!remote.maintenanceTitle.empty()?remote.maintenanceTitle.c_str():L("Maintenance","ﺔﻧﺎﻴﺻ")):
        (update?L("Mandatory update required","ﺚﻳﺪﺤﺘﻟﺍ ﺐﺠﻳ"):
        (firstNotification&&!firstNotification->title.empty()?firstNotification->title.c_str():
         (!remote.noticeTitle.empty()?remote.noticeTitle.c_str():L("Important notice","ﻢﻬﻣ ﻪﻴﺒﻨﺗ")))));
    const std::string message=update?(remote.updateMessage.empty()?std::string(L("Open the update link to continue.","ﺔﻌﺑﺎﺘﻤﻠﻟ ﺚﻳﺪﺤﺘﻟﺍ ﻂﺑﺍﺭ ﺢﺘﻓﺍ")):remote.updateMessage):
        (maintenance&&!remote.maintenanceMessage.empty()?remote.maintenanceMessage:
        (firstNotification&&!firstNotification->body.empty()?firstNotification->body:
         (!remote.notice.empty()?remote.notice:std::string(L("Please try again later.","ﺎًﻘﺣﻻ ﺔﻟﻭﺎﺤﻤﻟﺍ ﻝﻭﺎﺣ")))));    SetMenuFontScale(1.8f);
    TextColored(ImVec4(0.92f,0.93f,0.96f,1.0f),"%s",title);
    SetMenuFontScale(1.0f);
    Dummy(ImVec2(0,24));
    TextWrapped("%s",ArabicFix::FixArabic(message.c_str()));
    if(update&&!remote.requiredVersion.empty()) { Dummy(ImVec2(0,12)); Text("%s %s",L("Required version:","ﺏﻮﻠﻄﻤﻟﺍ ﺭﺍﺪﺻﻹﺍ:"),remote.requiredVersion.c_str()); }
    Dummy(ImVec2(0,26));
    const float buttonW=std::max(240.0f,width-68.0f);
    if(update&& !remote.updateUrl.empty()) {
        if(Button(L("OPEN UPDATE LINK","ﺚﻳﺪﺤﺘﻟﺍ ﻂﺑﺍﺭ ﺢﺘﻓ"),ImVec2(buttonW,60))) QpRequestSystemPanelAction(QP_SYSTEM_ACTION_REQUEST_UPDATE);
    } else if(noticeGate) {
        if(Button(L("UNDERSTOOD, CONTINUE","ﺐﻌﺒﺘﻧﻭ ﺖﻤﻬﻓ"),ImVec2(buttonW,60))) {
            if(firstNotification) g_qpAcknowledgedGateNotificationId = firstNotification->id;
            else g_qpAcknowledgedGateNotice = remote.notice;
        }
    } else if(!update) {
        if(Button(L("REFRESH STATUS","ﺔﻟﺎﺤﻟﺍ ﺚﻳﺪﺤﺗ"),ImVec2(buttonW,60))) QpRequestSystemPanelAction(QP_SYSTEM_ACTION_REFRESH_STATUS);
    } else {
        TextColored(ImVec4(1.0f,0.65f,0.25f,1.0f),"%s",L("Update URL is not configured; contact the administrator.","ﺔﺣﻮﻠﻟﺍ ﺮﻳﺪﻣ ﻊﻣ ﻞﺻﺍﻮﺗ ،ﺚﻳﺪﺤﺘﻟﺍ ﻂﺑﺍﺭ ﻂﺒﻀﻳ ﻢﻟ"));
    }
    End();
    PopStyleVar(2);
    PopStyleColor();
}

INLINE void DrawLogin(ImGuiIO& io) {
    const QpRemotePanelSnapshot remoteGate = QpGetRemotePanelSnapshot();
    if (remoteGate.available && (!remoteGate.appEnabled || remoteGate.maintenance || remoteGate.forceUpdate)) {
        DrawRemoteGateScreen(io, remoteGate);
        return;
    }
    if (logged_in && !IsExpired()) return DrawMenu(io);
    if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;

    // تصميم مرجعي ثابت 1864×1016
    static char userBuffer[160] = {};
    static char passwordBuffer[512] = {};
    static bool stateLoaded = false;
    static bool rememberMe = true;
    static bool showPassword = false;
    static int activeInput = -1;
    static bool virtualKeyboardVisible = false;
    static bool numericKeyboard = false;
    static bool keyboardShift = false;
    static float loginAnimTime = 0.0f;
    static float spinnerAngle = 0.0f;
    static float pastePulseTime = 0.0f;  // ✅ نبضة عند اللصق

    loginAnimTime += io.DeltaTime;
    if (is_logging_in) spinnerAngle += io.DeltaTime * 6.0f;
    if (pastePulseTime > 0.0f) pastePulseTime -= io.DeltaTime;

    if (!stateLoaded) {
        // Keep the previous behaviour for existing installations, while the
        // new checkbox controls whether these values are restored next time.
        if (!persistent_bool.count(O("remember_login")))
            persistent_bool[O("remember_login")] = true;
        rememberMe = persistent_bool[O("remember_login")];
        if (rememberMe) {
            const std::string saved = persistent_string[O("key")];
            const std::string savedUser = persistent_string[O("login_user")];
            const size_t pn = ImMin(saved.size(), sizeof(passwordBuffer) - 1);
            memcpy(passwordBuffer, saved.data(), pn); passwordBuffer[pn] = '\0';
            const size_t un = ImMin(savedUser.size(), sizeof(userBuffer) - 1);
            memcpy(userBuffer, savedUser.data(), un); userBuffer[un] = '\0';
        }
        stateLoaded = true;
    }

    const ImVec2 screen = io.DisplaySize;
    const float designW = 1864.0f, designH = 1016.0f;
    float k = ImMin((screen.x * 0.985f) / designW, (screen.y * 0.985f) / designH);
    k = ImMax(k, 0.20f);
    const float cardW = designW * k, cardH = designH * k;
    SetNextWindowPos(screen * 0.5f, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    SetNextWindowSize(ImVec2(cardW, cardH), ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.025f, 0.025f, 0.028f, 1.0f));
    PushStyleColor(ImGuiCol_Border, ImVec4(0, 0, 0, 0));
    PushStyleVar(ImGuiStyleVar_WindowRounding, 28.0f * k);
    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    Begin(O("##LoginCard"), nullptr,
          ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
    SetWindowFontScale(k);
    ImDrawList* dl = GetWindowDrawList();
    const ImVec2 wp = GetWindowPos();
    ImFont* font = GetFont();
    const float fs = GetFontSize();
    auto P = [&](float x, float y) { return ImVec2(wp.x + x*k, wp.y + y*k); };
    auto Txt = [&](const char* t, float x, float y, ImU32 col, float mul, int align = 0) {
        const float size = fs * mul;
        const ImVec2 ts = font->CalcTextSizeA(size, FLT_MAX, 0.0f, t);
        ImVec2 q = P(x, y); if (align == 1) q.x -= ts.x * 0.5f; else if (align == 2) q.x -= ts.x;
        q.y -= ts.y * 0.5f; dl->AddText(font, size, q, col, t);
    };
    const ImU32 white = IM_COL32(245,245,247,255), muted = IM_COL32(173,174,180,255);
    const ImU32 line = IM_COL32(62,62,66,255), panel = IM_COL32(16,16,17,255);
    const float splitX = 823.0f;
    dl->AddRectFilled(wp, wp + ImVec2(cardW, cardH), IM_COL32(9,9,10,255), 28.0f*k);
    dl->AddRectFilled(P(0,0), P(splitX,designH), IM_COL32(8,8,9,255), 28.0f*k);
    dl->AddRectFilled(P(splitX,0), P(designW,designH), IM_COL32(16,16,17,255), 28.0f*k);
    dl->AddRectFilled(P(splitX-1,0), P(splitX+1,designH), IM_COL32(53,53,56,210));
    dl->AddRect(wp + ImVec2(1,1), wp + ImVec2(cardW-1,cardH-1), IM_COL32(70,70,73,230), 28.0f*k, 0, 1.2f*k);

    // اللوغو
    static GLuint loginLogoTex = 0;
    if (!loginLogoTex) loginLogoTex = LoadTextureFromMemory(logo_png, sizeof(logo_png));
    if (loginLogoTex) {
        const ImVec2 lm = P(246, 125), lx = P(575, 454);
        dl->AddImageRounded((ImTextureID)(intptr_t)loginLogoTex, lm, lx, ImVec2(0,0), ImVec2(1,1), IM_COL32_WHITE, 150.0f*k);
    }
    Txt("VANTHOR", 411.0f, 570.0f, white, 3.15f, 1);
    Txt("ENGINE", 411.0f, 644.0f, white, 1.15f, 1);
    dl->AddLine(P(355, 700), P(467, 700), IM_COL32(157,157,161,240), 3.0f*k);
    Txt("P R E C I S I O N   ·   C O N T R O L   ·   V I C T O R Y", 411.0f, 770.0f, IM_COL32(145,145,150,255), .82f, 1);
    auto CircleLink = [&](float x, const char* label) {
        const ImVec2 c = P(x, 858); dl->AddCircleFilled(c, 40.0f*k, white, 32);
        WatanLoginAssets::Draw(dl, WatanLoginAssets::ARROW, c, 32.0f*k, IM_COL32(8,8,9,255));
        Txt(label, x, 929.0f, IM_COL32(202,202,207,255), .88f, 1);
    };
    CircleLink(324.0f, "CHANNEL"); CircleLink(497.0f, "BUY VIP");

    // العنوان واللغة
    Txt("WELCOME BACK", 904.0f, 86.0f, white, 2.55f);
    Txt("Sign in to your VANTHOR account", 904.0f, 151.0f, muted, 1.15f);
    const ImVec2 langMin=P(1690,39), langMax=P(1826,108);
    dl->AddRectFilled(langMin, langMax, IM_COL32(10,10,11,255), 26.0f*k);
    dl->AddRect(langMin, langMax, IM_COL32(59,59,62,255), 26.0f*k, 0, 1.5f*k);
    dl->AddRectFilled(P(1695,44), P(1772,103), IM_COL32(244,244,246,255), 21.0f*k);
    Txt("EN", 1733.5f, 73.0f, IM_COL32(10,10,11,255), 1.0f, 1);
    Txt("ع", 1793.0f, 73.0f, IM_COL32(157,157,162,255), 1.05f, 1);

    auto PasteCredentials = [&]() {
        PlayUiSound(1);
        std::string pasted = getClipboard();
        while (!pasted.empty() && (pasted.front()==' '||pasted.front()=='\n'||pasted.front()=='\r'||pasted.front()=='\t')) pasted.erase(pasted.begin());
        while (!pasted.empty() && (pasted.back()==' '||pasted.back()=='\n'||pasted.back()=='\r'||pasted.back()=='\t')) pasted.pop_back();
        if (pasted.empty()) { ERROR_MESSAGE = "Clipboard is empty"; return; }
        std::string u, p;
        size_t colon = pasted.find(':');
        if (colon == std::string::npos) colon = pasted.find('|');
        if (colon == std::string::npos) colon = pasted.find('\n');
        if (colon == std::string::npos) colon = pasted.find('\r');
        if (colon != std::string::npos) {
            u = pasted.substr(0, colon); p = pasted.substr(colon + 1);
            auto trim = [](std::string& s) {
                while (!s.empty() && (s.front()==' '||s.front()=='\t')) s.erase(s.begin());
                while (!s.empty() && (s.back()==' '||s.back()=='\t')) s.pop_back();
            };
            trim(u); trim(p);
        } else u = pasted;
        if (!u.empty()) { const size_t n=ImMin(u.size(),sizeof(userBuffer)-1); memcpy(userBuffer,u.data(),n); userBuffer[n]='\0'; }
        if (!p.empty()) { const size_t n=ImMin(p.size(),sizeof(passwordBuffer)-1); memcpy(passwordBuffer,p.data(),n); passwordBuffer[n]='\0'; }
        const int uLen=(int)strlen(userBuffer), pLen=(int)strlen(passwordBuffer);
        if (uLen != 14) ERROR_MESSAGE="Username must be exactly 14 characters (VANTHOR + 7 digits)";
        else if (pLen != 20) ERROR_MESSAGE="Password must be exactly 20 characters";
        else { ERROR_MESSAGE.clear(); pastePulseTime=0.35f; }
    };

    // Input rows use one compact premium paste control beside the username.
    auto InputRow = [&](const char* id, char* buf, size_t bufSize, const char* hint, float y, bool password, bool& eye) {
        const ImVec2 mn=P(904,y), mx=P(1795,y+108);
        dl->AddRectFilled(mn,mx,panel,24.0f*k);
        dl->AddRect(mn,mx,line,24.0f*k,0,1.5f*k);
        dl->AddLine(P(1014,y),P(1014,y+108),line,1.5f*k);
        if (password) WatanLoginAssets::Draw(dl, WatanLoginAssets::LOCK, P(960,y+54), 42.0f*k, white);
        else WatanLoginAssets::Draw(dl, WatanLoginAssets::USER, P(960,y+54), 42.0f*k, white);

        // ✅ الحقل يمتد لنهاية الصف (لا زر لصق داخلي)
        const float inputRight = password ? 1690.0f : 1660.0f;
        const ImVec2 inputMin=P(1034,y), inputMax=P(inputRight,y+108);
        PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, ImMax(0.0f,(108.0f*k-fs)*0.5f)));
        PushStyleVar(ImGuiStyleVar_FrameRounding,24.0f*k);
        PushStyleColor(ImGuiCol_FrameBg,ImVec4(0,0,0,0));
        PushStyleColor(ImGuiCol_FrameBgHovered,ImVec4(0,0,0,0));
        PushStyleColor(ImGuiCol_FrameBgActive,ImVec4(0,0,0,0));
        PushStyleColor(ImGuiCol_Text,ImVec4(.92f,.92f,.94f,1));
        PushStyleColor(ImGuiCol_TextDisabled,ImVec4(.48f,.48f,.51f,1));
        SetCursorScreenPos(inputMin); SetNextItemWidth(inputMax.x-inputMin.x);
        const ImGuiInputTextFlags flags = password && !eye ? ImGuiInputTextFlags_Password : 0;
        InputTextWithHint(id,hint,buf,bufSize,flags);
        if (IsItemActivated() || IsItemClicked()) {
            activeInput = password ? 1 : 0;
            virtualKeyboardVisible = true;
        }
        PopStyleColor(5); PopStyleVar(2);

        if (!password) {
            const ImVec2 pasteMin=P(1684,y+17), pasteMax=P(1769,y+91);
            SetCursorScreenPos(pasteMin);
            const bool pasteClicked=InvisibleButton(O("##username_paste"),pasteMax-pasteMin);
            const bool pasteHovered=IsItemHovered();
            dl->AddRectFilled(pasteMin+ImVec2(0,4*k),pasteMax+ImVec2(0,4*k),IM_COL32(0,0,0,110),18*k);
            dl->AddRectFilled(pasteMin,pasteMax,pasteHovered?IM_COL32(47,48,53,255):IM_COL32(27,28,32,255),18*k);
            dl->AddRect(pasteMin,pasteMax,pasteHovered?IM_COL32(220,221,225,255):IM_COL32(86,87,93,255),18*k,0,pasteHovered?1.8f*k:1.2f*k);
            QpDrawUiIcon(dl,QP_UI_ICON_CLIPBOARD_PASTE,(pasteMin+pasteMax)*.5f,30*k,white);
            if (pasteClicked) PasteCredentials();
        }

        // ✅ زر العين (للـ password فقط)
        if (password) {
            const ImVec2 eyeMin=P(1710,y+16), eyeMax=P(1780,y+92);
            SetCursorScreenPos(eyeMin); InvisibleButton(O("##password_eye"),eyeMax-eyeMin);
            if (IsItemClicked()) { eye=!eye; PlayUiSound(0); }
            WatanLoginAssets::Draw(dl, eye ? WatanLoginAssets::EYE_OPEN : WatanLoginAssets::EYE, (eyeMin+eyeMax)*.5f, 38.0f*k, white);
        }

        // ✅ شارات الطول (14 لـ user، 20 لـ pass)
        if (!password) {
            const int uLen = (int)strlen(userBuffer);
            const bool ok = (uLen == 14);
            const ImU32 c = (uLen == 0) ? muted : (ok ? IM_COL32(63,185,80,255) : IM_COL32(255,171,0,255));
            char lbl[16]; snprintf(lbl, sizeof(lbl), "%d/14", uLen);
            Txt(lbl, 1878.0f, y+54.0f, c, .78f, 2);
        } else {
            const int pLen = (int)strlen(passwordBuffer);
            const bool ok = (pLen == 20);
            const ImU32 c = (pLen == 0) ? muted : (ok ? IM_COL32(63,185,80,255) : IM_COL32(255,171,0,255));
            char lbl[16]; snprintf(lbl, sizeof(lbl), "%d/20", pLen);
            Txt(lbl, 1878.0f, y+54.0f, c, .78f, 2);
        }
    };
    InputRow(O("##username"), userBuffer, sizeof(userBuffer), "Username", 218.0f, false, showPassword);
    InputRow(O("##password"), passwordBuffer, sizeof(passwordBuffer), "Password", 353.0f, true, showPassword);

    // Remember me
    const ImVec2 cbMin=P(922,555), cbMax=P(966,599);
    SetCursorScreenPos(cbMin);
    if (InvisibleButton(O("##remember_me"),cbMax-cbMin)) {
        rememberMe=!rememberMe;
        persistent_bool[O("remember_login")]=rememberMe;
        if (!rememberMe) {
            persistent_string[O("key")].clear();
            persistent_string[O("login_user")].clear();
        }
        save_persistence();
        PlayUiSound(0);
    }
    if (rememberMe) {
        dl->AddRectFilled(cbMin,cbMax,white,8.0f*k);
        dl->AddLine(P(932,565),P(943,576),IM_COL32(10,10,11,255),3.2f*k);
        dl->AddLine(P(943,576),P(954,554),IM_COL32(10,10,11,255),3.2f*k);
    } else dl->AddRect(cbMin,cbMax,IM_COL32(190,190,194,255),8.0f*k,0,1.4f*k);
    Txt("Remember me", 982.0f, 577.0f, IM_COL32(226,226,230,255), 1.12f);

    // ============================================================
    // ✅ التحقق من الطول داخل StartLogin
    // ============================================================
    auto StartLogin = [&]() {
        const std::string code(passwordBuffer);
        const std::string user(userBuffer);

        // ✅ التحقق من Username (14 حرف)
        if (user.empty()) {
            ERROR_MESSAGE = "Please enter username";
            return;
        }
        if (user.length() != 14) {
            ERROR_MESSAGE = "Username must be exactly 14 characters";
            return;
        }
        // ✅ التحقق من الصيغة (VANTHOR + أرقام)
        if (user.substr(0, 7) != "VANTHOR") {
            ERROR_MESSAGE = "Invalid username (must start with VANTHOR)";
            return;
        }
        for (size_t i = 7; i < user.length(); i++) {
            if (user[i] < '0' || user[i] > '9') {
                ERROR_MESSAGE = "Username must end with 7 digits";
                return;
            }
        }

        // ✅ التحقق من Password (20 حرف)
        if (code.empty()) {
            ERROR_MESSAGE = "Please enter password";
            return;
        }
        if (code.length() != 20) {
            ERROR_MESSAGE = "Password must be exactly 20 characters";
            return;
        }

        // حفظ
        if (rememberMe) {
            persistent_string[O("key")] = code;
            persistent_string[O("login_user")] = user;
        } else {
            persistent_string[O("key")].clear();
            persistent_string[O("login_user")].clear();
        }
        persistent_bool[O("remember_login")]=rememberMe;
        save_persistence();

        JNIEnv* env=nullptr; jint r=VM->GetEnv((void**)&env,JNI_VERSION_1_6);
        if (r==JNI_EDETACHED && VM->AttachCurrentThread(&env,nullptr)!=0) {
            ERROR_MESSAGE=O("Failed to attach thread to JVM"); return;
        }
        if (!env) { ERROR_MESSAGE=O("Failed to get JNIEnv"); return; }
        const std::string aid=getAndroidID(env); is_logging_in=true; first_time=false;
        std::thread([aid,user,code](){ Login(aid,user,code); }).detach();
    };

    auto StartAutoRegistration = [&]() {
        if (is_logging_in) return;
        int expected = 0;
        if (!g_autoRegisterState.compare_exchange_strong(expected, 1)) return;

        JNIEnv* env = nullptr;
        jint r = VM->GetEnv((void**)&env, JNI_VERSION_1_6);
        if (r == JNI_EDETACHED && VM->AttachCurrentThread(&env, nullptr) != 0) {
            ERROR_MESSAGE = "Failed to attach thread to JVM";
            g_autoRegisterState.store(0);
            return;
        }
        if (!env) {
            ERROR_MESSAGE = "Failed to get JNIEnv";
            g_autoRegisterState.store(0);
            return;
        }
        const std::string aid = getAndroidID(env);
        if (aid.empty()) {
            ERROR_MESSAGE = "Cannot get device ID";
            g_autoRegisterState.store(0);
            return;
        }

        ERROR_MESSAGE.clear();
        is_logging_in = true;
        std::thread([aid]() {
            std::string user, password;
            const bool ok = requestAutoRegistration(aid, user, password);
            if (ok) {
                std::lock_guard<std::mutex> lock(g_autoRegisterMutex);
                g_autoRegisterUsername = user;
                g_autoRegisterPassword = password;
                is_logging_in = false;
                g_autoRegisterState.store(2, std::memory_order_release);
            } else {
                is_logging_in = false;
                g_autoRegisterState.store(3, std::memory_order_release);
            }
        }).detach();
    };

    // On success, fill the existing login fields and continue through the
    // same server-authentication path used by manually entered credentials.
    const int autoRegisterState = g_autoRegisterState.load(std::memory_order_acquire);
    if (autoRegisterState == 2) {
        std::string generatedUser, generatedPassword;
        {
            std::lock_guard<std::mutex> lock(g_autoRegisterMutex);
            generatedUser.swap(g_autoRegisterUsername);
            generatedPassword.swap(g_autoRegisterPassword);
        }
        g_autoRegisterState.store(0, std::memory_order_release);
        if (!generatedUser.empty() && !generatedPassword.empty()) {
            const size_t un = ImMin(generatedUser.size(), sizeof(userBuffer) - 1);
            memcpy(userBuffer, generatedUser.data(), un); userBuffer[un] = '\0';
            const size_t pn = ImMin(generatedPassword.size(), sizeof(passwordBuffer) - 1);
            memcpy(passwordBuffer, generatedPassword.data(), pn); passwordBuffer[pn] = '\0';
            StartLogin();
        }
    } else if (autoRegisterState == 3) {
        g_autoRegisterState.store(0, std::memory_order_release);
    }

    const ImVec2 loginMin=P(904,635), loginMax=P(1795,752);
    SetCursorScreenPos(loginMin); const bool loginClicked=InvisibleButton(O("##mr3eb_login"),loginMax-loginMin);
    const ImU32 loginFill=IsItemActive()?IM_COL32(205,207,212,255):(IsItemHovered()?IM_COL32(255,255,255,255):IM_COL32(242,243,246,255));
    dl->AddRectFilled(loginMin + ImVec2(0,5.0f*k), loginMax + ImVec2(0,5.0f*k), IM_COL32(0,0,0,110), 24.0f*k);
    dl->AddRectFilled(loginMin,loginMax,loginFill,24.0f*k);
    dl->AddRect(loginMin,loginMax,IM_COL32(255,255,255,235),24.0f*k,0,1.5f*k);
    WatanLoginAssets::Draw(dl, WatanLoginAssets::SHIELD, P(1194,677), 39.0f*k, IM_COL32(8,8,9,255));
    Txt("L O G I N", 1250.0f, 661.0f, IM_COL32(8,8,9,255), 1.28f);
    Txt("Start protected session", 1250.0f, 698.0f, IM_COL32(35,35,38,255), .90f);
    if (loginClicked) { PlayUiSound(1); StartLogin(); }

    // OR + كلا خياري الدخول السريع: Get Key وإنشاء الحساب
    dl->AddLine(P(904,785),P(1203,785),line,1.0f*k); dl->AddLine(P(1495,785),P(1795,785),line,1.0f*k);
    Txt("OR", 1490.0f, 785.0f, muted, 1.0f, 1);
    const ImVec2 getKeyMin=P(904,824), getKeyMax=P(1334,931);
    SetCursorScreenPos(getKeyMin); const bool getKeyClicked=InvisibleButton(O("##get_key"),getKeyMax-getKeyMin);
    const bool getKeyHovered=IsItemHovered();
    const ImU32 getKeyBorder=getKeyHovered?IM_COL32(255,255,255,255):IM_COL32(215,215,218,255);
    dl->AddRectFilled(getKeyMin+ImVec2(0,5.0f*k),getKeyMax+ImVec2(0,5.0f*k),IM_COL32(0,0,0,100),21.0f*k);
    dl->AddRectFilled(getKeyMin,getKeyMax,getKeyHovered?IM_COL32(38,39,43,255):IM_COL32(24,25,29,255),21.0f*k);
    dl->AddRect(getKeyMin,getKeyMax,getKeyBorder,21.0f*k,0,1.5f*k);
    QpDrawUiIcon(dl,QP_UI_ICON_LICENSE_KEY,P(952,877),37.0f*k,white);
    Txt("G E T   K E Y", 1000.0f, 858.0f, white, .92f);
    Txt("Open access options", 1000.0f, 895.0f, IM_COL32(205,205,210,255), .76f);
    WatanLoginAssets::Draw(dl,WatanLoginAssets::ARROW,P(1298,877),30.0f*k,white);
    if (getKeyClicked) { PlayUiSound(0); QpRequestSystemPanelAction(QP_SYSTEM_ACTION_OPEN_UPDATES_CHANNEL); }

    const ImVec2 keyMin=P(1365,824), keyMax=P(1795,931);
    SetCursorScreenPos(keyMin); const bool registerClicked=InvisibleButton(O("##auto_register"),keyMax-keyMin);
    const bool registering = g_autoRegisterState.load(std::memory_order_relaxed) == 1;
    const ImU32 registerBorder = IsItemHovered() ? IM_COL32(255,255,255,255) : IM_COL32(215,215,218,255);
    dl->AddRectFilled(keyMin+ImVec2(0,5.0f*k),keyMax+ImVec2(0,5.0f*k),IM_COL32(0,0,0,100),21.0f*k);
    dl->AddRectFilled(keyMin,keyMax,registering?IM_COL32(25,43,37,255):IM_COL32(21,36,30,255),21.0f*k);
    dl->AddRect(keyMin,keyMax,registerBorder,21.0f*k,0,1.5f*k);
    WatanLoginAssets::Draw(dl,WatanLoginAssets::USER,P(1412,877),37.0f*k,white);
    Txt("CREATE ACCOUNT", 1455.0f, 858.0f, white, .91f);
    Txt(registering?"Creating account...":"One tap sign up", 1455.0f, 895.0f, IM_COL32(205,205,210,255), .76f);
    WatanLoginAssets::Draw(dl,WatanLoginAssets::ARROW,P(1750,877),30.0f*k,white);
    if (registerClicked && !registering) { PlayUiSound(0); StartAutoRegistration(); }

    // Crops المرجعية
    WatanLoginCrops::Draw(dl, 0, P(904,635), P(1795,752));
    // لا ترسم get_key_button_png هنا: كانت الصورة القديمة تغطي زر إنشاء الحساب ونصه.
    WatanLoginCrops::Draw(dl, 2, P(1690,35), P(1828,112));
    WatanLoginCrops::Draw(dl, 3, P(245,810), P(403,960));
    WatanLoginCrops::Draw(dl, 4, P(418,810), P(576,960));

    // Keyboard
    if (virtualKeyboardVisible && activeInput >= 0) {
        const ImVec2 keyboardMin=P(840,480), keyboardMax=P(1824,865);
        dl->AddRectFilled(keyboardMin,keyboardMax,IM_COL32(24,24,27,252),22.0f*k);
        dl->AddRect(keyboardMin,keyboardMax,IM_COL32(87,87,92,255),22.0f*k,0,1.5f*k);
        Txt(activeInput==0?"TYPE USERNAME":"TYPE PASSWORD",900.0f,510.0f,muted,.72f);
        char* target=activeInput==0?userBuffer:passwordBuffer;
        const size_t targetCapacity=activeInput==0?sizeof(userBuffer):sizeof(passwordBuffer);
        int keyIndex=0;
        auto drawKey = [&](const std::string& label, const std::string& action, float x, float y, float width) {
            const ImVec2 keyMin=P(x,y), keyMax=P(x+width,y+60.0f);
            SetCursorScreenPos(keyMin);
            const std::string id=std::string("##touch_keyboard_")+std::to_string(keyIndex++);
            const bool clicked=InvisibleButton(id.c_str(),keyMax-keyMin);
            const bool hovered=IsItemHovered();
            dl->AddRectFilled(keyMin,keyMax,hovered?IM_COL32(75,75,80,255):IM_COL32(45,45,49,255),12.0f*k);
            dl->AddRect(keyMin,keyMax,IM_COL32(91,91,96,255),12.0f*k,0,1.0f*k);
            Txt(label.c_str(),x+width*0.5f,y+30.0f,white,.86f,1);
            if (!clicked) return;
            PlayUiSound(0);
            if (action=="DONE") { virtualKeyboardVisible=false; activeInput=-1; return; }
            if (action=="SHIFT") { keyboardShift=!keyboardShift; return; }
            if (action=="LAYOUT") { numericKeyboard=!numericKeyboard; return; }
            const size_t length=strlen(target);
            if (action=="BACKSPACE") {
                if (length>0) {
                    size_t cut=length-1;
                    while (cut>0 && (static_cast<unsigned char>(target[cut])&0xC0)==0x80) --cut;
                    target[cut]='\0';
                }
                return;
            }
            const std::string value=action=="SPACE"?std::string(" "):action;
            if (length+value.size()<targetCapacity) {
                memcpy(target+length,value.data(),value.size());
                target[length+value.size()]='\0';
                if (!numericKeyboard && value.size()==1 && value[0]>='a' && value[0]<='z') keyboardShift=false;
            }
        };
        if (!numericKeyboard) {
            const char* row1="qwertyuiop";
            for (int i=0;i<10;++i) { char c=row1[i]; if (keyboardShift) c=(char)(c-'a'+'A'); std::string v(1,c); drawKey(v,v,862.0f+i*92.0f,542.0f,85.0f); }
            const char* row2="asdfghjkl";
            for (int i=0;i<9;++i) { char c=row2[i]; if (keyboardShift) c=(char)(c-'a'+'A'); std::string v(1,c); drawKey(v,v,907.0f+i*92.0f,612.0f,85.0f); }
            drawKey("Shift","SHIFT",865.0f,682.0f,104.0f);
            const char* row3="zxcvbnm";
            for (int i=0;i<7;++i) { char c=row3[i]; if (keyboardShift) c=(char)(c-'a'+'A'); std::string v(1,c); drawKey(v,v,979.0f+i*86.0f,682.0f,79.0f); }
            drawKey("⌫","BACKSPACE",1586.0f,682.0f,118.0f);
        } else {
            const char* row1="1234567890";
            for (int i=0;i<10;++i) { std::string v(1,row1[i]); drawKey(v,v,862.0f+i*92.0f,542.0f,85.0f); }
            const char* row2="@#$%&*-+()";
            for (int i=0;i<10;++i) { std::string v(1,row2[i]); drawKey(v,v,862.0f+i*92.0f,612.0f,85.0f); }
            drawKey("ABC","LAYOUT",865.0f,682.0f,104.0f);
            const char* row3="/:;!?_'";
            for (int i=0;i<7;++i) { std::string v(1,row3[i]); drawKey(v,v,979.0f+i*86.0f,682.0f,79.0f); }
            drawKey("⌫","BACKSPACE",1586.0f,682.0f,118.0f);
        }
        drawKey(numericKeyboard?"ABC":"123","LAYOUT",870.0f,752.0f,100.0f);
        drawKey("@","@",978.0f,752.0f,64.0f);
        drawKey("_","_",1050.0f,752.0f,64.0f);
        drawKey("Space","SPACE",1122.0f,752.0f,360.0f);
        drawKey(".",".",1490.0f,752.0f,64.0f);
        drawKey("-","-",1562.0f,752.0f,64.0f);
        drawKey("Done","DONE",1634.0f,752.0f,112.0f);
    }

    // ERROR_MESSAGE
    if (!ERROR_MESSAGE.empty()) {
        // خلفية للرسالة
        const ImVec2 errSize = ImVec2(900.0f*k, 40.0f*k);
        ImVec2 errMin = P(1350, 950); errMin.x -= errSize.x * 0.5f; errMin.y -= errSize.y * 0.5f;
        const ImVec2 errMax = ImVec2(errMin.x + errSize.x, errMin.y + errSize.y);
        dl->AddRectFilled(errMin, errMax, IM_COL32(40, 15, 15, 240), 10.0f*k);
        dl->AddRect(errMin, errMax, IM_COL32(255, 85, 85, 200), 10.0f*k, 0, 1.0f*k);
        Txt(ERROR_MESSAGE.c_str(), 1350.0f, 950.0f, IM_COL32(255,120,120,255), .85f, 1);
    }

    // Loading
    if (is_logging_in) {
        dl->AddRectFilled(wp,wp+ImVec2(cardW,cardH),IM_COL32(4,4,5,190),28.0f*k);
        const ImVec2 c=P(1349,520);
        for(int i=0;i<8;i++){ const float a=spinnerAngle+i*3.1415926f*2.0f/8.0f; dl->AddCircleFilled(c+ImVec2(cosf(a),sinf(a))*45.0f*k,9.0f*k,IM_COL32(230,230,235,(int)(255*(8-i)/8.0f))); }
        Txt(g_autoRegisterState.load(std::memory_order_relaxed) == 1 ? "Creating account..." : "Authenticating...",1349,620,white,1.0f,1);
    }
    End();
    PopStyleVar(3); PopStyleColor(2);
}
// ================================================================
// إعدادات ImGui
// ================================================================
INLINE void SetupImgui() {
    ArabicFix::InitializeArabicSupport();

    PACKAGE_NAME = string(getcmdline());

    ImGui::CreateContext();

    auto& style = ImGui::GetStyle();
    auto& io    = ImGui::GetIO();

    // مسافات أكبر قليلًا حتى لا تتلاصق الكتابة العربية مع الأزرار.
    style.FramePadding    = ImVec2(14.0f, 12.0f);
    style.ItemSpacing     = ImVec2(12.0f, 11.0f);
    style.ItemInnerSpacing = ImVec2(10.0f, 8.0f);
    style.ScrollbarSize   = 22.0f;

    io.ConfigFlags |= ImGuiConfigFlags_IsTouchScreen;

    switch_theme(current_theme);

    load_persistence();
    svConfig_Load();
    load_imgui_style();

    static string INI_PATH = O("/data/user_de/0/") + PACKAGE_NAME + O("/no_backup/.ini");
    io.IniFilename = persistent_bool["bImguiAutoSave"] ? INI_PATH.c_str() : nullptr;
    io.ConfigWindowsMoveFromTitleBarOnly = persistent_bool["bMoveOnlyWithTitleBar"];

    ImFontConfig font_cfg;
    font_cfg.SizePixels = persistent_float["fFontScale"];
    io.Fonts->AddFontDefault(&font_cfg);

    {
        const char* arFonts[] = {
            "/system/fonts/NotoNaskhArabic-Regular.ttf",
            "/system/fonts/NotoNaskhArabicUI-Regular.ttf",
            "/system/fonts/NotoSansArabic-Regular.ttf",
            "/system/fonts/DroidNaskh-Regular.ttf",
            "/system/fonts/DroidSansArabic.ttf",
            "/system/fonts/Roboto-Regular.ttf",
        };
        ImFontConfig arCfg;
        arCfg.MergeMode    = true;
        arCfg.PixelSnapH   = true;
        arCfg.SizePixels   = persistent_float["fFontScale"];
        const ImWchar* arRanges = GetArabicGlyphRanges();
        for (int i = 0; i < (int)(sizeof(arFonts)/sizeof(arFonts[0])); i++) {
            FILE* tf = fopen(arFonts[i], "rb");
            if (!tf) continue;
            fclose(tf);
            io.Fonts->AddFontFromFileTTF(arFonts[i], persistent_float["fFontScale"], &arCfg, arRanges);
            break;
        }
        io.Fonts->Build();
    }

    ImGui_ImplAndroid_Init();
    ImGui_ImplOpenGL3_Init(O("#version 300 es"));

    bImguiSetup = true;
}

// ================================================================
// دالة الرسم الرئيسية
// ================================================================
DEFINES(EGLBoolean, Draw, EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH,  &Width);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &Height);

    if (Width <= 0 || Height <= 0) return _Draw(dpy, surface);

    screenCenter = Vector2(Width / 2, Height / 2);

    if (!bImguiSetup) SetupImgui();

    ImGuiIO& io = ImGui::GetIO();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(Width, Height);
    ImGui::NewFrame();

    if (!is_segv_handler_active()) setup_global_segv_handler();

    // ═══════════════════════════════════════════════════════════
    // ✅ استدعاء AutoPlay::Update() هنا (مرة واحدة فقط وبأمان)
    // ═══════════════════════════════════════════════════════════
    if ((!g_Token.empty() && !g_Auth.empty() && g_Token == g_Auth) || DEBUG_BYPASS_LOGIN) {
        if (sharedGameManager) {
            AutoPlay::Update();
        }
    }
    // ═══════════════════════════════════════════════════════════

    const QpRemotePanelSnapshot remoteGate = QpGetRemotePanelSnapshot();
    const bool remoteGateActive = remoteGate.available &&
        (!remoteGate.appEnabled || remoteGate.maintenance || remoteGate.forceUpdate);
    // Show login immediately while the control panel is queried in background.
    if (remoteGateActive) {
        DrawMenu(io);
    } else if (IsExpired()) {
        DrawExpired(io);
    } else if ((!g_Token.empty() && !g_Auth.empty() && g_Token == g_Auth) || DEBUG_BYPASS_LOGIN) {
        DrawFloatingButton(io);
        DrawMenu(io);

        {
            SetNextWindowPos(ImVec2(Width * 0.5f, Height * 0.50f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
            PushStyleColor(ImGuiCol_WindowBg, ImVec4(0,0,0,0));
            PushStyleVar(ImGuiStyleVar_Alpha, 0.62f);
            Begin(O("##PoweredBy"), nullptr,
                ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_AlwaysAutoResize |
                ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings);
            TextColored(ImVec4(0.84f, 0.86f, 0.91f, 2.99f), O("@WATANEngine"));
            End();
            PopStyleVar();
            PopStyleColor();
        }

        if (g_autoPlayCalculating) DrawCalculating();
    } else {
        DrawLogin(io);
    }

    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    ImGui_ClearHoverEffect();

    return _Draw(dpy, surface);
}

void __IMGUI__() {
    create_directory_recursive(CONC(O("/data/user_de/0/"), PACKAGE_NAME.c_str(), O("/no_backup")));
}
