package com.amani.jnisdk;

import android.content.Context;
import android.os.RemoteException;
import android.util.Log;

import com.amani.jnisdk.jni.JNIBasicData;
import com.amani.jnisdk.jni.JNIContainer;
import com.amani.jnisdk.jni.JNIObject;
import com.amani.jnisdk.listener.IJNIObjectListener;
import com.amani.jnisdk.struct.User;

import java.util.HashSet;
import java.util.List;
import java.util.Map;

public class JNIServiceBinder extends IJNIAidlInterface.Stub {
    private static final String TAG = "JNIServiceBinder";
    private static final String LIB_NAME = "jnisdk";

    static {
        System.loadLibrary(LIB_NAME);
    }

    private Context mContext;
    private JNIBasicData mBasicData;
    private JNIContainer mContainer;
    private JNIObject mObject;

    public JNIServiceBinder(Context context) {
        mContext = context;
        mBasicData = new JNIBasicData();
        mContainer = new JNIContainer();
        mObject = new JNIObject();
    }

    @Override
    public void basicTypes(byte abyte, int anInt, long aLong, boolean aBoolean, float aFloat, double aDouble) throws RemoteException {
        mBasicData.setByte(abyte);
        mBasicData.setInt(anInt);
        mBasicData.setLong(aLong);
        mBasicData.setBoolean(aBoolean);
        mBasicData.setFloat(aFloat);
        mBasicData.setDouble(aDouble);
    }

    @Override
    public void setStringArray(String[] arrays) throws RemoteException {
        mContainer.setStringArray(arrays);
        HashSet<String> hashSet = new HashSet<>();
        hashSet.add("amani");
        hashSet.add("beyond");
        hashSet.add("djy");
        mContainer.setHashSet(hashSet);
    }

    @Override
    public void setIntArray(int[] arrays) throws RemoteException {
        mContainer.setIntArray(arrays);
    }

    @Override
    public void setHashMap(Map<String, User> map) throws RemoteException {
        mContainer.setHashMap(map);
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
        mObject.registerListener(new IJNIObjectListener() {
            @Override
            public void onInitDone(){
                try {
                    listener.onInitDone();
                } catch (RemoteException e) {
                    e.printStackTrace();
                }
            }

            @Override
            public void onStartDone() {
                try {
                    listener.onStartDone();
                } catch (RemoteException e) {
                    e.printStackTrace();
                }
            }

            @Override
            public void onStopDone() {
                try {
                    listener.onStopDone();
                } catch (RemoteException e) {
                    e.printStackTrace();
                }
            }
        });
    }

    @Override
    public void unregisterListener() throws RemoteException {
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
