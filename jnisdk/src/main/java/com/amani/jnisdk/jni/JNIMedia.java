package com.amani.jnisdk.jni;

import android.content.res.AssetManager;
import android.graphics.Bitmap;

public class JNIMedia {
    public native void setAssetManager(AssetManager manager);

    public native void setBitmap(Bitmap bitmap);
}
