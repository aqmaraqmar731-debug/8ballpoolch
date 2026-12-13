// ── Arabic Text Correction Utility ──────────────────────────────
// هذا الملف يحتوي على دوال لتصحيح أخطاء النصوص العربية

#pragma once
#include <string>
#include <map>

namespace ArabicFix {

// Map of inverted/corrupted Arabic to correct form
static const std::map<std::string, std::string> arabicCorrectionMap = {
    // Common inverted forms
    {"ﻢﺳﺮﻟﺍ",        "الرسم"},
    {"ﻲﺋﺎﻘﻠﺘﻟﺍ",      "التقاتل"},
    {"ﻝﻮﺧﺪﻟﺍ",        "الدخول"},
    {"ﺕﺎﻣﻮﻠﻌﻤﻟﺍ",     "المعلومات"},
    {"ﻪﻐﻟﺍ",          "اللغة"},
    {"ﻪﻴﺑﺮﻌﻟﺍ",      "العربية"},
    {"ﺍﻺﻧﺠﻠﻴﺰﻳﺔ",    "الإنجليزية"},
    {"ﺕﺎﻧﻮﺗﻴﺨﻟﺍ",    "التخيونات"},
    {"ﺕﺎﻗﺎﻄﺧ",       "الخطوط"},
    {"ﺏﻮﻴﺠﻟﺍ",        "الجيوب"},
    {"ﻲﻧﻮﻧﺎﻗ",       "قانوني"},
    {"ﻲﻧﻮﻧﺎﻗ ﺮﻴﻏ",  "غير قانوني"},
    {"ﻲﻛﺫ",           "ذكي"},
    {"ﻲﺸﺣﻭ",         "وحشي"},
    {"ﻥﺎﺴﻧﺇ",        "إنسان"},
    {"ﻡﻮﻘﻠﻟﺍ",        "التقليم"},
    {"ﺔﺒﻴﺘﺘﻓ",       "فترة"},
    {"ﺔﻴﺼﻗ",         "قصية"},
    {"ﺖﻗﺪﻟﺍ ﻡ",      "وقت التأخير"},
    {"ﻊﻤﺠﻟﺍ ﻑﺪﻫ",    "هدف التجميع"},
    {"ﻑﺎﻘﻳﻹﺍ ﺪﺣ",   "حد الإيقاف"},
    {"ﺔﻗﺪﻟﺍ",        "الدقة"},
    {"ﺔﻗﺎﻗ",         "حقيقية"},
};

/**
 * تصحيح نص عربي معكوس أو تالف
 * @param text النص المراد تصحيحه
 * @return النص الصحيح
 */
static std::string FixArabicText(const std::string& text) {
    std::string result = text;
    
    // ابحث عن كل الأشكال التالفة واستبدلها
    for (const auto& pair : arabicCorrectionMap) {
        size_t pos = 0;
        while ((pos = result.find(pair.first, pos)) != std::string::npos) {
            result.replace(pos, pair.first.length(), pair.second);
            pos += pair.second.length();
        }
    }
    
    return result;
}

/**
 * تصحيح نص قد يحتوي على أحرف عربية معكوسة
 * @param text النص
 * @return النص المصحح
 */
static const char* FixArabic(const char* text) {
    if (!text) return "";
    
    static std::string cached;
    cached = FixArabicText(std::string(text));
    return cached.c_str();
}

/**
 * التحقق من وجود نصوص عربية معكوسة
 * @param text النص
 * @return true إذا كان يحتوي على أخطاء
 */
static bool HasArabicErrors(const std::string& text) {
    for (const auto& pair : arabicCorrectionMap) {
        if (text.find(pair.first) != std::string::npos) {
            return true;
        }
    }
    return false;
}

/**
 * إصلاح جميع النصوص العربية في السياق الحالي
 * يمكن استخدام هذه الدالة في بداية اللعبة
 */
static void InitializeArabicSupport() {
    // يمكن إضافة عمليات تصحيح شاملة هنا
}

} // namespace ArabicFix

// ── Macros للاستخدام السهل ──────────────────────────────────

// تصحيح نص عربي فوراً
#define FIX_ARABIC(text) ArabicFix::FixArabic(text)

// استخدام نص عربي مع التصحيح التلقائي
#define ARABIC(text) ArabicFix::FixArabic(text)

// ── أمثلة على الاستخدام ────────────────────────────────────
/*
// قبل:
TextColored(GREY_GOLD_VEC4, "ﻢﺳﺮﻟﺍ");

// بعد:
TextColored(GREY_GOLD_VEC4, ARABIC("الرسم"));

// أو مباشرة:
TextColored(GREY_GOLD_VEC4, FIX_ARABIC("ﻢﺳﺮﻟﺍ"));
*/
