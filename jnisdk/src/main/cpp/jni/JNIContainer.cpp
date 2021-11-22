#define LOG_TAG "jniContainer"
#include "../include/AndroidRuntime.h"

void setStringArray(JNIEnv *env, jobject thiz, jobjectArray arrays) {
    jsize len = env->GetArrayLength(arrays);

    char *pstr[len];
    for (int i = 0; i < len; ++i) {
        jstring str = static_cast<jstring>(env->GetObjectArrayElement(arrays, i));
        char *chars = (char *) env->GetStringUTFChars(str, JNI_FALSE);
        std::string str1 = std::string(chars) + std::string(":jni");
        pstr[i] = (char *) str1.c_str();
        LOGE("%s", pstr[i]);
        env->DeleteLocalRef(str);
    }

}

void setIntArray(JNIEnv *env, jobject thiz, jintArray arrays) {
    jsize len = env->GetArrayLength(arrays);
    int *arr = env->GetIntArrayElements(arrays, JNI_FALSE);
    for (int i = 0; i < len; ++i) {
        LOGE("%d", arr[i]);
    }
}

void setHashMap(JNIEnv *env, jobject thiz, jobject map) {

    jclass mapClass = env->GetObjectClass(map);
    jmethodID entrySetMethodID = env->GetMethodID(mapClass, "entrySet", "()Ljava/util/Set;");
    jobject entrySet = env->CallObjectMethod(map, entrySetMethodID);

    jclass setClass = env->GetObjectClass(entrySet);
    jmethodID iteratorMethodID = env->GetMethodID(setClass, "iterator", "()Ljava/util/Iterator;");
    jobject iterator = env->CallObjectMethod(entrySet, iteratorMethodID);

    jclass iteratorClass = env->GetObjectClass(iterator);
    jmethodID hashNextMethodID = env->GetMethodID(iteratorClass, "hasNext", "()Z");

    while (env->CallBooleanMethod(iterator, hashNextMethodID)) {
        jmethodID nextID = env->GetMethodID(iteratorClass, "next", "()Ljava/util/Map$Entry;");
        jobject next = env->CallObjectMethod(iterator, nextID);

        jclass nextClass = env->GetObjectClass(next);
        jmethodID getkeyMethodID = env->GetMethodID(nextClass, "getKey", "()Ljava/lang/Object;");
        jstring jkey = (jstring) env->CallObjectMethod(next, getkeyMethodID);

        jmethodID getValueMethodID = env->GetMethodID(nextClass, "getValue",
                                                      "()Ljava/lang/Object;");
        jobject user = env->CallObjectMethod(next, getValueMethodID);

        jclass userClass = env->GetObjectClass(user);
        jmethodID getAddressMethodID = env->GetMethodID(userClass, "getAddress",
                                                        "()Ljava/lang/String;");
        jmethodID getNameMethodID = env->GetMethodID(userClass, "getName",
                                                     "()Ljava/lang/String;");
        jstring jaddress = (jstring) env->CallObjectMethod(user, getAddressMethodID);
        jstring jname = (jstring) env->CallObjectMethod(user, getNameMethodID);

        const char *key = env->GetStringUTFChars(jkey, JNI_FALSE);
        const char *address = env->GetStringUTFChars(jaddress, JNI_FALSE);
        const char *name = env->GetStringUTFChars(jname, JNI_FALSE);

        LOGE("%s,%s,%s", key, name, address);
    }
}

void setHashSet(JNIEnv *env, jobject thiz, jobject set) {
    jclass setClass = env->GetObjectClass(set);
    jmethodID iteratorMethodID = env->GetMethodID(setClass, "iterator", "()Ljava/util/Iterator;");
    jobject iterator = env->CallObjectMethod(set, iteratorMethodID);

    jclass iteratorClass = env->GetObjectClass(iterator);
    jmethodID hashNextMethodID = env->GetMethodID(iteratorClass, "hasNext", "()Z");

    jmethodID nextID = env->GetMethodID(iteratorClass, "next", "()Ljava/lang/Object;");

    while (env->CallBooleanMethod(iterator, hashNextMethodID)) {
        jstring jnext = (jstring) env->CallObjectMethod(iterator, nextID);

        const char *next = env->GetStringUTFChars(jnext, JNI_FALSE);

        LOGE("%s", next);
    }
}

