package com.amani.jnisdk;

import com.amani.jnisdk.struct.User;


interface IAidlListener {

    void onInitDone();

    void onStartDone();

    void onStopDone();
}