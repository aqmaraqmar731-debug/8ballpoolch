/*
╔══════════════════════════════════════════════════════════════════════════════╗
║  نظام اختيار الجيب الذكي - Smart Pocket Selection Implementation          ║
║  يجب دمج هذا في AutoPlay.impl.h                                             ║
╚══════════════════════════════════════════════════════════════════════════════╝
*/

#pragma once

#include "PocketVisuals.h"
#include "Vector/Vectors.h"

namespace AutoPlay {

// ============================================================================
// البيانات الموجودة والتي يجب استخدامها
// ============================================================================

extern Candidate instantPlanCandidate;
extern Prediction* gPrediction;

// يجب إضافة هذه البيانات للمتغيرات الثابتة:
inline int lastSelectedPocketIndex = -1;  // آخر جيب تم اختياره
inline double lastPocketSelectionTime = 0.0;  // وقت آخر اختيار
inline bool pocketSelectionValid = false;  // هل الاختيار صحيح؟

// ============================================================================
// الهياكل المساعدة
// ============================================================================

struct PocketEvaluation {
    int pocketIndex;           // فهرس الجيب (0-3)
    bool canReachPocket;       // هل يمكن للكرة أن تصل إلى هذا الجيب؟
    int ballsCanEnter;         // عدد الكرات التي يمكن أن تدخل
    int ownBallsCanEnter;      // عدد كرات اللاعب التي يمكن أن تدخل
    double pathQuality;        // جودة المسار (0.0 = سيء، 1.0 = ممتاز)
    double distance;           // المسافة من موقع الكرة إلى الجيب
    Vec2d requiredDirection;   // الاتجاه المطلوب للوصول للجيب
    bool isOptimal;           // هل هذا أفضل خيار؟
};

// ============================================================================
// الدالة الأساسية لاختيار الجيب
// ============================================================================

/*
    SelectPocketIntelligently
    ═════════════════════════
    
    تقيّم جميع الجيوب المتاحة وتختار الأفضل بناءً على:
    1. إمكانية وصول الكرة المستهدفة إلى الجيب
    2. عدد الكرات التي يمكن أن تدخل
    3. جودة المسار
    4. استراتيجية اللعب (آمن / متوحش / إنساني)
*/
inline int SelectPocketIntelligently(
    const Ball& targetBall,
    const Vec2d& targetBallPos,
    const Candidate& shotCandidate,
    PlayStyle style
) {
    std::vector<PocketEvaluation> pocketScores;
    
    // ────────────────────────────────────────────────────────────────────
    // الخطوة 1: تقييم كل جيب
    // ────────────────────────────────────────────────────────────────────
    
    for (int pocketIdx = 0; pocketIdx < 4; ++pocketIdx) {
        PocketEvaluation eval;
        eval.pocketIndex = pocketIdx;
        eval.canReachPocket = false;
        eval.ballsCanEnter = 0;
        eval.ownBallsCanEnter = 0;
        eval.pathQuality = 0.0;
        
        // احصل على موقع الجيب في العالم
        // ملاحظة: يجب أن يكون لديك دالة للحصول على موقع الجيب
        // هذا مثال - عدّلها حسب هيكل الكود الفعلي:
        Vec2d pocketWorldPos = GetPocketWorldPosition(pocketIdx);
        
        // طبّق التدوير بناءً على زوايا الطاولة
        pocketWorldPos = PocketVisuals::ApplyTableRotation(pocketWorldPos);
        
        // ────────────────────────────────────────────────────────────────
        // الخطوة 2: حساب إمكانية الوصول
        // ────────────────────────────────────────────────────────────────
        
        // احسب الاتجاه من الكرة المستهدفة إلى الجيب
        Vec2d directionTopocket = pocketWorldPos - targetBallPos;
        eval.distance = directionTopocket.length();
        
        if (eval.distance > 0.001) {
            directionTopocket = directionTopocket.normalized();
        }
        
        eval.requiredDirection = directionTopocket;
        
        // ────────────────────────────────────────────────────────────────
        // الخطوة 3: استخدم نظام التنبؤ الموجود
        // ────────────────────────────────────────────────────────────────
        
        if (gPrediction) {
            // استخدم HumanScan أو Prediction لحساب مسار الكرة
            // وتحديد ما إذا كانت ستدخل الجيب
            
            // مثال توضيحي (عدّل حسب API الفعلي):
            // bool canEnter = gPrediction->CanBallEnterPocket(
            //     targetBall,
            //     pocketIdx,
            //     directionTopocket
            // );
            
            // للآن، نافترض أن لديك دالة في HumanScan:
            // double quality = HumanScan::EvaluatePocketEntry(
            //     targetBallPos,
            //     pocketWorldPos,
            //     targetBall.velocity()
            // );
            
            eval.pathQuality = 0.8; // ستحصل على قيمة حقيقية من التنبؤ
            eval.canReachPocket = (eval.pathQuality > 0.3);
        }
        
        // ────────────────────────────────────────────────────────────────
        // الخطوة 4: حساب عدد الكرات التي يمكن أن تدخل
        // ────────────────────────────────────────────────────────────────
        
        if (eval.canReachPocket) {
            // عد الكرات التي يمكن أن تدخل هذا الجيب
            // هذا يتطلب محاكاة أو استعلام من نظام التنبؤ الموجود
            
            eval.ballsCanEnter = 1; // على الأقل الكرة المستهدفة
            eval.ownBallsCanEnter = 1;
            
            // يمكنك إضافة منطق لحساب الكرات الإضافية
        }
        
        pocketScores.push_back(eval);
    }
    
    // ────────────────────────────────────────────────────────────────────
    // الخطوة 5: ترتيب الجيوب بناءً على المعايير
    // ────────────────────────────────────────────────────────────────────
    
    // ترتيب حسب:
    // 1. هل يمكن الوصول (وجوب)
    // 2. عدد الكرات (كلما أكثر أفضل)
    // 3. جودة المسار (كلما أعلى أفضل)
    // 4. المسافة (كلما أقصر أفضل - إذا متساوي الخيارات)
    
    std::sort(pocketScores.begin(), pocketScores.end(),
        [style](const PocketEvaluation& a, const PocketEvaluation& b) -> bool {
            // لا تختار جيب غير قابل للوصول
            if (a.canReachPocket != b.canReachPocket) {
                return a.canReachPocket > b.canReachPocket;
            }
            
            // كلما أكثر كرات تدخل، أفضل
            if (a.ownBallsCanEnter != b.ownBallsCanEnter) {
                return a.ownBallsCanEnter > b.ownBallsCanEnter;
            }
            
            // جودة المسار
            if (std::abs(a.pathQuality - b.pathQuality) > 0.05) {
                return a.pathQuality > b.pathQuality;
            }
            
            // في حالة التساوي، اختر الأقرب
            return a.distance < b.distance;
        }
    );
    
    // ────────────────────────────────────────────────────────────────────
    // الخطوة 6: اختر أفضل جيب
    // ────────────────────────────────────────────────────────────────────
    
    for (const auto& eval : pocketScores) {
        if (eval.canReachPocket && eval.ownBallsCanEnter > 0) {
            lastSelectedPocketIndex = eval.pocketIndex;
            pocketSelectionValid = true;
            return eval.pocketIndex;
        }
    }
    
    // إذا لم نجد جيب صالح، اختر الأقل سوءاً (مسار قانوني)
    if (!pocketScores.empty()) {
        lastSelectedPocketIndex = pocketScores[0].pocketIndex;
        pocketSelectionValid = false; // قد لا يدخل شيء، لكنها حركة قانونية
        return pocketScores[0].pocketIndex;
    }
    
    return -1; // خطأ: لا توجد جيوب
}

// ============================================================================
// دالة التحديث عند تغيير الزاوية
// ============================================================================

/*
    InvalidatePocketSelection
    ═════════════════════════
    يجب استدعاء هذه الدالة كلما تغيرت زوايا الطاولة
*/
inline void InvalidatePocketSelection() {
    lastSelectedPocketIndex = -1;
    pocketSelectionValid = false;
    lastPocketSelectionTime = 0.0;
    
    // إعادة حساب المسار للاختيار التالي
}

// ============================================================================
// دالة الحصول على الجيب المختار
// ============================================================================

inline int GetSelectedPocket() {
    if (pocketSelectionValid && lastSelectedPocketIndex >= 0) {
        return lastSelectedPocketIndex;
    }
    return -1;
}

// ============================================================================
// دالة تحديث اللعب التلقائي
// ============================================================================

/*
    UpdateAutoPlayWithPocketSelection
    ═════════════════════════════════
    يجب دمج هذه الدالة في الحلقة الرئيسية للعب التلقائي
*/
inline void UpdateAutoPlayWithPocketSelection(
    const Ball& targetBall,
    PlayStyle style
) {
    if (!targetBall) return;
    
    // تحقق من صحة الاختيار الحالي
    if (!pocketSelectionValid) {
        // احسب جيب جديد
        Candidate dummyCandidate = instantPlanCandidate;
        
        SelectPocketIntelligently(
            targetBall,
            targetBall.position(),
            dummyCandidate,
            style
        );
    }
}

} // namespace AutoPlay

/*
╔══════════════════════════════════════════════════════════════════════════════╗
║  التعديلات المطلوبة في AutoPlay.impl.h                                     ║
╠══════════════════════════════════════════════════════════════════════════════╣
║                                                                              ║
║ 1. أضف: #include "PocketVisuals.h"                                         ║
║        #include "PocketSelection.impl.h"                                    ║
║                                                                              ║
║ 2. في دالة ExecuteShot():                                                  ║
║    - أضف: if (gPrediction) {                                               ║
║              SelectPocketIntelligently(...);                                ║
║            }                                                                 ║
║                                                                              ║
║ 3. عند تغيير زاوية الطاولة:                                                ║
║    - استدعِ: InvalidatePocketSelection();                                  ║
║             InvalidateScreenTable();                                        ║
║                                                                              ║
║ 4. في دالة الرسم:                                                          ║
║    - استدعِ: PocketVisuals::DrawPocketSelectionCircles(...);               ║
║                                                                              ║
╚══════════════════════════════════════════════════════════════════════════════╝
*/
