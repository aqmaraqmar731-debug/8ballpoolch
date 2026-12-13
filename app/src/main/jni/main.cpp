#include "include/includes.h"
#include "include/hook.h"

#include <android/log.h>
#include <stdint.h>
#include <jni.h>

#include "include/input.h"
#include "include/java.h"

#include "include/obfuscation.h"

#include "include/manual_dlsym.h"
#include "include/random_defs.h"

#include "menu.h"

std::atomic<long long> g_ExpiryTime{0};

JavaVM* VM = nullptr;

static bool QpOpenExternalUrl(const std::string& url) {
    if (url.rfind("https://", 0) != 0 || url.size() > 2048) return false;
    JNIEnv* env = GetJNIEnv();
    if (!env) return false;

    jclass threadClass = env->FindClass("android/app/ActivityThread");
    if (!threadClass) { if (env->ExceptionCheck()) env->ExceptionClear(); return false; }
    jmethodID currentApp = env->GetStaticMethodID(threadClass, "currentApplication", "()Landroid/app/Application;");
    if (!currentApp) { if (env->ExceptionCheck()) env->ExceptionClear(); env->DeleteLocalRef(threadClass); return false; }
    jobject app = env->CallStaticObjectMethod(threadClass, currentApp);
    if (env->ExceptionCheck() || !app) {
        if (env->ExceptionCheck()) env->ExceptionClear();
        env->DeleteLocalRef(threadClass);
        return false;
    }

    jclass uriClass = env->FindClass("android/net/Uri");
    jclass intentClass = env->FindClass("android/content/Intent");
    jclass contextClass = env->FindClass("android/content/Context");
    if (!uriClass || !intentClass || !contextClass) {
        if (env->ExceptionCheck()) env->ExceptionClear();
        if (uriClass) env->DeleteLocalRef(uriClass);
        if (intentClass) env->DeleteLocalRef(intentClass);
        if (contextClass) env->DeleteLocalRef(contextClass);
        env->DeleteLocalRef(app);
        env->DeleteLocalRef(threadClass);
        return false;
    }
    jmethodID parse = env->GetStaticMethodID(uriClass, "parse", "(Ljava/lang/String;)Landroid/net/Uri;");
    jmethodID ctor = env->GetMethodID(intentClass, "<init>", "(Ljava/lang/String;Landroid/net/Uri;)V");
    jmethodID addFlags = env->GetMethodID(intentClass, "addFlags", "(I)Landroid/content/Intent;");
    jmethodID startActivity = env->GetMethodID(contextClass, "startActivity", "(Landroid/content/Intent;)V");
    bool opened = false;
    if (parse && ctor && addFlags && startActivity) {
        jstring urlValue = env->NewStringUTF(url.c_str());
        jstring actionValue = env->NewStringUTF("android.intent.action.VIEW");
        jobject uri = env->CallStaticObjectMethod(uriClass, parse, urlValue);
        jobject intent = uri ? env->NewObject(intentClass, ctor, actionValue, uri) : nullptr;
        if (intent) {
            env->CallObjectMethod(intent, addFlags, 0x10000000); // FLAG_ACTIVITY_NEW_TASK
            env->CallVoidMethod(app, startActivity, intent);
            opened = !env->ExceptionCheck();
        }
        if (env->ExceptionCheck()) env->ExceptionClear();
        if (intent) env->DeleteLocalRef(intent);
        if (uri) env->DeleteLocalRef(uri);
        if (urlValue) env->DeleteLocalRef(urlValue);
        if (actionValue) env->DeleteLocalRef(actionValue);
    } else if (env->ExceptionCheck()) {
        env->ExceptionClear();
    }
    env->DeleteLocalRef(contextClass);
    env->DeleteLocalRef(intentClass);
    env->DeleteLocalRef(uriClass);
    env->DeleteLocalRef(app);
    env->DeleteLocalRef(threadClass);
    return opened;
}

static void QpHandleSystemPanelAction(QpSystemPanelAction action) {
    if (action == QP_SYSTEM_ACTION_REFRESH_STATUS) {
        QpRemotePanelRefreshNow();
        return;
    }
    const QpRemotePanelSnapshot remote = QpGetRemotePanelSnapshot();
    if (action == QP_SYSTEM_ACTION_REQUEST_UPDATE) {
        QpOpenExternalUrl(remote.updateUrl);
    } else if (action == QP_SYSTEM_ACTION_OPEN_UPDATES_CHANNEL) {
        const std::string channel = remote.telegramChannel.empty() ? "https://t.me/WATANEEngine" : remote.telegramChannel;
        QpOpenExternalUrl(channel);
    }
}

