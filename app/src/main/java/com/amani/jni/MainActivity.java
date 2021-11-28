package com.amani.jni;

import androidx.annotation.NonNull;
import androidx.appcompat.app.AppCompatActivity;

import android.Manifest;
import android.content.res.Configuration;
import android.os.Bundle;
import android.os.RemoteException;
import android.util.Log;

import com.amani.jnisdk.IAidlListener;
import com.amani.jnisdk.api.IApiReuest;
import com.amani.jnisdk.struct.User;
import com.amani.jnisdk.util.FileUtil;
import com.amani.jnisdk.util.permission.PermissionUtil;

import java.io.IOException;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;


public class MainActivity extends AppCompatActivity {
    private static final String TAG = "MainActivity";
    private IApiReuest mApiRequest;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        mApiRequest = IApiReuest.getApiRequest(this);
        mApiRequest.registerConnectStateListener(state -> {
            Log.e(TAG, "state: " + state);
        });
        mApiRequest.connect();
        findViewById(R.id.tv).setOnClickListener(v -> {
            extracted();
        });
    }


    @Override
    public void onConfigurationChanged(@NonNull Configuration newConfig) {
        super.onConfigurationChanged(newConfig);
        Log.e(TAG, "onConfigurationChanged: " + newConfig.toString());
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        mApiRequest.destory();
    }

    private void extracted() {
//        mApiRequest.basicTypes((byte) 1, 1, 2, true, 0.1f, 0.5);

//        List<String> arrayList = mApiRequest.getArrayList();
//        for (String str : arrayList) {
//            Log.e(TAG, "arrayList: " + str);
//        }
//
//        mApiRequest.setIntArray(new int[]{1, 2, 3});
//
//        mApiRequest.setStringArray(new String[]{"a", "b", "c"});
//
//        Map<String, User> map = new HashMap<>();
//        User user = new User(31, "sy", 1);
//        map.put("user", user);
//        map.put("user1", user);
//        map.put("user2", user);
//        map.put("user3", user);
//        mApiRequest.setHashMap(map);
//
//        List<String> list = new ArrayList<>();
//        list.add("beyond");
//        mApiRequest.setArrayList(list);
//
//        mApiRequest.setUser(user);
//
//        Map<String, String> hashMap = mApiRequest.getHashMap();
//        Set<Map.Entry<String, String>> entries = hashMap.entrySet();
//        for (Map.Entry<String, String> mape : entries) {
//            Log.e(TAG, "hashMap: " + mape.getKey() + ":" + mape.getValue());
//        }
//
//        String[] stringArray = mApiRequest.getStringArray();
//        for (String str : stringArray) {
//            Log.e(TAG, "stringArray: " + str);
//        }
//
//        int[] intArray = mApiRequest.getIntArray();
//        for (int str : intArray) {
//            Log.e(TAG, "intArray: " + str);
//        }
//
//        user = mApiRequest.getUser();
//        Log.e(TAG, "user: " + user.getName() + "," + user.getAddress());
//
//        String str = mApiRequest.setString("djy");
//        Log.e(TAG, str);
//
        mApiRequest.registerListener(new IApiReuest.ApiRequestListener() {
            @Override
            public void onInitDone() {
                Log.e(TAG, "onInitDone");
            }

            @Override
            public void onStartDone() {
                Log.e(TAG, "onStartDone");
            }

            @Override
            public void onStopDone() {
                Log.e(TAG, "onStopDone");
            }
        });
        mApiRequest.init();
        mApiRequest.start();
        mApiRequest.stop();
        mApiRequest.unregisterListener();

        PermissionUtil util = new PermissionUtil(this, (permission, enable) -> {
            if (enable && Manifest.permission.WRITE_EXTERNAL_STORAGE.equals(permission)) {
                FileUtil fileUtil = new FileUtil();
                if (!fileUtil.isConfigFileExists(this, FileUtil.CONFIG_PATH)) {
                    try {
                        fileUtil.copyAssetsFile(this, FileUtil.CONFIG_PATH);
                    } catch (IOException e) {
                        fileUtil.deleteConfigFile(this, FileUtil.CONFIG_PATH);
                    }
                }
            }
        });
        util.requestPermissions(new String[]{Manifest.permission.WRITE_EXTERNAL_STORAGE,
                Manifest.permission.ACCESS_COARSE_LOCATION});
    }

}