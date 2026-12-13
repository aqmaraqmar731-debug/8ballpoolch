// =====================================================================
// HumanFixes.h — إصلاحات النمط البشري الكاملة
// =====================================================================
// يضيف هذا الملف إلى AutoPlay:
//   1. إيماءة الإسبن الحقيقية (6 مراحل، 3 مؤشرات لمس)
//   2. حصة الإسبن البشرية (5 إيماءات عشوائية/مباراة)
//   3. حمل الكرة البيضاء بلمس حقيقي (ball-in-hand)
// سحب القوة وإطلاق التسديدة تديرهما آلة الحالات داخل AutoPlay.impl.h.
//
// الاستخدام:
//   1. ضع هذا الملف بجانب AutoPlay.impl.h
//   2. أضف #include "HumanFixes.h" في نهاية AutoPlay.impl.h
//   3. استدعِ الدوال من AutoPlay.impl.h حسب التعليمات في نهاية الملف
// =====================================================================

#pragma once

#include "AutoPlay.h"
#include "Prediction.h"
#include "game/GameManager.h"
#include "game/Ball.h"
#include <random>
#include <cmath>
#include <vector>

// =====================================================================
// الجزء 1: إيماءة الإسبن الحقيقية (6 مراحل، 3 مؤشرات)
// =====================================================================
// الدلالة:
//   تنفّذ press-drag-release حقيقي على ودجت الإسبن:
//     المرحلة 0→1: فتح الودجت (Begin على 6)
//     المرحلة 1→2: تحرير الزر (End على 6) + انتظار 0.12s
//     المرحلة 2→3: بدء السحب (Begin على 7) + انتظار 0.35s
//     المرحلة 3→4: السحب الفعلي (Move على 7) + End
//     المرحلة 4→5: إغلاق الودجت (Begin على 8) + انتظار 0.10s
//     المرحلة 5→6: تحرير زر الإغلاق (End على 8) + انتظار 0.12s
// =====================================================================
namespace AutoSpinGesture {

    // --- المؤشرات (منفصلة عن مؤشر التصويب 5) ---
    constexpr int TOUCH_OPEN  = 6;   // لمسة فتح الودجت
    constexpr int TOUCH_DRAG  = 7;   // لمسة سحب المؤشر
    constexpr int TOUCH_CLOSE = 8;   // لمسة إغلاق الودجت

    // --- إحداثيات ودجت الإسبن (نسبية لمساحة العرض) ---
    constexpr float WIDGET_X_PERCENT = 0.928f;  // 92.8% من عرض الشاشة
    constexpr float WIDGET_Y_PERCENT = 0.060f;  // 6.0% من ارتفاع الشاشة
    constexpr float WIDGET_RADIUS_MIN = 12.0f;
    constexpr float WIDGET_RADIUS_MAX = 30.0f;

    // --- توقيت المراحل (ثواني) ---
    constexpr double T_OPEN_DELAY    = 0.12;
    constexpr double T_WIDGET_DELAY  = 0.35;
    constexpr double T_DRAG_TIME     = 0.18;
    constexpr double T_CLOSE_DELAY   = 0.18;
    constexpr double T_RELEASE_DELAY = 0.16;
    constexpr double T_FINAL_DELAY   = 0.12;

    constexpr double CENTER_THRESHOLD = 0.0001;

    // --- آلة الحالة ---
    static int    g_phase = 0;
    static double g_phaseTime = 0.0;
    static ImVec2 g_start;
    static ImVec2 g_target;
    static ImVec2 g_current;
    static ImVec2 g_closeTap;
    static int g_screenWidth = 0;
    static int g_screenHeight = 0;
    static bool g_postShotCleanupPending = false;
    static double g_postShotCleanupTime = 0.0;
    static bool g_completedForShot = false;

    inline float WidgetRadius() {
        const float widthRadius = (float)Width * 0.014f;
        const float heightRadius = (float)Height * 0.032f;
        return std::clamp(std::min(widthRadius, heightRadius),
                          WIDGET_RADIUS_MIN, WIDGET_RADIUS_MAX);
    }

