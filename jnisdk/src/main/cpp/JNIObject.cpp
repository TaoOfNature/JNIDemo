#define LOG_TAG "object"
#include "include/RegisterNative.h"

class JniObject {
public:
    JniObject(JNIEnv *env);

    ~JniObject();

    JNIEnv *getJNIEnv();

    jobject getListener();

    void registerListener(JNIEnv *env, jobject listener);

private:
    JavaVM *javaVM;

    jobject mListener;
};

JniObject *mJniObject = nullptr;

JniObject::JniObject(JNIEnv *env) {
    env->GetJavaVM(&javaVM);
}

JniObject::~JniObject() {
    getJNIEnv()->DeleteGlobalRef(mListener);
}

JNIEnv *JniObject::getJNIEnv() {
    JNIEnv *env;
    if (javaVM->GetEnv((void **) &env, JNI_VERSION_1_6) != JNI_OK)
        return nullptr;
    return env;
}

jobject JniObject::getListener() {
    return mListener;
}

void JniObject::registerListener(JNIEnv *env, jobject listener) {
    mListener = env->NewGlobalRef(listener);
}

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
    LOGE("%s,%s,%d", cname, caddress, a);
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
    LOGE("%s", "registerListener");
    if (mJniObject == nullptr) {
        mJniObject = new JniObject(env);
        mJniObject->registerListener(env, listener);
    }
}

void unregisterListener(JNIEnv *env, jobject thiz) {
    LOGE("%s", "unregisterListener");
    if (mJniObject != nullptr) {
        delete mJniObject;
    }
}

void init(JNIEnv *env, jobject thiz, jobject context) {
    LOGE("%s", "init");
    JNIEnv *jniEnv = mJniObject->getJNIEnv();
    jobject listener = mJniObject->getListener();
    jclass listenerClass = jniEnv->GetObjectClass(listener);

    jmethodID pId = jniEnv->GetMethodID(listenerClass, "onInitDone", "()V");
    jniEnv->CallVoidMethod(listener, pId);
}

void start(JNIEnv *env, jobject thiz) {
    LOGE("%s", "start");
    JNIEnv *jniEnv = mJniObject->getJNIEnv();
    jobject listener = mJniObject->getListener();
    jclass listenerClass = jniEnv->GetObjectClass(listener);

    jmethodID pId = jniEnv->GetMethodID(listenerClass, "onStartDone", "()V");
    jniEnv->CallVoidMethod(listener, pId);
}

void stop(JNIEnv *env, jobject thiz) {
    LOGE("%s", "stop");
    JNIEnv *jniEnv = mJniObject->getJNIEnv();
    jobject listener = mJniObject->getListener();
    jclass listenerClass = jniEnv->GetObjectClass(listener);

    jmethodID pId = jniEnv->GetMethodID(listenerClass, "onStopDone", "()V");
    jniEnv->CallVoidMethod(listener, pId);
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
    return RegisterNative::registerNativeMethods(env, "com/amani/jnisdk/jni/JNIObject",
                                                 methodsObject, NELEM(methodsObject));
}

