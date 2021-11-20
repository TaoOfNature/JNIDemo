//
// Created by djy on 2021/11/21.
//
#include <jni.h>
#include <android/log.h>
#include <cassert>
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef LOG_TAG
#define LOG_TAG "Register"
#endif

#ifndef LOGE
#define LOGE(...) ((void)ALOG(LOG_ERROR, LOG_TAG, __VA_ARGS__))
#endif

#ifndef ALOG
#define ALOG(priority, tag, ...) \
    LOG_PRI(ANDROID_##priority, tag, __VA_ARGS__)
#endif

#ifndef LOG_PRI
#define LOG_PRI(priority, tag, ...) \
    __android_log_print(priority, tag, __VA_ARGS__)
#endif

#ifdef __cplusplus
}
#endif

#ifndef NELEM
#define NELEM(x) ((int) (sizeof(x) / sizeof((x)[0])))
#endif

class RegisterNative {
public:
    static int
    registerNativeMethods(JNIEnv *env, const char *name, JNINativeMethod *method, int size);

    /** return a pointer to the JNIEnv pointer for this thread */
    static JNIEnv *getJNIEnv();

private:
    /* JNI JavaVM pointer */
    static JavaVM *mJavaVM;
};