    inline ImVec2 WidgetCenter() {
        const float radius = WidgetRadius();
        const float insetX = std::max(4.0f, radius * 1.5f);
        const float insetY = std::max(4.0f, radius * 1.5f);
        return ImVec2(std::clamp((float)Width * WIDGET_X_PERCENT, insetX,
                                 std::max(insetX, (float)Width - insetX)),
                      std::clamp((float)Height * WIDGET_Y_PERCENT, insetY,
                                 std::max(insetY, (float)Height - insetY)));
    }

    inline void SchedulePostShotCleanup() {
        g_postShotCleanupPending = true;
        g_postShotCleanupTime = AutoPlay::nowSec();
    }

    inline void UpdatePostShotCleanup(bool cueBallMoving) {
        if (!g_postShotCleanupPending) return;
        const double now = AutoPlay::nowSec();
        // Let the game consume the chosen spin first. If motion detection is
        // delayed, the bounded fallback still clears the stored English value.
        if (!cueBallMoving && now - g_postShotCleanupTime < 0.45) return;
        if (sharedGameManager) {
            auto english = sharedGameManager.mVisualEnglishControl();
            if (english) english.mEnglish(Vec2d(0.0, 0.0));
        }
        // The widget is dismissed BEFORE aiming; never inject a second UI tap
        // after the shot, which could toggle it open again.
        g_postShotCleanupPending = false;
        LOGI("[HumanSpin] post-shot value cleanup complete");
    }

    inline void Reset() {
        if (g_phase == 1) {
            NativeTouchesEnd(TOUCH_OPEN, g_start.x, g_start.y);
        }
        if (g_phase == 3) {
            NativeTouchesEnd(TOUCH_DRAG, g_current.x, g_current.y);
        }
        if (g_phase == 5) {
            NativeTouchesEnd(TOUCH_CLOSE, g_closeTap.x, g_closeTap.y);
        }
        g_phase = 0;
        g_phaseTime = 0.0;
    }

    // Called once when a new human shot is committed. ClearState may reset an
    // in-flight touch, but it cannot re-arm the same shot's spin sequence.
    inline void BeginShot() {
        Reset();
        g_completedForShot = false;
    }

