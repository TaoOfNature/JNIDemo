#include <jni.h>

jstring setString(JNIEnv *env, jobject thiz, jstring mssage);

void setUser(JNIEnv *env, jobject thiz, jobject user);

jobject getUser(JNIEnv *env, jobject thiz);

void registerListener(JNIEnv *env, jobject thiz, jobject listener);

void unregisterListener(JNIEnv *env, jobject thiz);

void init(JNIEnv *env, jobject thiz, jobject context);

void start(JNIEnv *env, jobject thiz);

void stop(JNIEnv *env, jobject thiz);
