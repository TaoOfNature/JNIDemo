package com.amani.jnisdk.listener;

import android.os.RemoteException;

public interface IJNIObjectListener {
    void onInitDone() throws RemoteException;

    void onStartDone();

    void onStopDone();
}
