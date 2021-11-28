package com.amani.jnisdk.util.permission;

import android.content.Context;
import android.content.pm.PackageManager;
import android.os.Build;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.content.ContextCompat;
import androidx.fragment.app.Fragment;
import androidx.fragment.app.FragmentTransaction;

public class PermissionUtil {
    private Callback callback;
    private AppCompatActivity context;

    public PermissionUtil(AppCompatActivity context, Callback callback) {
        this.context = context;
        this.callback = callback;
    }

    public void checkPermission(String permission) {
        boolean enable;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            enable = ContextCompat.checkSelfPermission(context, permission) == PackageManager.PERMISSION_GRANTED;
        } else {
            enable = true;
        }
        if (callback != null)
            callback.onCallback(permission, enable);
    }

    public void requestPermission(String permission) {
        requestPermissions(new String[]{permission});
    }

    public void requestPermissions(String[] permissions) {
        boolean enable = true;
        for (String permission : permissions) {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
                enable = ContextCompat.checkSelfPermission(context, permission) == PackageManager.PERMISSION_GRANTED;
                if (!enable) {
                    PermissionFragment permissionFragment = (PermissionFragment) context.getSupportFragmentManager().findFragmentByTag(PermissionFragment.class.getSimpleName());
                    if (permissionFragment != null) {
                        permissionFragment.requestPermissionsNow(permissions);
                    } else {
                        permissionFragment = new PermissionFragment();
                        permissionFragment.requestPermissions(permissions);
                        permissionFragment.setCallback(callback);
                        FragmentTransaction fragmentTransaction = context.getSupportFragmentManager().beginTransaction();
                        fragmentTransaction.add(permissionFragment, PermissionFragment.class.getSimpleName()).commit();
                    }
                    continue;
                }
            }
            if (callback != null)
                callback.onCallback(permission, enable);
        }
    }

    public interface Callback {
        void onCallback(String permission, boolean enable);
    }
}
