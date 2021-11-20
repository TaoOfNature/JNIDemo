
#include "include/JNIObject.h"
#include <string>
#include <android/log.h>

#define TAG "object"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,TAG,__VA_ARGS__)

jstring setString(JNIEnv *env, jobject thiz, jstring message) {
    const char *string = env->GetStringUTFChars(message, JNI_FALSE);
    std::string const &cc = std::string(string) + std::string(":jni");
    char const *c = cc.c_str();
    return env->NewStringUTF(c);
}

void setUser(JNIEnv *env, jobject thiz, jobject user) {
    jclass userClass = env->GetObjectClass(user);
    jfieldID nameFieldID = env->GetFieldID(userClass, "name", "Ljava/lang/String;");
    jstring name = (jstring) env->GetObjectField(user, nameFieldID);
    jfieldID ageFieldID = env->GetFieldID(userClass, "age", "I");
    jint age = env->GetIntField(user, ageFieldID);
    jmethodID getAddressMethodID = env->GetMethodID(userClass, "getAddress",
                                                    "()Ljava/lang/String;");
    jstring address = (jstring) env->CallObjectMethod(user, getAddressMethodID);
    const char *cname = env->GetStringUTFChars(name, JNI_FALSE);
    const char *caddress = env->GetStringUTFChars(address, JNI_FALSE);
    int a = (int) age;
    LOGI("%s,%s,%d", cname, caddress, a);
}

jobject getUser(JNIEnv *env, jobject thiz) {
    jclass userClass = env->FindClass("com/amani/jnisdk/struct/User");
    jmethodID constructionID = env->GetMethodID(userClass, "<init>", "(ILjava/lang/String;I)V");
    jobject user = env->NewObject(userClass, constructionID, 31, env->NewStringUTF("shenyang"),
                                  10086);

    jmethodID nameMethodId = env->GetStaticMethodID(userClass, "setName", "(Ljava/lang/String;)V");
    env->CallStaticVoidMethod(userClass, nameMethodId, env->NewStringUTF("djy"));

    return user;
}

void registerListener(JNIEnv *env, jobject thiz, jobject listener) {
    LOGI("%s", "registerListener");
}

void unregisterListener(JNIEnv *env, jobject thiz) {
    LOGI("%s", "unregisterListener");
}

void init(JNIEnv *env, jobject thiz, jobject context) {
    LOGI("%s", "init");
}

void start(JNIEnv *env, jobject thiz) {
    LOGI("%s", "start");
}

void stop(JNIEnv *env, jobject thiz) {
    LOGI("%s", "stop");
}

