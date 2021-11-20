//
// Created by djy on 2021/11/21.
//
#include <jni.h>
#include <cassert>
#include <string>
#include "Log.h"

#ifndef NELEM
#define NELEM(x) ((int) (sizeof(x) / sizeof((x)[0])))
#endif

class AndroidRuntime {
public:
    static int
    registerNativeMethods(JNIEnv *env, const char *name, JNINativeMethod *method, int size);

    /** return a pointer to the JNIEnv pointer for this thread */
    static JNIEnv *getJNIEnv();

    static void setJavaVM(JavaVM *javaVM);

private:
    /* JNI JavaVM pointer */
    static JavaVM *mJavaVM;
};
