package com.amani.jnisdk;

import com.amani.jnisdk.struct.User;

public class JNIBasicData {

    public native byte setByte(byte number);

    public native short setShort(short number);

    public native int setInt(int number);

    public native long setLong(long number);

    public native float setFloat(float number);

    public native double setDouble(double number);

    public native boolean setBoolean(boolean flag);

    public native String setString(String mssage);

    public native String[] getArray(String[] arrays);

    public native int[] getIntArray(int[] arrays);

    public native void setUser(User user);

    public native User getUser();

}