DEFINES(int32_t, setActiveVisualCue, ptr arg1) {
    sharedGameManager = arg1;
    // LOGI("GameManager %p", arg1);
    return _setActiveVisualCue(arg1);
}

void __HOOKS__() {
    LOGI("__HOOKS__");

    HOOK(libmain + O(0x2d911e0), setActiveVisualCue); // to get sharedGameManager
    // HOOK(libmain + 0x368b390, STRUE); // isVIPFeatureActive
    // HOOK(libmain + 0x358fdc4, STRUE); // isPayingUser
    HOOK(libmain + O(0x3068c94), StartMatch); // required for AutoQueue: resolves _StartMatch, no offset change

    // HOOK(libmain + 0x390cd80, convertToGL);
    // HOOK(libmain + 0x390cfd4, convertToUI);
    // HOOK(libmain + 0x2b1bb3c, FUN_02b1bb3c);
    // HOOK(libmain + 0x2b1bfc0, _FUN_02b1bfc0);
    // HOOK(libmain + 0x392376c, convertTouchToNodeSpace);

    // HOOKS("libEGL.so", "eglSwapBuffers", Draw);
    xhook_clear();
    xhook_register(O(".*/com.miniclip.eightballpool/.*"), O("eglSwapBuffers"), (void*)Draw, (void**)&_Draw);
    if (xhook_refresh(0)) LOGI("xhook_refresh failed");
}

void __1__() {
    LOGI("LIB LOADED SUCCESSFULLY");

    sleep(2);

    PACKAGE_NAME = string(getcmdline());
    LOGI("cmdline: %s", PACKAGE_NAME.c_str());
    
    __IMGUI__();

    sleep(10);
    libmain = get8BPbase();
    LOGI("libmain: %p", libmain);

    __HOOKS__();
    __INPUT__();

    setup_global_segv_handler();
    SetupSignalTraceHandler();
    
    LOGI("RETURNING NOW MY GODDY GOD");
}


#include "mod/kill.h"
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved) {
    LOGI("JNI_OnLoad");
    VM = vm;
    QpSetSystemPanelActionHandler(QpHandleSystemPanelAction);
    QpRemotePanelStart();

    CALL(0);
    
    pthread(__1__);

    return JNI_VERSION_1_6;
}

extern "C" JNIEXPORT void JNICALL Java_android_service_SurfaceView_onSendConfig(JNIEnv* env, jobject thiz, jstring key, jstring value) {
    const char* k = env->GetStringUTFChars(key, nullptr);
    const char* v = env->GetStringUTFChars(value, nullptr);
    
    bool isOn = (v[0] == '1');
    
    if (strcmp(k, "ESP::LINES") == 0) {
        persistent_bool[O("bESP_DrawPredictionLine")] = isOn;
    } else if (strcmp(k, "ESP::POCKETS") == 0) {
        persistent_bool[O("bESP_DrawPockets")] = isOn;
    } else if (strcmp(k, "ESP::STATES") == 0) {
        persistent_bool[O("bESP_DrawPocketsShotState")] = isOn;
    } else if (strcmp(k, "AUTO::PLAY") == 0) {
        persistent_bool[O("bAutoPlay")] = isOn;
    } else if (strcmp(k, "AUTO::QUEUE") == 0) {
        persistent_bool[O("bAutoQueue")] = isOn;
    }
    
    save_persistence();
    
    env->ReleaseStringUTFChars(key, k);
    env->ReleaseStringUTFChars(value, v);
}

extern "C" JNIEXPORT void JNICALL Java_android_service_SurfaceView_onCanvasDraw(JNIEnv* env, jobject thiz, jobject canvas, jint w, jint h, jfloat d) {
}

extern "C" JNIEXPORT jstring JNICALL Java_android_service_SurfaceView_getExpTime(JNIEnv* env, jobject thiz) {
    return env->NewStringUTF(g_ExpiryTime.load() == 0 ? "N/A" : std::to_string(g_ExpiryTime.load()).c_str());
}

extern "C" JNIEXPORT jboolean JNICALL Java_android_service_SurfaceView_MenuColor(JNIEnv* env, jobject thiz) {
    return (jboolean)(logged_in ? JNI_TRUE : JNI_FALSE);
}
