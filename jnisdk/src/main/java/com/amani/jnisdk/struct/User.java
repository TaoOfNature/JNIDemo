package com.amani.jnisdk.struct;

import android.util.Log;

public class User {
    private static final String TAG = "User";
    private String name;
    private int age;
    private String address;
    private int count;

    public User() {
    }

    public User(int age, String address, int count) {
        this.age = age;
        this.address = address;
        this.count = count;
    }

    public String getName() {
        return name;
    }

    public int getAge() {
        return age;
    }

    public void setAge(int age) {
        this.age = age;
    }

    public String getAddress() {
        return address;
    }

    public void setAddress(String address) {
        this.address = address;
    }

    public int getCount() {
        return count;
    }

    public void setCount(int count) {
        this.count = count;
    }

    public static void setName(String name) {
        Log.i(TAG, "setName: "+name);
    }

    @Override
    public String toString() {
        return "User{" +
                "name='" + name + '\'' +
                ", age=" + age +
                ", address='" + address + '\'' +
                ", count=" + count +
                '}';
    }
}