    inline bool Prepare() {
        if (g_completedForShot) return true;
        if (!AutoPlay::forcedShotSpinActive) return true;

        if (g_phase > 0 && (g_screenWidth != Width || g_screenHeight != Height)) {
            Reset();
            g_screenWidth = Width;
            g_screenHeight = Height;
            return false;
        }

        const double sx = AutoPlay::forcedShotSpin.x;
        const double sy = AutoPlay::forcedShotSpin.y;

        if (sx * sx + sy * sy < CENTER_THRESHOLD) {
            Reset();
            g_completedForShot = true;
            return true;
        }

        const ImVec2 center = WidgetCenter();
        const float radius = WidgetRadius();
        const float cx = center.x;
        const float cy = center.y;

        if (g_phase == 0) {
            g_start = ImVec2(cx, cy);
            g_target = ImVec2(
                cx + (float)std::clamp(sx, -1.0, 1.0) * radius,
                cy + (float)std::clamp(sy, -1.0, 1.0) * radius);
            g_target.x = std::clamp(g_target.x, 2.0f, std::max(2.0f, (float)Width - 2.0f));
            g_target.y = std::clamp(g_target.y, 2.0f, std::max(2.0f, (float)Height - 2.0f));
            g_current = g_start;
            g_screenWidth = Width;
            g_screenHeight = Height;

            NativeTouchesBegin(TOUCH_OPEN, g_start.x, g_start.y);
            g_phaseTime = AutoPlay::nowSec();
            g_phase = 1;
            return false;
        }

        if (g_phase == 1) {
            if (AutoPlay::nowSec() - g_phaseTime < T_OPEN_DELAY) return false;
            NativeTouchesEnd(TOUCH_OPEN, g_start.x, g_start.y);
            g_phaseTime = AutoPlay::nowSec();
            g_phase = 2;
            return false;
        }

        if (g_phase == 2) {
            if (AutoPlay::nowSec() - g_phaseTime < T_WIDGET_DELAY) return false;
            NativeTouchesBegin(TOUCH_DRAG, g_start.x, g_start.y);
            NativeTouchesMove(TOUCH_DRAG, g_start.x, g_start.y);
            g_phaseTime = AutoPlay::nowSec();
            g_phase = 3;
            return false;
        }

        if (g_phase == 3) {
            double t = std::clamp(
                (AutoPlay::nowSec() - g_phaseTime) / T_DRAG_TIME, 0.0, 1.0);
            double e = t * t * (3.0 - 2.0 * t);

            ImVec2 p(
                g_start.x + (g_target.x - g_start.x) * (float)e,
                g_start.y + (g_target.y - g_start.y) * (float)e);

            g_current = p;
            NativeTouchesMove(TOUCH_DRAG, p.x, p.y);

            if (t < 1.0) return false;

            g_current = g_target;
            NativeTouchesEnd(TOUCH_DRAG, g_target.x, g_target.y);
            g_phase = 4;
            g_phaseTime = AutoPlay::nowSec();
            return false;
        }

        if (g_phase == 4) {
            if (AutoPlay::nowSec() - g_phaseTime < T_CLOSE_DELAY) return false;
            // The center-of-screen tap is known to dismiss a missed spin panel
            // and does not press the spin opener a second time.
            g_closeTap = ImVec2(Width * 0.50f, Height * 0.50f);
            NativeTouchesBegin(TOUCH_CLOSE, g_closeTap.x, g_closeTap.y);
            g_phaseTime = AutoPlay::nowSec();
            g_phase = 5;
            return false;
        }

        if (g_phase == 5) {
            if (AutoPlay::nowSec() - g_phaseTime < T_RELEASE_DELAY) return false;
            NativeTouchesEnd(TOUCH_CLOSE, g_closeTap.x, g_closeTap.y);
            g_phaseTime = AutoPlay::nowSec();
            g_phase = 6;
            return false;
        }

        if (AutoPlay::nowSec() - g_phaseTime < T_FINAL_DELAY) return false;

        LOGI("[HumanSpin] gesture complete (%.2f,%.2f)", sx, sy);
        g_completedForShot = true;
        g_phase = 0;
        return true;
    }

} // namespace AutoSpinGesture

// =====================================================================
// الجزء 2: حصة الإسبن البشرية (4 إيماءات/رف)
// =====================================================================
namespace AutoSpinQuota {

    constexpr int kGesturesPerMatch = 5;
    static int g_gesturesLeft = 0;
    static int g_lastRackBallCount = -1;
    static int g_pattern = 0;
    static Vec2d g_randomSpins[kGesturesPerMatch] = {};
    static std::mt19937 g_rng(std::random_device{}());

    inline void GenerateMatchSpins() {
        std::uniform_real_distribution<double> angle(0.0, 6.2831853071795864769);
        std::uniform_real_distribution<double> radius(0.28, 0.78);
        for (int i = 0; i < kGesturesPerMatch; ++i) {
            const double a = angle(g_rng);
            const double r = radius(g_rng);
            g_randomSpins[i] = Vec2d(std::cos(a) * r, std::sin(a) * r);
        }
    }

    inline void UpdateQuota(Prediction* gPrediction) {
        if (!gPrediction) return;

        int rackBalls = 0;
        for (int i = 1; i < gPrediction->guiData.ballsCount; ++i) {
            if (gPrediction->guiData.balls[i].onTable) ++rackBalls;
        }

        if (rackBalls >= 13 && g_lastRackBallCount < 13) {
            g_gesturesLeft = kGesturesPerMatch;
            g_pattern = 0;
            GenerateMatchSpins();
            LOGI("[HumanSpin] new match: quota=%d random spins", kGesturesPerMatch);
        }
        g_lastRackBallCount = rackBalls;
    }

    inline void Apply() {
        if (g_gesturesLeft > 0 && !AutoPlay::forcedShotSpinActive) {
            AutoPlay::forcedShotSpin = g_randomSpins[g_pattern % kGesturesPerMatch];
            AutoPlay::forcedShotSpinActive = true;
            --g_gesturesLeft;
            ++g_pattern;
            LOGI("[HumanSpin] random gesture %d/%d spin=(%.2f,%.2f)",
                 kGesturesPerMatch - g_gesturesLeft, kGesturesPerMatch,
                 AutoPlay::forcedShotSpin.x,
                 AutoPlay::forcedShotSpin.y);
        }
    }

} // namespace AutoSpinQuota

