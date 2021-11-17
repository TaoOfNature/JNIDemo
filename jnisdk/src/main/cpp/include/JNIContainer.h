#include <jni.h>

void setStringArray(JNIEnv *env, jobject thiz, jobjectArray arrays);

void setIntArray(JNIEnv *env, jobject thiz, jintArray arrays);

void setHashMap(JNIEnv *env, jobject thiz, jobject map);

void setHashSet(JNIEnv *env, jobject thiz, jobject set);

void setArrayList(JNIEnv *env, jobject thiz, jobject list);

jobjectArray getStringArray(JNIEnv *env, jobject thiz);

jintArray getIntArray(JNIEnv *env, jobject thiz);

jobject getHashMap(JNIEnv *env, jobject thiz);

jobject getHashSet(JNIEnv *env, jobject thiz);

jobject getArrayList(JNIEnv *env, jobject thiz);
