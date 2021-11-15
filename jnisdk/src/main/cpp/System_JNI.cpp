//
// Created by djy on 2021/11/15.
//
#include <jni.h>
#include "System_JNI.h"

jbyte setByte(JNIEnv *env, jobject thiz, jbyte bunmer){

    return 0;
}

jshort setShort(JNIEnv *env, jobject thiz, jshort bunmer){
    return 0;
}

jint setInt(JNIEnv *env, jobject thiz, jint bunmer){
    return 0;
}

jlong setLong(JNIEnv *env, jobject thiz, jlong bunmer){
    return 0;
}

jfloat setFloat(JNIEnv *env, jobject thiz, jfloat bunmer){
    return 0;
}

jdouble setDouble(JNIEnv *env, jobject thiz, jdouble bunmer){
    return 0;
}

jboolean setBoolean(JNIEnv *env, jobject thiz, jboolean bunmer){
    return false;
}

jstring setString(JNIEnv *env, jobject thiz, jstring bunmer){
    return env->NewStringUTF("beyond");
}

jobjectArray getArray(JNIEnv *env, jobject thiz, jobjectArray arrays) {

    return bjectArray;
}