// =====================================================================
// الجزء 3: حمل الكرة البيضاء بلمس حقيقي (ball-in-hand)
// =====================================================================
// الدلالة:
//   عندما تكون الكرة البيضاء خارج الطاولة (خطأ الخصم أو الكسرة):
//     1. يلمس الكرة (Begin على مؤشر 9)
//     2. يسحبها بمسار منحنٍ (Bezier + tremor)
//     3. يُفلتها في موضع آمن محسوب
//
// مؤشر 9 منفصل عن 5 (تصويب)، 6/7/8 (إسبن).
// =====================================================================
namespace CuePlaceGesture {

    // ===== المؤشر =====
    constexpr int TOUCH_GRAB = 9;

    // ===== التوقيت =====
    constexpr double T_GRAB_HOLD  = 0.10;
    constexpr double T_DRAG_MIN   = 0.75;
    constexpr double T_DRAG_MAX   = 1.30;
    constexpr double T_SETTLE     = 0.15;
    constexpr double T_RELEASE    = 0.10;
    constexpr double T_TIMEOUT    = 4.5;

    // ===== الرجفة =====
    constexpr double TREMOR_AMP   = 0.55;

    // ===== Bezier =====
    constexpr double BEZIER_MIN   = 8.0;
    constexpr double BEZIER_MAX   = 22.0;

    // ===== المراحل =====
    enum Phase {
        IDLE      = 0,
        PRESSING  = 1,
        DRAGGING  = 2,
        SETTLING  = 3,
        RELEASING = 4,
        FINISHED      = 5
    };

    // ===== الحالة =====
    static Phase  g_phase = IDLE;
    static double g_phaseTime = 0.0;
    static double g_startTime = 0.0;
    static ImVec2 g_startPos{};
    static ImVec2 g_targetPos{};
    static ImVec2 g_ctrlPos{};
    static double g_dragDur = 1.0;
    static double g_tremorSeed = 0.0;
    static int    g_lastW = 0;
    static int    g_lastH = 0;
    static bool   g_touchActive = false;
    static ImVec2 g_lastTouchPos{};
    static bool   g_placementCompletedForCurrentBall = false;
    static std::mt19937 g_rng{ std::random_device{}() };

    // ===== أدوات =====
    inline double Rand(double a, double b) {
        std::uniform_real_distribution<double> d(a, b);
        return d(g_rng);
    }

    inline ImVec2 Tremor(double t) {
        const double px = TREMOR_AMP * std::sin(t * 6.3 + g_tremorSeed)
                        + 0.18 * TREMOR_AMP * std::sin(t * 11.7 + g_tremorSeed * 1.7);
        const double py = TREMOR_AMP * std::cos(t * 7.1 + g_tremorSeed * 0.9)
                        + 0.16 * TREMOR_AMP * std::cos(t * 10.3 + g_tremorSeed * 1.3);
        return ImVec2((float)px, (float)py);
    }

    inline ImVec2 Bezier2(const ImVec2& p0, const ImVec2& p1, const ImVec2& p2, double t) {
        const double u = 1.0 - t;
        return ImVec2(
            (float)(u*u*p0.x + 2.0*u*t*p1.x + t*t*p2.x),
            (float)(u*u*p0.y + 2.0*u*t*p1.y + t*t*p2.y));
    }

    inline void EndGrabTouch() {
        if (!g_touchActive) return;
        NativeTouchesEnd(TOUCH_GRAB, g_lastTouchPos.x, g_lastTouchPos.y);
        g_touchActive = false;
    }

    // =====================================================================
    // Reset
    // =====================================================================
    inline void Reset() {
        // Always release the same active pointer at its most recent location.
        EndGrabTouch();
        g_phase = IDLE;
        g_phaseTime = 0.0;
        g_startTime = 0.0;
    }