void setArrayList(JNIEnv *env, jobject thiz, jobject list) {
    jclass listClass = env->GetObjectClass(list);
    jmethodID sizeMethodID = env->GetMethodID(listClass, "size", "()I");
    jint size = env->CallIntMethod(list, sizeMethodID);
    jmethodID getMethodID = env->GetMethodID(listClass, "get", "(I)Ljava/lang/Object;");
    for (int i = 0; i < size; ++i) {
        jstring jvalue = (jstring) env->CallObjectMethod(list, getMethodID, i);
        const char *value = env->GetStringUTFChars(jvalue, JNI_FALSE);
        LOGE("%s", value);
    }
}

jobjectArray getStringArray(JNIEnv *env, jobject thiz) {
    jsize len = 3;

    char *pstr[] = {"amani", "beyond", "djy"};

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
    int arr[] = {1, 2, 3};

    env->SetIntArrayRegion(jIntArray, 0, len, (jint *) arr);
    return jIntArray;
}

jobject getHashMap(JNIEnv *env, jobject thiz) {
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jmethodID constructionID = env->GetMethodID(hashMapClass, "<init>", "()V");
    jobject hashMap = env->NewObject(hashMapClass, constructionID);

    jmethodID putMethodID = env->GetMethodID(hashMapClass, "put",
                                             "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");

    env->CallObjectMethod(hashMap, putMethodID, env->NewStringUTF("amani"),
                          env->NewStringUTF("beyond"));

    return hashMap;
}

jobject getHashSet(JNIEnv *env, jobject thiz) {
    jclass hashSetClass = env->FindClass("java/util/HashSet");
    jmethodID constructionID = env->GetMethodID(hashSetClass, "<init>", "()V");
    jobject hashSet = env->NewObject(hashSetClass, constructionID);
    jmethodID addMethodID = env->GetMethodID(hashSetClass, "add", "(Ljava/lang/Object;)Z");
    env->CallBooleanMethod(hashSet, addMethodID, env->NewStringUTF("amani"));
    env->CallBooleanMethod(hashSet, addMethodID, env->NewStringUTF("beyond"));
    env->CallBooleanMethod(hashSet, addMethodID, env->NewStringUTF("djy"));
    return hashSet;
}

jobject getArrayList(JNIEnv *env, jobject thiz) {
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID constructionID = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject arrayList = env->NewObject(arrayListClass, constructionID);
    jmethodID addMethodID = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    env->CallBooleanMethod(arrayList, addMethodID, env->NewStringUTF("amani"));
    env->CallBooleanMethod(arrayList, addMethodID, env->NewStringUTF("beyond"));
    env->CallBooleanMethod(arrayList, addMethodID, env->NewStringUTF("djy"));
    return arrayList;
}

JNINativeMethod methodsContainer[] = {
        {"setStringArray", "([Ljava/lang/String;)V",  (void *) setStringArray},
        {"setIntArray",    "([I)V",                   (void *) setIntArray},
        {"setHashMap",     "(Ljava/util/Map;)V",      (void *) setHashMap},
        {"setHashSet",     "(Ljava/util/Set;)V",      (void *) setHashSet},
        {"setArrayList",   "(Ljava/util/List;)V",     (void *) setArrayList},
        {"getStringArray", "()[Ljava/lang/String;",   (void *) getStringArray},
        {"getIntArray",    "()[I",                    (void *) getIntArray},
        {"getHashMap",     "()Ljava/util/HashMap;",   (void *) getHashMap},
        {"getHashSet",     "()Ljava/util/HashSet;",   (void *) getHashSet},
        {"getArrayList",   "()Ljava/util/ArrayList;", (void *) getArrayList},
};


int registerContainer(JNIEnv *env) {
    return AndroidRuntime::registerNativeMethods(env, "com/amani/jnisdk/jni/JNIContainer",
                                                 methodsContainer, NELEM(methodsContainer));
}

void unregisterContainer(){

}
