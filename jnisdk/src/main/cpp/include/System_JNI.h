//
// Created by djy on 2021/11/15.
//
#include <../jni.h>

jbyte setByte(JNIEnv *env, jobject thiz, jbyte number);

jshort setShort(JNIEnv *env, jobject thiz, jshort number);

jint setInt(JNIEnv *env, jobject thiz, jint number);

jlong setLong(JNIEnv *env, jobject thiz, jlong number);

jfloat setFloat(JNIEnv *env, jobject thiz, jfloat number);

jdouble setDouble(JNIEnv *env, jobject thiz, jdouble number);

jboolean setBoolean(JNIEnv *env, jobject thiz, jboolean number);

jstring setString(JNIEnv *env, jobject thiz, jstring mssage);

jobjectArray getArray(JNIEnv *env, jobject thiz, jobjectArray arrays);

jintArray getIntArray(JNIEnv *env, jobject thiz, jintArray arrays);

void setUser(JNIEnv *env, jobject thiz, jobject user);

jobject getUser(JNIEnv *env, jobject thiz);


