package com.amani.jnisdk.api;

import android.content.Context;

import com.amani.jnisdk.struct.User;

import java.util.List;
import java.util.Map;

public interface IApiReuest {

    static IApiReuest getApiRequest(Context context) {
        return new ApiReuest(context);
    }

    boolean connect();

    void registerConnectStateListener(IConnectListener connectListener);

    void destory();

    void basicTypes(byte abyte, int anInt, long aLong, boolean aBoolean, float aFloat, double aDouble);

    void setStringArray(String[] arrays);

    void setIntArray(int[] arrays);

    void setHashMap(Map<String, User> map);

    void setArrayList(List<String> list);

    String[] getStringArray();

    int[] getIntArray();

    Map<String, String> getHashMap();

    List<String> getArrayList();

    String setString(String mssage);

    void setUser(User user);

    User getUser();

    void registerListener(ApiRequestListener listener);

    void unregisterListener();

    void init();

    void start();

    void stop();


    interface ApiRequestListener {

        void onInitDone();

        void onStartDone();

        void onStopDone();
    }

    interface IConnectListener {
        void onConnectStateChanged(State state);
    }

    enum State {
        NO_CONNECT,
        CONNECTING,
        CONNECTED
    }
}