    // =====================================================================
    // Prepare — يُستدعى كل إطار
    // =====================================================================
    inline bool Prepare(const Point2D& targetWorld) {

        // إعادة التمركز عند تغيّر الشاشة
        if (g_phase > IDLE && g_phase < FINISHED &&
            (g_lastW != Width || g_lastH != Height)) {
            Reset();
            g_lastW = Width;
            g_lastH = Height;
            return false;
        }

        // أمان
        if (g_phase > IDLE && g_phase < FINISHED &&
            AutoPlay::nowSec() - g_startTime > T_TIMEOUT) {
            LOGW("[CuePlace] timeout phase=%d", (int)g_phase);
            Reset();
            return true;
        }

        const double now = AutoPlay::nowSec();

        // =============================================================
        // المرحلة 0: قراءة موضع الكرة وبدء اللمسة
        // =============================================================
        if (g_phase == IDLE) {

            // اقرأ موضع الكرة البيضاء
            Point2D cueWorld(0.0, 0.0);
            bool gotCue = false;

            if (sharedGameManager) {
                Table table = sharedGameManager.mTable;
                if (table) {
                    auto& balls = table.mBalls();
                    if (balls && balls.Count > 0) {
                        Ball cueBall = balls[0];
                        if (cueBall) {
                            Vec2d wp = cueBall.position();
                            cueWorld = Point2D(wp.x, wp.y);
                            gotCue = true;
                        }
                    }
                }
            }

            if (!gotCue) return false;

            ImVec2 startScreen = WorldToScreen(cueWorld);
            ImVec2 targetScreen = WorldToScreen(targetWorld);

            if (!std::isfinite(startScreen.x) || !std::isfinite(startScreen.y)) return false;
            if (!std::isfinite(targetScreen.x) || !std::isfinite(targetScreen.y)) return false;

            targetScreen.x = std::clamp(targetScreen.x, 30.0f, (float)Width  - 30.0f);
            targetScreen.y = std::clamp(targetScreen.y, 30.0f, (float)Height - 30.0f);

            // إذا الهدف قريب جداً من البداية، أزحه
            float dx = targetScreen.x - startScreen.x;
            float dy = targetScreen.y - startScreen.y;
            if (dx*dx + dy*dy < 400.0f) {
                targetScreen.x += (targetScreen.x > startScreen.x ? 60.0f : -60.0f);
                targetScreen.y += (targetScreen.y > startScreen.y ? 40.0f : -40.0f);
                targetScreen.x = std::clamp(targetScreen.x, 30.0f, (float)Width  - 30.0f);
                targetScreen.y = std::clamp(targetScreen.y, 30.0f, (float)Height - 30.0f);
            }

            // نقطة تحكّم Bezier
            double dx2 = targetScreen.x - startScreen.x;
            double dy2 = targetScreen.y - startScreen.y;
            double len = std::sqrt(dx2*dx2 + dy2*dy2);
            double perpX = (len > 1.0) ? -dy2/len : 0.0;
            double perpY = (len > 1.0) ?  dx2/len : 1.0;
            double bend = Rand(BEZIER_MIN, BEZIER_MAX) * (Rand(0.0, 1.0) < 0.5 ? -1.0 : 1.0);
            double midX = (startScreen.x + targetScreen.x) * 0.5;
            double midY = (startScreen.y + targetScreen.y) * 0.5;
            g_ctrlPos = ImVec2((float)(midX + perpX * bend),
                               (float)(midY + perpY * bend));

            g_startPos   = startScreen;
            g_targetPos  = targetScreen;
            g_dragDur    = Rand(T_DRAG_MIN, T_DRAG_MAX);
            g_tremorSeed = Rand(0.0, 6.283);

            NativeTouchesBegin(TOUCH_GRAB, g_startPos.x, g_startPos.y);
            g_touchActive = true;
            g_lastTouchPos = g_startPos;
            g_phase = PRESSING;
            g_phaseTime = now;
            g_startTime = now;
            g_lastW = Width;
            g_lastH = Height;
            LOGI("[CuePlace] BEGIN from (%.1f,%.1f) -> (%.1f,%.1f) dur=%.2f",
                 g_startPos.x, g_startPos.y, g_targetPos.x, g_targetPos.y, g_dragDur);
            return false;
        }

        // =============================================================
        // المرحلة 1: PRESSING → DRAGGING
        // =============================================================
        if (g_phase == PRESSING) {
            if (now - g_phaseTime < T_GRAB_HOLD) return false;
            g_lastTouchPos = ImVec2(g_startPos.x + 1.0f, g_startPos.y + 1.0f);
            NativeTouchesMove(TOUCH_GRAB, g_lastTouchPos.x, g_lastTouchPos.y);
            g_phase = DRAGGING;
            g_phaseTime = now;
            return false;
        }

        // =============================================================
        // المرحلة 2: DRAGGING — السحب
        // =============================================================
        if (g_phase == DRAGGING) {
            double t = std::clamp((now - g_phaseTime) / g_dragDur, 0.0, 1.0);
            double e = (t < 0.5)
                     ? 4.0 * t * t * t
                     : 1.0 - std::pow(-2.0 * t + 2.0, 3.0) * 0.5;

            ImVec2 p = Bezier2(g_startPos, g_ctrlPos, g_targetPos, e);

            if (t > 0.08) {
                ImVec2 tr = Tremor(now);
                p.x += tr.x;
                p.y += tr.y;
            }

            p.x = std::clamp(p.x, 1.0f, (float)Width  - 1.0f);
            p.y = std::clamp(p.y, 1.0f, (float)Height - 1.0f);

            g_lastTouchPos = p;
            NativeTouchesMove(TOUCH_GRAB, g_lastTouchPos.x, g_lastTouchPos.y);

            if (t < 1.0) return false;

            g_lastTouchPos = g_targetPos;
            NativeTouchesMove(TOUCH_GRAB, g_lastTouchPos.x, g_lastTouchPos.y);
            g_phase = SETTLING;
            g_phaseTime = now;
            return false;
        }

        // =============================================================
        // المرحلة 3: SETTLING
        // =============================================================
        if (g_phase == SETTLING) {
            if (now - g_phaseTime < T_SETTLE) return false;
            g_lastTouchPos = g_targetPos;
            EndGrabTouch();
            g_phase = RELEASING;
            g_phaseTime = now;
            return false;
        }

        // =============================================================
        // المرحلة 4: RELEASING
        // =============================================================
        if (g_phase == RELEASING) {
            if (now - g_phaseTime < T_RELEASE) return false;
            LOGI("[CuePlace] COMPLETE");
            g_phase = FINISHED;
            return true;
        }

        // =============================================================
        // FINISHED
        // =============================================================
        if (g_phase == FINISHED) {
                g_phase = IDLE;
            return true;
        }

        return true;
    }

