package com.amani.jnisdk.listener;

import android.os.RemoteException;

public interface IJNIObjectListener {
    void onInitDone();

    void onStartDone();

    void onStopDone();
}
