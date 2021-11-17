
#include <jni.h>
#include <android/log.h>
#include "include/JNIBasicData.h"
#include "include/JNIContainer.h"
#include "include/JNIObject.h"

#define TAG "Register"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,TAG,__VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR,TAG,__VA_ARGS__)

JNINativeMethod methodsBasicData[] = {
        {"setByte",    "(B)B", (void *) setByte},
        {"setShort",   "(S)S", (void *) setShort},
        {"setInt",     "(I)I", (void *) setInt},
        {"setLong",    "(J)J", (void *) setLong},
        {"setFloat",   "(F)F", (void *) setFloat},
        {"setDouble",  "(D)D", (void *) setDouble},
        {"setBoolean", "(Z)Z", (void *) setBoolean},

};

JNINativeMethod methodsContainer[] = {
        {"setStringArray", "([Ljava/lang/String;)V", (void *) setStringArray},
        {"setIntArray",    "([I)V",                  (void *) setIntArray},
        {"setHashMap",     "(Ljava/util/Map;)V",     (void *) setHashMap},
        {"setHashSet",     "(Ljava/util/Set;)V",     (void *) setHashSet},
        {"setArrayList",   "(Ljava/util/List;)V",    (void *) setArrayList},
        {"getStringArray", "()[Ljava/lang/String;",  (void *) getStringArray},
        {"getIntArray",    "()[I",                   (void *) getIntArray},
        {"getHashMap",     "()Ljava/util/HashMap;",      (void *) getHashMap},
        {"getHashSet",     "()Ljava/util/HashSet;",      (void *) getHashSet},
        {"getArrayList",   "()Ljava/util/ArrayList;",     (void *) getArrayList},
};

JNINativeMethod methodsObject[] = {
        {"setString",          "(Ljava/lang/String;)Ljava/lang/String;",            (void *) setString},
        {"setUser",            "(Lcom/amani/jnisdk/struct/User;)V",                 (void *) setUser},
        {"getUser",            "()Lcom/amani/jnisdk/struct/User;",                  (void *) getUser},
        {"registerListener",   "(Lcom/amani/jnisdk/listener/IJNIObjectListener;)V", (void *) registerListener},
        {"unregisterListener", "()V",                                               (void *) unregisterListener},
        {"init",               "(Landroid/content/Context;)V",                      (void *) init},
        {"start",              "()V",                                               (void *) start},
        {"stop",               "()V",                                               (void *) stop},
};

void registerNative(JNIEnv *env, const char *name, JNINativeMethod *method, int size) {
    jclass clazz = env->FindClass(name);
    env->RegisterNatives(clazz, method, size);
}

jint JNI_OnLoad(JavaVM *vm, void *reserved) {
    LOGI("%s", "JNI_OnLoad");
    JNIEnv *env = nullptr;
    vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);

    if (env != nullptr) {
        registerNative(env, "com.amani.jnisdk.jni.JNIBasicData", methodsBasicData,
                       sizeof(methodsBasicData) / sizeof(JNINativeMethod));

        registerNative(env, "com.amani.jnisdk.jni.JNIContainer", methodsContainer,
                       sizeof(methodsContainer) / sizeof(JNINativeMethod));

        registerNative(env, "com.amani.jnisdk.jni.JNIObject", methodsObject,
                       sizeof(methodsObject) / sizeof(JNINativeMethod));
    } else {
        LOGE("%s", "env = nullptr");
    }
    return JNI_VERSION_1_6;
}