    // =====================================================================
    // CalculateTarget — يحسب أفضل موضع آمن للكرة البيضاء
    // =====================================================================
    inline Point2D CalculateTarget(Prediction* gPrediction) {
        Point2D fallback(-TABLE_HALF_WIDTH * 0.5, 0.0);
        if (!gPrediction) return fallback;

        std::vector<Point2D> others;
        for (int i = 1; i < gPrediction->guiData.ballsCount; ++i) {
            if (gPrediction->guiData.balls[i].originalOnTable) {
                others.push_back(gPrediction->guiData.balls[i].initialPosition);
            }
        }

        const double inset = 2.0 * BALL_RADIUS;
        const double xMin = -TABLE_HALF_WIDTH  + inset;
        const double xMax =  TABLE_HALF_WIDTH  - inset;
        const double yMin = -TABLE_HALF_HEIGHT + inset;
        const double yMax =  TABLE_HALF_HEIGHT - inset;
        const double minSepSq = (2.5 * BALL_RADIUS) * (2.5 * BALL_RADIUS);
        const double step = 8.0;

        double bestScore = -1e18;
        Point2D best = fallback;
        bool found = false;

        for (double x = xMin; x <= xMax; x += step) {
            for (double y = yMin; y <= yMax; y += step) {
                const Point2D cand(x, y);

                bool bad = false;
                double nearestSq = 1e18;
                for (const auto& o : others) {
                    double d = (cand - o).square();
                    if (d < minSepSq) { bad = true; break; }
                    if (d < nearestSq) nearestSq = d;
                }
                if (bad) continue;

                double score = std::sqrt(nearestSq) - cand.square() * 0.0005;
                if (score > bestScore) {
                    bestScore = score;
                    best = cand;
                    found = true;
                }
            }
        }

        return found ? best : fallback;
    }

} // namespace CuePlaceGesture

