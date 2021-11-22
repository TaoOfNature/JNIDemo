#define LOG_TAG "JNIObject"

#include "../include/AndroidRuntime.h"
#include "../include/Objects.h"

Objects *mObject = nullptr;
using namespace std;

jstring setString(JNIEnv *env, jobject thiz, jstring message) {
    const char *msg = env->GetStringUTFChars(message, JNI_FALSE);
    string cMessage = mObject->setString(string(msg));
    char const *c = cMessage.c_str();
    return env->NewStringUTF(c);
}

void setUser(JNIEnv *env, jobject thiz, jobject user) {

    jclass userClass = env->GetObjectClass(user);
    jfieldID nameFieldID = env->GetFieldID(userClass, "name", "Ljava/lang/String;");
    jstring name = (jstring) env->GetObjectField(user, nameFieldID);
    jfieldID ageFieldID = env->GetFieldID(userClass, "age", "I");
    int age = env->GetIntField(user, ageFieldID);
    jmethodID getAddressMethodID = env->GetMethodID(userClass, "getAddress",
                                                    "()Ljava/lang/String;");
    jmethodID getCountMethodID = env->GetMethodID(userClass, "getCount", "()I");
    int count = env->CallIntMethod(user, getCountMethodID);
    jstring address = (jstring) env->CallObjectMethod(user, getAddressMethodID);
    const char *cname = env->GetStringUTFChars(name, JNI_FALSE);
    const char *caddress = env->GetStringUTFChars(address, JNI_FALSE);

    User cUser;
    cUser.name = string(cname);
    cUser.address = string(caddress);
    cUser.age = age;
    cUser.count = count;
    mObject->setUser(cUser);
}

jobject getUser(JNIEnv *env, jobject thiz) {
    const User cUser = mObject->getUser();

    jclass userClass = env->FindClass("com/amani/jnisdk/struct/User");
    jmethodID constructionID = env->GetMethodID(userClass, "<init>", "(ILjava/lang/String;I)V");
    jobject user = env->NewObject(userClass, constructionID, cUser.age,
                                  env->NewStringUTF(cUser.address.c_str()),
                                  cUser.count);

    jmethodID nameMethodId = env->GetStaticMethodID(userClass, "setName", "(Ljava/lang/String;)V");
    env->CallStaticVoidMethod(userClass, nameMethodId, env->NewStringUTF(cUser.name.c_str()));
    return user;
}

jobject mListener = nullptr;

void registerListener(JNIEnv *env, jobject thiz, jobject listener) {
    LOGE("%s", "registerListener");
    if (mListener) {
        mListener = env->NewGlobalRef(listener);
    }
}

void unregisterListener(JNIEnv *env, jobject thiz) {
    LOGE("%s", "unregisterListener");
    if (mListener != nullptr) {
        AndroidRuntime::getJNIEnv()->DeleteGlobalRef(mListener);
    }
}

void init(JNIEnv *env, jobject thiz, jobject context) {
    LOGE("%s", "init");
    if (mListener != nullptr) {
        JNIEnv *jniEnv = AndroidRuntime::getJNIEnv();
        jclass listenerClass = jniEnv->GetObjectClass(mListener);

        jmethodID pId = jniEnv->GetMethodID(listenerClass, "onInitDone", "()V");
        jniEnv->CallVoidMethod(mListener, pId);
    }
}

void start(JNIEnv *env, jobject thiz) {
    LOGE("%s", "start");
    if (mListener) {
        JNIEnv *jniEnv = AndroidRuntime::getJNIEnv();
        jclass listenerClass = jniEnv->GetObjectClass(mListener);

        jmethodID pId = jniEnv->GetMethodID(listenerClass, "onStartDone", "()V");
        jniEnv->CallVoidMethod(mListener, pId);
    }
}

void stop(JNIEnv *env, jobject thiz) {
    LOGE("%s", "stop");
    if (mListener) {
        JNIEnv *jniEnv = AndroidRuntime::getJNIEnv();
        jclass listenerClass = jniEnv->GetObjectClass(mListener);

        jmethodID pId = jniEnv->GetMethodID(listenerClass, "onStopDone", "()V");
        jniEnv->CallVoidMethod(mListener, pId);
    }
}


static JNINativeMethod methodsObject[] = {
        {"setString",          "(Ljava/lang/String;)Ljava/lang/String;",            (void *) setString},
        {"setUser",            "(Lcom/amani/jnisdk/struct/User;)V",                 (void *) setUser},
        {"getUser",            "()Lcom/amani/jnisdk/struct/User;",                  (void *) getUser},
        {"registerListener",   "(Lcom/amani/jnisdk/listener/IJNIObjectListener;)V", (void *) registerListener},
        {"unregisterListener", "()V",                                               (void *) unregisterListener},
        {"init",               "(Landroid/content/Context;)V",                      (void *) init},
        {"start",              "()V",                                               (void *) start},
        {"stop",               "()V",                                               (void *) stop},
};

int registerObject(JNIEnv *env) {
    mObject = new Objects();
    return AndroidRuntime::registerNativeMethods(env, "com/amani/jnisdk/jni/JNIObject",
                                                 methodsObject, NELEM(methodsObject));
}

void unregisterObject() {
    delete mObject;
}

