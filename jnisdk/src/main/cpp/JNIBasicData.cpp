//
// Created by djy on 2021/11/15.
//
#include "include/JNIBasicData.h"
#include <string>
#include <android/log.h>

#define TAG "system"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,TAG,__VA_ARGS__)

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

jstring setString(JNIEnv *env, jobject thiz, jstring message) {
    const char *string = env->GetStringUTFChars(message, JNI_FALSE);
    std::string const &cc = std::string(string) + std::string(":jni");
    char const *c = cc.c_str();
    return env->NewStringUTF(c);
}

jobjectArray getArray(JNIEnv *env, jobject thiz, jobjectArray arrays) {
    jsize len = env->GetArrayLength(arrays);

    char *pstr[len];
    for (int i = 0; i < len; ++i) {
        jstring str = static_cast<jstring>(env->GetObjectArrayElement(arrays, i));
        char *chars = (char *) env->GetStringUTFChars(str, JNI_FALSE);
        std::string str1 = std::string(chars) + std::string(":jni");
        pstr[i] = (char *) str1.c_str();
        env->DeleteLocalRef(str);
    }

    jclass clazz = env->FindClass("java/lang/String");
    jobjectArray array = env->NewObjectArray(len, clazz, env->NewStringUTF(""));
    for (int i = 0; i < len; ++i) {
        jstring pJstring = env->NewStringUTF(pstr[i]);
        env->SetObjectArrayElement(array, i, pJstring);
        env->DeleteLocalRef(pJstring);
    }

    return array;
}

jintArray getIntArray(JNIEnv *env, jobject thiz, jintArray arrays) {
    jsize len = env->GetArrayLength(arrays);
    jintArray jIntArray = env->NewIntArray(len);
    int *arr[len];
    for (int i = 0; i < len; ++i) {
        jint *pInt = env->GetIntArrayElements(arrays, JNI_FALSE);
        arr[i] = pInt + 1;
    }
    env->SetIntArrayRegion(jIntArray, 0, len, (jint *) arr);
    return jIntArray;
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
    jmethodID constructionID = env->GetMethodID(userClass, "<init>", "()V");
    jobject user = env->NewObject(userClass, constructionID);
//    env->GetMethodID()
    return user;
}