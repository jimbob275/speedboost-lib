// speedboost.cpp - Gorilla Tag fan game speed boost (BNM, IL2CPP, Unity 2022.2)
// Builds to libspeedboost.so
#include <jni.h>
#include <atomic>
#include <android/log.h>
#include <BNM/Loading.hpp>
#include <BNM/Class.hpp>
#include <BNM/Field.hpp>
#include <BNM/Method.hpp>
#include <BNM/Utils.hpp>

#define TAG "SpeedBoost"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, TAG, __VA_ARGS__)

// ---- config -------------------------------------------------------------
static std::atomic<float> g_boost{8.6f};   // boosted value
static std::atomic<bool>  g_enabled{true}; // toggle

// ---- cached IL2CPP handles ---------------------------------------------
static BNM::Class        g_player;
static BNM::Field<float> g_maxJumpSpeed;
static BNM::Field<float> g_jumpMultiplier;

// original (vanilla) values, captured the first time we see the player
static float g_origMax  = 0.f;
static float g_origMult = 0.f;
static bool  g_haveOrig = false;

void (*old_LateUpdate)(BNM::IL2CPP::Il2CppObject *self);

void new_LateUpdate(BNM::IL2CPP::Il2CppObject *self) {
    if (self) {
        if (!g_haveOrig) {
            g_origMax  = g_maxJumpSpeed[self];
            g_origMult = g_jumpMultiplier[self];
            g_haveOrig = true;
        }
        if (g_enabled) {
            float v = g_boost;
            g_maxJumpSpeed[self]   = v;
            g_jumpMultiplier[self] = v;
        } else {
            g_maxJumpSpeed[self]   = g_origMax;
            g_jumpMultiplier[self] = g_origMult;
        }
    }
    old_LateUpdate(self);
}

static void OnLoaded() {
    // class was renamed between game versions, try both
    g_player = BNM::Class("GorillaLocomotion", "Player");
    if (!g_player.IsValid())
        g_player = BNM::Class("GorillaLocomotion", "GTPlayer");
    if (!g_player.IsValid()) { LOGI("player class not found"); return; }

    g_maxJumpSpeed   = g_player.GetField("maxJumpSpeed");
    g_jumpMultiplier = g_player.GetField("jumpMultiplier");

    auto m = g_player.GetMethod("LateUpdate");
    if (!m.IsValid()) { LOGI("LateUpdate not found"); return; }

    BNM::InvokeHook(m, new_LateUpdate, old_LateUpdate);
    LOGI("hooked, boost=%.2f", g_boost.load());
}

// ---- exports: call these from your button board / C# via P/Invoke ------
extern "C" {
    __attribute__((visibility("default"))) void SpeedBoost_SetEnabled(bool on)  { g_enabled = on; }
    __attribute__((visibility("default"))) void SpeedBoost_Toggle()             { g_enabled = !g_enabled; }
    __attribute__((visibility("default"))) void SpeedBoost_SetValue(float v)    { g_boost = v; }
    __attribute__((visibility("default"))) bool SpeedBoost_IsEnabled()          { return g_enabled; }
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *) {
    JNIEnv *env;
    vm->GetEnv((void **) &env, JNI_VERSION_1_6);
    BNM::Loading::AddOnLoadedEvent(OnLoaded);
    BNM::Loading::TryLoadByJNI(env);
    return JNI_VERSION_1_6;
}
