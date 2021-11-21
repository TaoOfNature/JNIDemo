//
// Created by djy on 2021/11/21.
//
#define LOG_TAG "JNIMedia"

#include "include/AndroidRuntime.h"
#include <android/asset_manager_jni.h>

void setAssetManager(JNIEnv *env, jobject thiz, jobject manager) {
    AAssetManager *assetManager = AAssetManager_fromJava(env, manager);
    AAsset *asset = AAssetManager_open(assetManager, "media/config.ini", AASSET_MODE_RANDOM);
    char *buf = (char *) AAsset_getBuffer(asset);
    LOGE("%s", buf);
    AAsset_close(asset);
//    AAssetDir *openDir = AAssetManager_openDir(assetManager, "media");
//    const char *string = AAssetDir_getNextFileName(openDir);
//    LOGE("%s", string);
//    AAssetDir_close(openDir);
}


JNINativeMethod methodsMedia[] = {
        {"setAssetManager", "(Landroid/content/res/AssetManager;)V", (void *) setAssetManager},

};

int registerMedia(JNIEnv *env) {
    return AndroidRuntime::registerNativeMethods(env, "com/amani/jnisdk/jni/JNIMedia",
                                                 methodsMedia, NELEM(methodsMedia));
}
