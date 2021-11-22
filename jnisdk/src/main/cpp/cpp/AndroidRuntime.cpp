
#define LOG_TAG "Register"

#include "../include/AndroidRuntime.h"

extern int registerBasicData(JNIEnv *env);

extern int registerObject(JNIEnv *env);

extern int registerContainer(JNIEnv *env);

extern int registerMedia(JNIEnv *env);

jint JNI_OnLoad(JavaVM *vm, void *reserved) {
    LOGE("JNI_OnLoad");
    AndroidRuntime::setJavaVM(vm);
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

    if (registerMedia(env) < 0) {
        LOGE("ERROR: Media native registration failed");
        goto bail;
    }

    result = JNI_VERSION_1_6;

    bail:
    return result;
}

extern void unregisterBasicData();

extern void unregisterObject();

extern void unregisterContainer();

extern void unregisterMedia();

void JNI_OnUnload(JavaVM *vm, void *reserved) {
    LOGE("JNI_OnUnload");
    unregisterBasicData();
    unregisterObject();
    unregisterContainer();
    unregisterMedia();
}

int AndroidRuntime::registerNativeMethods(JNIEnv *env, const char *name, JNINativeMethod *method,
                                          int size) {
    jclass clazz = env->FindClass(name);
    return env->RegisterNatives(clazz, method, size);
}

JavaVM *AndroidRuntime::mJavaVM = nullptr;

void AndroidRuntime::setJavaVM(JavaVM *javaVM) {
    mJavaVM = javaVM;
}

JNIEnv *AndroidRuntime::getJNIEnv() {
    JNIEnv *env;
    assert(mJavaVM != nullptr);

    if (mJavaVM->GetEnv((void **) &env, JNI_VERSION_1_6) != JNI_OK)
        return nullptr;
    return env;
}
