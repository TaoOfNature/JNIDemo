package com.amani.jnisdk.util.permission;


import android.content.Context;
import android.content.pm.PackageManager;

import androidx.annotation.NonNull;
import androidx.fragment.app.Fragment;

public class PermissionFragment extends Fragment {
    private static final int REQUEST_CODE = 0;
    private PermissionUtil.Callback callback;
    private String[] permissions;

    @Override
    public void onAttach(@NonNull Context context) {
        super.onAttach(context);
        if (permissions != null && permissions.length > 0) {
            requestPermissionsNow(permissions);
        }
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, @NonNull String[] permissions, @NonNull int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (permissions != null
                && grantResults.length > 0
                && requestCode == REQUEST_CODE) {
            for (int i = 0; i < permissions.length; i++) {
                if (callback != null) {
                    callback.onCallback(permissions[i], grantResults[i] == PackageManager.PERMISSION_GRANTED);
                }
            }
        }
    }

    public void setCallback(PermissionUtil.Callback callback) {
        this.callback = callback;
    }

    public void requestPermissions(String[] permissions) {
        this.permissions = permissions;
    }

    public void requestPermissionsNow(String[] permissions) {
        requestPermissions(permissions, REQUEST_CODE);
    }

}
