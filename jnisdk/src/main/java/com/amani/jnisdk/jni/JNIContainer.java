package com.amani.jnisdk.jni;

import com.amani.jnisdk.struct.User;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class JNIContainer {
    public native void setStringArray(String[] arrays);

    public native void setIntArray(int[] arrays);

    public native void setHashMap(Map<String, User> map);

    public native void setHashSet(Set<String> set);

    public native void setArrayList(List<String> list);

    public native String[] getStringArray();

    public native int[] getIntArray();

    public native HashMap<String, String> getHashMap();

    public native HashSet<String> getHashSet();

    public native ArrayList<String> getArrayList();
}
