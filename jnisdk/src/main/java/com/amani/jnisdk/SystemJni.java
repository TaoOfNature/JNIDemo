package com.amani.jnisdk;

public class SystemJni {

    public native byte setByte(byte number);

    public native short setShort(short number);

    public native int setInt(int number);

    public native long setLong(long number);

    public native float setFloat(float number);

    public native double setDouble(double number);

    public native boolean setBoolean(boolean flag);

    public native String setString(String mssage);

    public native String[] getArray(String[] arrays);


}
