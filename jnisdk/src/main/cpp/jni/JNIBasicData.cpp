//
// Created by djy on 2021/11/15.
//
#define LOG_TAG "jniBasicData"

#include "../include/AndroidRuntime.h"
#include "../include/BasicData.h"


BasicData *mBasicData = nullptr;

jbyte setByte(JNIEnv *env, jobject thiz, jbyte nunmer) {
    return mBasicData->setByte(nunmer);
}

jshort setShort(JNIEnv *env, jobject thiz, jshort number) {
    return mBasicData->setShort(number);
}

jint setInt(JNIEnv *env, jobject thiz, jint number) {
    return mBasicData->setInt(number);
}

jlong setLong(JNIEnv *env, jobject thiz, jlong number) {
    return mBasicData->setLong(number);
}

jfloat setFloat(JNIEnv *env, jobject thiz, jfloat number) {
    return mBasicData->setFloat(number);
}

jdouble setDouble(JNIEnv *env, jobject thiz, jdouble number) {
    return mBasicData->setDouble(number);
}

jboolean setBoolean(JNIEnv *env, jobject thiz, jboolean number) {
    return mBasicData->setBoolean(number);
}


JNINativeMethod methodsBasicData[] = {
        {"setByte",    "(B)B", (void *) setByte},
        {"setShort",   "(S)S", (void *) setShort},
        {"setInt",     "(I)I", (void *) setInt},
        {"setLong",    "(J)J", (void *) setLong},
        {"setFloat",   "(F)F", (void *) setFloat},
        {"setDouble",  "(D)D", (void *) setDouble},
        {"setBoolean", "(Z)Z", (void *) setBoolean},

};


int registerBasicData(JNIEnv *env) {
    mBasicData = new BasicData();
    return AndroidRuntime::registerNativeMethods(env, "com/amani/jnisdk/jni/JNIBasicData",
                                                 methodsBasicData, NELEM(methodsBasicData));
}

void unregisterBasicData() {
    delete mBasicData;
}


