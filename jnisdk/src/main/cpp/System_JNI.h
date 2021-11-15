//
// Created by djy on 2021/11/15.
//
#include <jni.h>

jbyte setByte(JNIEnv *env, jobject thiz, jbyte bunmer);

jshort setShort(JNIEnv *env, jobject thiz, jshort bunmer);

jint setInt(JNIEnv *env, jobject thiz, jint bunmer);

jlong setLong(JNIEnv *env, jobject thiz, jlong bunmer);

jfloat setFloat(JNIEnv *env, jobject thiz, jfloat bunmer);

jdouble setDouble(JNIEnv *env, jobject thiz, jdouble bunmer);

jboolean setBoolean(JNIEnv *env, jobject thiz, jboolean bunmer);

jstring setString(JNIEnv *env, jobject thiz, jstring bunmer);

jobjectArray getArray(JNIEnv *env, jobject thiz, jobjectArray arrays);


