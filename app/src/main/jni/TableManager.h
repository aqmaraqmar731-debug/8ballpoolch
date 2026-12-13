#pragma once

// ============================================================================
// Table data used by the Break Predictor.
// Ported verbatim from jni1/TableManager.h (TableInfo, g_Tables, EntryMode,
// g_SelectedMode, g_SelectedTableIdx, GetSmartTableIdx).
//
// NOT ported: DrawTableManagerTab() and FormatCoins(). They belong to jni1's
// own Auto-Queue tab UI (DrawCard / ModernToggle / SegmentedControl ...) which
// does not exist in jni2 and is not part of the Break Predictor.
// jni2 keeps its own auto-queue (game/inc/AutoQueue.h + iAutoQueue_* settings).
// ============================================================================

#include <string>
#include <vector>
#include <imgui/imgui.h>

enum EntryMode {
    LAST_PLAYED = 0,
    SMART = 1,
    CUSTOM = 2
};

struct TableInfo {
    std::string name;
    std::string tier;
    long long entryFee;
    long long totalPrice;
    ImColor color;
    const char* imagePath;
    ImTextureID texture = 0;
    float breakProb = 0.0f;
    float scanProgress = 0.0f;
};

static std::vector<TableInfo> g_Tables = {
    {"London", "M1", 50, 50, ImColor(80, 150, 200, 200), "noie/100.png"},
    {"Sydney", "M2", 200, 200, ImColor(50, 180, 50, 200), "noie/200.png"},
    {"Moscow", "M3", 500, 500, ImColor(60, 100, 200, 200), "noie/1k.png"},
    {"Tokyo", "M4", 2500, 2500, ImColor(180, 50, 50, 200), "noie/5k.png"},
    {"Las Vegas", "M5", 10000, 10000, ImColor(150, 150, 50, 200), "noie/10k.png"},
    {"Jakarta", "M6", 50000, 50000, ImColor(160, 40, 40, 200), "noie/50k.png"},
    {"Toronto", "M7", 100000, 100000, ImColor(50, 120, 180, 200), "noie/rectangle_01.png"},
    {"Cairo", "M8", 250000, 250000, ImColor(200, 160, 50, 200), "noie/rectangle_02.png"},
    {"Dubai", "M9", 500000, 500000, ImColor(150, 150, 150, 200), "noie/rectangle_03.png"},
    {"Shanghai", "M10", 1000000, 1000000, ImColor(180, 40, 40, 200), "noie/1m.png"},
    {"Paris", "M11", 2500000, 2500000, ImColor(100, 100, 250, 200), "noie/rectangle_04.png"},
    {"Rome", "M12", 5000000, 5000000, ImColor(200, 50, 200, 200), "noie/rectangle_05.png"},
    {"Bangkok", "M13", 10000000, 10000000, ImColor(50, 200, 150, 200), "noie/rectangle_06.png"},
    {"Seoul", "M14", 20000000, 20000000, ImColor(250, 150, 50, 200), "noie/rectangle_07.png"},
    {"Mumbai", "M15", 30000000, 30000000, ImColor(200, 200, 100, 200), "noie/rectangle_08.png"},
    {"Berlin", "M16", 50000000, 50000000, ImColor(50, 50, 50, 200), "noie/rectangle_09.png"},
    {"Venice", "M17", 150000000, 150000000, ImColor(150, 50, 150, 200), "noie/rectangle_03.png"}
};

static int g_SelectedMode = SMART;
static int g_SelectedTableIdx = 0;

static inline int GetSmartTableIdx(long long currentCoins) {
    for (int i = (int)g_Tables.size() - 1; i >= 0; i--) {
        if (currentCoins >= g_Tables[i].entryFee * 10) {
            return i;
        }
    }
    return 0;
}
