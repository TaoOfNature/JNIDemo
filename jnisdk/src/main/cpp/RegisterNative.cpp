
#define LOG_TAG "Register"

#include "include/RegisterNative.h"

extern int registerBasicData(JNIEnv *env);

extern int registerObject(JNIEnv *env);

extern int registerContainer(JNIEnv *env);

jint JNI_OnLoad(JavaVM *vm, void *reserved) {
    LOGE("%s", "JNI_OnLoad");
    JNIEnv *env = nullptr;
    jint result = JNI_ERR;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
        LOGE("ERROR: GetEnv failed\n");
        goto bail;
    }
    assert(env != NULL);

    if (registerBasicData(env) < 0) {
        LOGE("ERROR: BasicData native registration failed");
        goto bail;
    }

    if (registerObject(env) < 0) {
        LOGE("ERROR: Object native registration failed");
        goto bail;
    }

    if (registerContainer(env) < 0) {
        LOGE("ERROR: Container native registration failed");
        goto bail;
    }
    result = JNI_VERSION_1_6;

    bail:
    return result;
}

int RegisterNative::registerNativeMethods(JNIEnv *env, const char *name, JNINativeMethod *method,
                                          int size) {
    jclass clazz = env->FindClass(name);
    return env->RegisterNatives(clazz, method, size);
}
