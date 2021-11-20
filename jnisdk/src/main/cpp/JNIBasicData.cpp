//
// Created by djy on 2021/11/15.
//
#include "include/RegisterNative.h"

jbyte setByte(JNIEnv *env, jobject thiz, jbyte nunmer) {
    char b = nunmer + 1;
    return b;
}

jshort setShort(JNIEnv *env, jobject thiz, jshort number) {
    short b = number + 1;
    return b;
}

jint setInt(JNIEnv *env, jobject thiz, jint number) {
    int b = number + 1;
    return b;
}

jlong setLong(JNIEnv *env, jobject thiz, jlong number) {
    long b = number + 1;
    return b;
}

jfloat setFloat(JNIEnv *env, jobject thiz, jfloat number) {
    float b = number + 1;
    return b;
}

jdouble setDouble(JNIEnv *env, jobject thiz, jdouble number) {
    double b = number + 1;
    return b;
}

jboolean setBoolean(JNIEnv *env, jobject thiz, jboolean number) {
    bool flag = !number;
    return flag;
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
    return RegisterNative::registerNativeMethods(env, "com/amani/jnisdk/jni/JNIBasicData",
                                                 methodsBasicData, NELEM(methodsBasicData));
}



