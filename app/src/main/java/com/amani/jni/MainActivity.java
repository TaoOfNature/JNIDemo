package com.amani.jni;

import androidx.appcompat.app.AppCompatActivity;

import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.os.Bundle;
import android.os.IBinder;
import android.os.RemoteException;
import android.util.Log;

import com.amani.jnisdk.IAidlListener;
import com.amani.jnisdk.IJNIAidlInterface;
import com.amani.jnisdk.JNIService;
import com.amani.jnisdk.struct.User;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Iterator;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class MainActivity extends AppCompatActivity {
    private static final String TAG = "MainActivity";
    private ServiceConnection mServiceConnection = new ServiceConnection() {
        @Override
        public void onServiceConnected(ComponentName name, IBinder service) {
            mBinder = IJNIAidlInterface.Stub.asInterface(service);
            Log.i(TAG, "onServiceConnected: " + mBinder);
        }

        @Override
        public void onServiceDisconnected(ComponentName name) {
            mBinder = null;
        }
    };
    private IJNIAidlInterface mBinder;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        Log.i(TAG, "onCreate");
        Intent intent = new Intent(this, JNIService.class);
        startService(intent);
        bindService(intent, mServiceConnection, Context.BIND_AUTO_CREATE);

        findViewById(R.id.tv).setOnClickListener(v -> {
            try {
//                mBinder.basicTypes((byte) 1,1,2,true,0.1f,0.5);

//                List<String> arrayList = mBinder.getArrayList();
//                for (String str : arrayList) {
//                    Log.e(TAG, "onCreate: " + str);
//                }

//                mBinder.setIntArray(new int[]{1, 2, 3});

//                mBinder.setStringArray(new String[]{"a", "b", "c"});

//                Map<String, User> map = new HashMap<>();
//                User user = new User(31, "sy", 1);
//                map.put("user", user);
//                map.put("user1", user);
//                map.put("user2", user);
//                map.put("user3", user);
//                mBinder.setHashMap(map);

//                List<String> list = new ArrayList<>();
//                list.add("beyond");
//                mBinder.setArrayList(list);

//                mBinder.setUser(user);

//                Map<String, String> hashMap = mBinder.getHashMap();
//                Set<Map.Entry<String, String>> entries = hashMap.entrySet();
//                for (Map.Entry<String, String> map : entries) {
//                    Log.e(TAG, "onCreate: " + map.getKey() + ":" + map.getValue());
//                }

//                String[] stringArray = mBinder.getStringArray();
//                for (String str : stringArray) {
//                    Log.e(TAG, "onCreate: " + str);
//                }

//                int[] intArray = mBinder.getIntArray();
//                for (int str : intArray) {
//                    Log.e(TAG, "onCreate: " + str);
//                }

//                User user = mBinder.getUser();
//                Log.e(TAG, "onCreate: " + user.getName() + "," + user.getAddress());

//                String str = mBinder.setString("djy");
//                Log.e(TAG, str);

                mBinder.registerListener(new IAidlListener.Stub() {
                    @Override
                    public void onInitDone() throws RemoteException {
                        Log.e(TAG, "onInitDone");
                    }

                    @Override
                    public void onStartDone() throws RemoteException {
                        Log.e(TAG, "onStartDone" );
                    }

                    @Override
                    public void onStopDone() throws RemoteException {
                        Log.e(TAG, "onStopDone" );
                    }
                });
                mBinder.init();
                mBinder.start();
                mBinder.stop();
                mBinder.unregisterListener();
            } catch (RemoteException e) {
                e.printStackTrace();
            }
        });
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        unbindService(mServiceConnection);
    }
}