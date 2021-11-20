package com.amani.jnisdk.api;

import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.os.IBinder;
import android.os.RemoteException;
import android.util.Log;

import com.amani.jnisdk.IAidlListener;
import com.amani.jnisdk.IJNIAidlInterface;
import com.amani.jnisdk.service.JNIService;
import com.amani.jnisdk.struct.User;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class ApiReuest implements IApiReuest {
    private static final String TAG = "ApiReuest";
    private static final String CLASS_NAME = "com.amani.jnisdk.service.JNIService";
    private static final int DEFAULT_SIZE = 0;
    private static final String DEFAULT_STRING = "";
    private IJNIAidlInterface mBinder;
    private AidlListener mListener;
    private Context mContext;
    private ApiRequestListener mApiRequestListener;
    private IConnectListener mConnectListener;

    private ServiceConnection mServiceConnection = new ServiceConnection() {
        @Override
        public void onServiceConnected(ComponentName name, IBinder service) {
            Log.e(TAG, "onServiceConnected");
            mBinder = IJNIAidlInterface.Stub.asInterface(service);
            notifyConnectState(State.CONNECTED);
        }

        @Override
        public void onServiceDisconnected(ComponentName name) {
            Log.e(TAG, "onServiceDisconnected");
            notifyConnectState(State.NO_CONNECT);
            mBinder = null;
        }
    };

    public ApiReuest(Context context) {
        this.mContext = context;
    }

    private void notifyConnectState(State connecting) {
        if (mConnectListener != null) {
            mConnectListener.onConnectStateChanged(connecting);
        }
    }

    @Override
    public boolean connect() {
        Log.e(TAG, "connect");
        if (mContext == null) {
            return false;
        }
        notifyConnectState(State.CONNECTING);
        Intent intent = new Intent();
        intent.setAction(CLASS_NAME);
        intent.setClassName(mContext, CLASS_NAME);
        boolean bind = mContext.bindService(intent, mServiceConnection, Context.BIND_AUTO_CREATE);
        return bind;
    }

    @Override
    public void registerConnectStateListener(IConnectListener connectListener) {
        mConnectListener = connectListener;
    }

    @Override
    public void destory() {
        Log.e(TAG, "destory");
        if (mContext == null) {
            return;
        }
        mContext.unbindService(mServiceConnection);
        mConnectListener = null;
    }

    @Override
    public void basicTypes(byte abyte, int anInt, long aLong, boolean aBoolean, float aFloat, double aDouble) {
        try {
            mBinder.basicTypes(abyte, anInt, aLong, aBoolean, aFloat, aDouble);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void setStringArray(String[] arrays) {
        try {
            mBinder.setStringArray(arrays);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void setIntArray(int[] arrays) {
        try {
            mBinder.setIntArray(arrays);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void setHashMap(Map<String, User> map) {
        try {
            mBinder.setHashMap(map);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void setArrayList(List<String> list) {
        try {
            mBinder.setArrayList(list);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public String[] getStringArray() {
        try {
            return mBinder.getStringArray();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
        return new String[DEFAULT_SIZE];
    }

    @Override
    public int[] getIntArray() {
        try {
            return mBinder.getIntArray();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
        return new int[DEFAULT_SIZE];
    }

    @Override
    public Map<String, String> getHashMap() {
        try {
            return mBinder.getHashMap();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
        return new HashMap<>(DEFAULT_SIZE);
    }

    @Override
    public List<String> getArrayList() {
        try {
            mBinder.getArrayList();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
        return new ArrayList<>(DEFAULT_SIZE);
    }

    @Override
    public String setString(String mssage) {
        try {
            return mBinder.setString(mssage);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
        return DEFAULT_STRING;
    }

    @Override
    public void setUser(User user) {
        try {
            mBinder.setUser(user);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public User getUser() {
        try {
            return mBinder.getUser();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
        return null;
    }

    @Override
    public void registerListener(ApiRequestListener listener) {
        mApiRequestListener = listener;
        try {
            if (mListener == null) {
                mListener = new AidlListener();
            }
            mBinder.registerListener(mListener);
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void unregisterListener() {
        mApiRequestListener = null;
        try {
            mBinder.unregisterListener(mListener);
            mListener = null;
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void init() {
        try {
            mBinder.init();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void start() {
        try {
            mBinder.start();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void stop() {
        try {
            mBinder.stop();
        } catch (RemoteException e) {
            e.printStackTrace();
        }
    }

    private class AidlListener extends IAidlListener.Stub {

        @Override
        public void onInitDone() throws RemoteException {
            if (mApiRequestListener != null) {
                mApiRequestListener.onInitDone();
            }
        }

        @Override
        public void onStartDone() throws RemoteException {
            if (mApiRequestListener != null) {
                mApiRequestListener.onStartDone();
            }
        }

        @Override
        public void onStopDone() throws RemoteException {
            if (mApiRequestListener != null) {
                mApiRequestListener.onStopDone();
            }
        }
    }
}
