// =====================================================================
// HumanCuePlace.h — حمل الكرة البيضاء بلمس حقيقي
// =====================================================================
#pragma once

#include "AutoPlay.h"
#include "Prediction.h"
#include "game/GameManager.h"
#include "game/Ball.h"
#include <random>
#include <cmath>
#include <vector>

namespace CuePlaceGesture {

    constexpr int TOUCH_GRAB = 9;

    constexpr double T_GRAB_HOLD  = 0.10;
    constexpr double T_DRAG_MIN   = 0.75;
    constexpr double T_DRAG_MAX   = 1.30;
    constexpr double T_SETTLE     = 0.15;
    constexpr double T_RELEASE    = 0.10;
    constexpr double T_TIMEOUT    = 4.5;
    constexpr double TREMOR_AMP   = 0.55;
    constexpr double BEZIER_MIN   = 8.0;
    constexpr double BEZIER_MAX   = 22.0;

    enum Phase { IDLE = 0, PRESSING = 1, DRAGGING = 2, SETTLING = 3, RELEASING = 4, DONE = 5 };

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
    static std::mt19937 g_rng{ std::random_device{}() };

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

    inline void Reset() {
        if (g_phase == PRESSING || g_phase == DRAGGING) {
            NativeTouchesEnd(TOUCH_GRAB, g_startPos.x, g_startPos.y);
        } else if (g_phase == SETTLING) {
            NativeTouchesEnd(TOUCH_GRAB, g_targetPos.x, g_targetPos.y);
        }
        g_phase = IDLE;
        g_phaseTime = 0.0;
        g_startTime = 0.0;
    }

    inline bool Prepare(const Point2D& targetWorld) {

        if (g_phase > IDLE && g_phase < DONE &&
            (g_lastW != Width || g_lastH != Height)) {
            Reset();
            g_lastW = Width; g_lastH = Height;
            return false;
        }
        if (g_phase > IDLE && g_phase < DONE &&
            AutoPlay::nowSec() - g_startTime > T_TIMEOUT) {
            LOGW("[CuePlace] timeout");
            Reset();
            return true;
        }

        const double now = AutoPlay::nowSec();

        if (g_phase == IDLE) {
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

            float dx = targetScreen.x - startScreen.x;
            float dy = targetScreen.y - startScreen.y;
            if (dx*dx + dy*dy < 400.0f) {
                targetScreen.x += (targetScreen.x > startScreen.x ? 60.0f : -60.0f);
                targetScreen.y += (targetScreen.y > startScreen.y ? 40.0f : -40.0f);
                targetScreen.x = std::clamp(targetScreen.x, 30.0f, (float)Width  - 30.0f);
                targetScreen.y = std::clamp(targetScreen.y, 30.0f, (float)Height - 30.0f);
            }

            double dx2 = targetScreen.x - startScreen.x;
            double dy2 = targetScreen.y - startScreen.y;
            double len = std::sqrt(dx2*dx2 + dy2*dy2);
            double perpX = (len > 1.0) ? -dy2/len : 0.0;
            double perpY = (len > 1.0) ?  dx2/len : 1.0;
            double bend = Rand(BEZIER_MIN, BEZIER_MAX) * (Rand(0.0, 1.0) < 0.5 ? -1.0 : 1.0);
            double midX = (startScreen.x + targetScreen.x) * 0.5;
            double midY = (startScreen.y + targetScreen.y) * 0.5;
            g_ctrlPos = ImVec2((float)(midX + perpX * bend), (float)(midY + perpY * bend));

            g_startPos   = startScreen;
            g_targetPos  = targetScreen;
            g_dragDur    = Rand(T_DRAG_MIN, T_DRAG_MAX);
            g_tremorSeed = Rand(0.0, 6.283);

            NativeTouchesBegin(TOUCH_GRAB, g_startPos.x, g_startPos.y);
            g_phase = PRESSING;
            g_phaseTime = now;
            g_startTime = now;
            g_lastW = Width; g_lastH = Height;
            LOGI("[CuePlace] BEGIN from (%.1f,%.1f)", g_startPos.x, g_startPos.y);
            return false;
        }

        if (g_phase == PRESSING) {
            if (now - g_phaseTime < T_GRAB_HOLD) return false;
            NativeTouchesMove(TOUCH_GRAB, g_startPos.x + 1.0f, g_startPos.y + 1.0f);
            g_phase = DRAGGING;
            g_phaseTime = now;
            return false;
        }

        if (g_phase == DRAGGING) {
            double t = std::clamp((now - g_phaseTime) / g_dragDur, 0.0, 1.0);
            double e = (t < 0.5)
                     ? 4.0 * t * t * t
                     : 1.0 - std::pow(-2.0 * t + 2.0, 3.0) * 0.5;

            ImVec2 p = Bezier2(g_startPos, g_ctrlPos, g_targetPos, e);
            if (t > 0.08) {
                ImVec2 tr = Tremor(now);
                p.x += tr.x; p.y += tr.y;
            }
            p.x = std::clamp(p.x, 1.0f, (float)Width  - 1.0f);
            p.y = std::clamp(p.y, 1.0f, (float)Height - 1.0f);
            NativeTouchesMove(TOUCH_GRAB, p.x, p.y);

            if (t < 1.0) return false;
            NativeTouchesMove(TOUCH_GRAB, g_targetPos.x, g_targetPos.y);
            g_phase = SETTLING;
            g_phaseTime = now;
            return false;
        }

        if (g_phase == SETTLING) {
            if (now - g_phaseTime < T_SETTLE) return false;
            NativeTouchesEnd(TOUCH_GRAB, g_targetPos.x, g_targetPos.y);
            g_phase = RELEASING;
            g_phaseTime = now;
            return false;
        }

        if (g_phase == RELEASING) {
            if (now - g_phaseTime < T_RELEASE) return false;
            LOGI("[CuePlace] COMPLETE");
            g_phase = DONE;
            return true;
        }

        if (g_phase == DONE) {
            g_phase = IDLE;
            return true;
        }
        return true;
    }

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