
#include <jni.h>
#include <android/log.h>
#include "include/JNIBasicData.h"

#define TAG "Register"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,TAG,__VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR,TAG,__VA_ARGS__)

JNINativeMethod methods[] = {
        {"setByte",     "(B)B",                                   (void *) setByte},
        {"setShort",    "(S)S",                                   (void *) setShort},
        {"setInt",      "(I)I",                                   (void *) setInt},
        {"setLong",     "(J)J",                                   (void *) setLong},
        {"setFloat",    "(F)F",                                   (void *) setFloat},
        {"setDouble",   "(D)D",                                   (void *) setDouble},
        {"setBoolean",  "(Z)Z",                                   (void *) setBoolean},
        {"setString",   "(Ljava/lang/String;)Ljava/lang/String;",   (void *) setString},
        {"getArray",    "([Ljava/lang/String;)[Ljava/lang/String;", (void *) getArray},
        {"getIntArray", "([I)[I",                                 (void *) getIntArray},
        {"setUser",     "(Lcom/amani/jnisdk/struct/User;)V",       (void *) setUser},
        {"getUser",     "()Lcom/amani/jnisdk/struct/User;",        (void *) getUser},
};

void registerNative(JNIEnv *env, const char *name, JNINativeMethod *method, int size) {
    jclass clazz = env->FindClass(name);
    env->RegisterNatives(clazz, method, size);
}

JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *reserved) {
    LOGI("%s", "JNI_OnLoad");
    JNIEnv *env = nullptr;
    vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);

    if (env != nullptr) {
        registerNative(env, "com.amani.jnisdk.JNIBasicData", methods,
                       sizeof(methods) / sizeof(JNINativeMethod));
    } else {
        LOGE("%s", "env = nullptr");
    }
    return JNI_VERSION_1_6;
}
