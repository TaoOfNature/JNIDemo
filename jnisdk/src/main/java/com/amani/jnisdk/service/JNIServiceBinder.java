package com.amani.jnisdk.service;

import android.content.Context;
import android.os.RemoteCallbackList;
import android.os.RemoteException;
import android.util.Log;

import com.amani.jnisdk.IAidlListener;
import com.amani.jnisdk.IJNIAidlInterface;
import com.amani.jnisdk.jni.JNIBasicData;
import com.amani.jnisdk.jni.JNIContainer;
import com.amani.jnisdk.jni.JNIMedia;
import com.amani.jnisdk.jni.JNIObject;
import com.amani.jnisdk.listener.IJNIObjectListener;
import com.amani.jnisdk.struct.User;

import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class JNIServiceBinder extends IJNIAidlInterface.Stub {
    private static final String TAG = "JNIServiceBinder";

    static {
        System.loadLibrary("jnisdk");
    }

    private Context mContext;
    private JNIBasicData mBasicData;
    private JNIContainer mContainer;
    private JNIObject mObject;
    private JNIMedia mMedia;
    private RemoteCallbackList<IAidlListener> mListener;

    public JNIServiceBinder(Context context) {
        Log.e(TAG, "JNIServiceBinder create");
        mContext = context;
        mBasicData = new JNIBasicData();
        mContainer = new JNIContainer();
        mObject = new JNIObject();
        mMedia = new JNIMedia();
        mListener = new RemoteCallbackList<>();
    }

    @Override
    public void basicTypes(byte abyte, int anInt, long aLong, boolean aBoolean, float aFloat, double aDouble) throws RemoteException {
        byte b = mBasicData.setByte(abyte);
        int i = mBasicData.setInt(anInt);
        long l = mBasicData.setLong(aLong);
        boolean b1 = mBasicData.setBoolean(aBoolean);
        float v = mBasicData.setFloat(aFloat);
        double v1 = mBasicData.setDouble(aDouble);
        Log.e(TAG, "basicTypes: " + b);
        Log.e(TAG, "basicTypes: " + i);
        Log.e(TAG, "basicTypes: " + l);
        Log.e(TAG, "basicTypes: " + b1);
        Log.e(TAG, "basicTypes: " + v);
        Log.e(TAG, "basicTypes: " + v1);
        mMedia.setAssetManager(mContext.getAssets());
    }

    @Override
    public void setStringArray(String[] arrays) throws RemoteException {
        mContainer.setStringArray(arrays);
    }

    @Override
    public void setIntArray(int[] arrays) throws RemoteException {
        mContainer.setIntArray(arrays);
    }

    @Override
    public void setHashMap(Map<String, User> map) throws RemoteException {
        mContainer.setHashMap(map);
        Set<String> set = new HashSet<>();
        set.add("amani");
        mContainer.setHashSet(set);
    }

    @Override
    public void setArrayList(List<String> list) throws RemoteException {
        mContainer.setArrayList(list);
    }

    @Override
    public String[] getStringArray() throws RemoteException {
        return mContainer.getStringArray();
    }

    @Override
    public int[] getIntArray() throws RemoteException {
        return mContainer.getIntArray();
    }

    @Override
    public Map<String, String> getHashMap() throws RemoteException {
        HashSet<String> hashSet = mContainer.getHashSet();
        for (String string : hashSet) {
            Log.e(TAG, "HashSet: " + string);
        }
        return mContainer.getHashMap();
    }

    @Override
    public List<String> getArrayList() throws RemoteException {
        return mContainer.getArrayList();
    }

    @Override
    public String setString(String mssage) throws RemoteException {
        return mObject.setString(mssage);
    }

    @Override
    public void setUser(User user) throws RemoteException {
        mObject.setUser(user);
    }

    @Override
    public User getUser() throws RemoteException {
        return mObject.getUser();
    }

    @Override
    public void registerListener(IAidlListener listener) throws RemoteException {
        mListener.register(listener);
        mObject.registerListener(new IJNIObjectListener() {
            @Override
            public void onInitDone() {
                try {
                    int size = mListener.beginBroadcast();
                    for (int i = 0; i < size; i++) {
                        mListener.getBroadcastItem(i).onInitDone();
                    }
                    mListener.finishBroadcast();
                } catch (RemoteException e) {
                    e.printStackTrace();
                }
            }

            @Override
            public void onStartDone() {
                try {
                    int size = mListener.beginBroadcast();
                    for (int i = 0; i < size; i++) {
                        mListener.getBroadcastItem(i).onStartDone();
                    }
                    mListener.finishBroadcast();
                } catch (RemoteException e) {
                    e.printStackTrace();
                }
            }

            @Override
            public void onStopDone() {
                try {
                    int size = mListener.beginBroadcast();
                    for (int i = 0; i < size; i++) {
                        mListener.getBroadcastItem(i).onStopDone();
                    }
                    mListener.finishBroadcast();
                } catch (RemoteException e) {
                    e.printStackTrace();
                }
            }
        });
    }

    @Override
    public void unregisterListener(IAidlListener listener) throws RemoteException {
        mListener.unregister(listener);
        mObject.unregisterListener();
    }

    @Override
    public void init() throws RemoteException {
        mObject.init(mContext);
    }

    @Override
    public void start() throws RemoteException {
        mObject.start();
    }

    @Override
    public void stop() throws RemoteException {
        mObject.stop();
    }
}
