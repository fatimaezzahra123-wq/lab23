#include <jni.h>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <android/log.h>
#include <sys/ptrace.h>
#include <unistd.h>

#define LOG_TAG "ANTI_DEBUG"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// 🔹 Check 1 : Debugger
static bool isBeingTraced() {
    long result = ptrace(PTRACE_TRACEME, 0, 0, 0);
    if (result == -1) {
        LOGE("Debugger detecte");
        return true;
    }
    LOGI("Aucun debugger detecte");
    return false;
}

// 🔹 Check 2 : /proc/self/maps
static bool containsSuspiciousLibraryNames() {
    FILE* maps = fopen("/proc/self/maps", "r");
    if (!maps) {
        LOGW("Impossible d'ouvrir maps");
        return false;
    }

    char line[512];

    while (fgets(line, sizeof(line), maps)) {
        if (strstr(line, "frida") ||
            strstr(line, "xposed") ||
            strstr(line, "gdbserver") ||
            strstr(line, "magisk")) {
            LOGE("Lib suspecte : %s", line);
            fclose(maps);
            return true;
        }
    }

    fclose(maps);
    return false;
}

// 🔥 Fonction principale JNI
extern "C"
JNIEXPORT jboolean JNICALL
Java_projet_ensa_ma_app_lab22_1devel_MainActivity_isDebugDetected(
        JNIEnv* env,
        jobject) {

    if (isBeingTraced() || containsSuspiciousLibraryNames()) {
        return JNI_TRUE;
    }
    return JNI_FALSE;
}

// 🔹 Fonctions LAB 22

extern "C"
JNIEXPORT jstring JNICALL
Java_projet_ensa_ma_app_lab22_1devel_MainActivity_helloFromJNI(
        JNIEnv* env,
        jobject) {
    return env->NewStringUTF("Hello from C++ via JNI !");
}

extern "C"
JNIEXPORT jint JNICALL
Java_projet_ensa_ma_app_lab22_1devel_MainActivity_factorial(
        JNIEnv* env,
        jobject,
        jint n) {

    if (n < 0) return -1;

    long long fact = 1;
    for (int i = 1; i <= n; i++) {
        fact *= i;
    }

    return (jint)fact;
}