// =====================================================================
// الجزء 4: الواجهة المُوحَّدة
// =====================================================================
namespace HumanFixes {

    // Forward declaration used by PreThinking.
    inline bool CuePlacePrepare(Prediction* gPrediction);

    // -----------------------------------------------------------------
    // PreThinking — يُستدعى في HUM_THINKING
    // -----------------------------------------------------------------
    // الترتيب الصحيح:
    //   1. حمل الكرة البيضاء (إن كانت في اليد)
    //   2. إيماءة الإسبن
    //
    // القيمة المُرجَعة:
    //   true  = إيماءة جارية (AutoPlay يجب أن يتوقف)
    //   false = لا شيء، تابع
    // -----------------------------------------------------------------
    inline bool PreThinking() {
        if (AutoPlay::playStyle != AutoPlay::STYLE_HUMAN) return false;
        if (AutoPlay::humanState != AutoPlay::HUM_THINKING) return false;
        if (!AutoPlay::humanShouldAutoFire) return false;

        // 1. حمل الكرة البيضاء (إن كانت في اليد)
        if (HumanFixes::CuePlacePrepare(gPrediction)) {
            return true;  // الإيماءة جارية
        }

        // 2. إيماءة الإسبن
        if (!AutoSpinGesture::Prepare()) {
            return true;  // الإيماءة جارية
        }

        return false;
    }

    // -----------------------------------------------------------------
    // CuePlacePrepare — حمل الكرة البيضاء إن كانت في اليد
    // -----------------------------------------------------------------
    // القيمة المُرجَعة:
    //   true  = الإيماءة جارية
    //   false = لا حاجة (الكرة على الطاولة)
    // -----------------------------------------------------------------
    inline bool CuePlacePrepare(Prediction* gPrediction) {
        if (AutoPlay::playStyle != AutoPlay::STYLE_HUMAN) return false;
        if (AutoPlay::currentMode != AutoPlay::MODE_AUTO_PLAY) return false;
        if (!gPrediction) return false;
        if (gPrediction->guiData.ballsCount <= 0) return false;

        // هل الكرة البيضاء على الطاولة؟
        if (gPrediction->guiData.balls[0].onTable) {
            CuePlaceGesture::Reset();
            CuePlaceGesture::g_placementCompletedForCurrentBall = false;
            return false;
        }
        // The prior implementation immediately began a second grab on the next
        // frame if the game had not yet refreshed its cue-ball snapshot. Do not
        // re-grab after the release; let the original placement path continue.
        if (CuePlaceGesture::g_placementCompletedForCurrentBall) return false;

        // احسب الهدف ونفّذ الإيماءة
        Point2D target = CuePlaceGesture::CalculateTarget(gPrediction);
        const bool finished = CuePlaceGesture::Prepare(target);
        if (finished) {
            CuePlaceGesture::EndGrabTouch();
            CuePlaceGesture::g_placementCompletedForCurrentBall = true;
            return false;
        }
        return true;
    }

    // -----------------------------------------------------------------
    // PreShoot — يُستدعى في بداية AutoPlay::Shoot()
    // -----------------------------------------------------------------
    inline void PreShoot(Prediction* gPrediction) {
        AutoSpinQuota::UpdateQuota(gPrediction);
        AutoSpinQuota::Apply();
    }

    // -----------------------------------------------------------------
    // OnReset — يُستدعى عند ResetTurn أو ClearState
    // -----------------------------------------------------------------
    inline void OnReset() {
        AutoSpinGesture::Reset();
        CuePlaceGesture::Reset();
    }

} // namespace HumanFixes

// =====================================================================
// سحب القوة لا يحتاج إلى مُعالج مبكر؛ استدعاء يُرجع من AutoPlay::Update()
// قبل powerSlider.Update() يمنع حركة السحب. استخدم فقط PreThinking وPreShoot
// وOnReset، واترك انتقال HUM_STABILIZING/HUM_PULLING لآلة الحالات الرئيسية.
// =====================================================================
