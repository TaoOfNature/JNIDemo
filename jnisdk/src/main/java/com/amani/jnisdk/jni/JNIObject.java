package com.amani.jnisdk.jni;

import android.content.Context;

import com.amani.jnisdk.listener.IJNIObjectListener;
import com.amani.jnisdk.struct.User;

public class JNIObject {

    public native String setString(String mssage);

    public native void setUser(User user);

    public native User getUser();

    public native void registerListener(IJNIObjectListener listener);

    public native void unregisterListener();

    public native void init(Context context);

    public native void start();

    public native void stop();
}
