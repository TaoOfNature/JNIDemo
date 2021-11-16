package com.amani.jnisdk;

import android.os.RemoteException;

import com.amani.jnisdk.jni.JNIBasicData;
import com.amani.jnisdk.jni.JNIContainer;
import com.amani.jnisdk.jni.JNIObject;

public class JNIServiceBinder extends IJNIAidlInterface.Stub {
    private static final String LIB_NAME = "jnisdk";

    static {
        System.loadLibrary(LIB_NAME);
    }

    private JNIBasicData mBasicData;
    private JNIContainer mContainer;
    private JNIObject mObject;

    public JNIServiceBinder() {
        mBasicData = new JNIBasicData();
        mContainer = new JNIContainer();
        mObject = new JNIObject();
    }

    @Override
    public void basicTypes(int anInt, long aLong, boolean aBoolean, float aFloat, double aDouble, String aString) throws RemoteException {
        mBasicData.setInt(anInt);
    }
}
