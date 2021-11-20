package com.amani.jnisdk;

import com.amani.jnisdk.struct.User;
import com.amani.jnisdk.IAidlListener;

interface IJNIAidlInterface {

    void basicTypes(byte abyte,int anInt, long aLong, boolean aBoolean, float aFloat, double aDouble);

    void setStringArray(in String[] arrays);

    void setIntArray(in int[] arrays);

    void setHashMap(in Map<String, User> map);
            
    void setArrayList(in List<String> list);
            
    String[] getStringArray();
            
    int[] getIntArray();
            
    Map<String, String> getHashMap();
            
    List<String> getArrayList();
    
    String setString(String mssage);
    
    void setUser(in User user);
    
    User getUser();
    
    void registerListener(IAidlListener listener);
    
    void unregisterListener(IAidlListener listener);
    
    void init();
    
    void start();
    
    void stop();

}