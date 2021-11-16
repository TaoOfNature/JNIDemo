
#include "include/JNIContainer.h"
#include <string>

void setStringArray(JNIEnv *env, jobject thiz, jobjectArray arrays) {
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

}

void setIntArray(JNIEnv *env, jobject thiz, jintArray arrays) {
    jsize len = env->GetArrayLength(arrays);
    jintArray jIntArray = env->NewIntArray(len);
    int *arr[len];
    for (int i = 0; i < len; ++i) {
        jint *pInt = env->GetIntArrayElements(arrays, JNI_FALSE);
        arr[i] = pInt + 1;
    }
    env->SetIntArrayRegion(jIntArray, 0, len, (jint *) arr);
}

void setHashMap(JNIEnv *env, jobject thiz, jobject map) {

}

void setHashSet(JNIEnv *env, jobject thiz, jobject set) {

}

void setArrayList(JNIEnv *env, jobject thiz, jobject list) {

}

jobjectArray getStringArray(JNIEnv *env, jobject thiz) {
    jsize len = 3;

    char *pstr[len];
//    for (int i = 0; i < len; ++i) {
//        jstring str = static_cast<jstring>(env->GetObjectArrayElement(arrays, i));
//        char *chars = (char *) env->GetStringUTFChars(str, JNI_FALSE);
//        std::string str1 = std::string(chars) + std::string(":jni");
//        pstr[i] = (char *) str1.c_str();
//        env->DeleteLocalRef(str);
//    }

    jclass clazz = env->FindClass("java/lang/String");
    jobjectArray array = env->NewObjectArray(len, clazz, env->NewStringUTF(""));
    for (int i = 0; i < len; ++i) {
        jstring pJstring = env->NewStringUTF(pstr[i]);
        env->SetObjectArrayElement(array, i, pJstring);
        env->DeleteLocalRef(pJstring);
    }

    return array;
}

jintArray getIntArray(JNIEnv *env, jobject thiz) {
    jsize len = 3;
    jintArray jIntArray = env->NewIntArray(len);
    int *arr[len];
//    for (int i = 0; i < len; ++i) {
//        jint *pInt = env->GetIntArrayElements(arrays, JNI_FALSE);
//        arr[i] = pInt + 1;
//    }
    env->SetIntArrayRegion(jIntArray, 0, len, (jint *) arr);
    return jIntArray;
}

jobject getHshMap(JNIEnv *env, jobject thiz) {

    return nullptr;
}

jobject getHashSet(JNIEnv *env, jobject thiz) {

    return nullptr;
}

jobject getArrayList(JNIEnv *env, jobject thiz) {

    return nullptr;
}