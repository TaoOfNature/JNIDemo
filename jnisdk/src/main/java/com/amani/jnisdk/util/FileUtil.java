package com.amani.jnisdk.util;

import android.content.Context;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;

public class FileUtil {
    private static final String TAG = "FileUtil";
    public static final String CONFIG_PATH = "media";

    public boolean isConfigFileExists(Context context, String filePath) {
        File file = new File(getConfigPath(context) + File.separator + filePath);
        return file.exists();
    }

    public void copyAssetsFile(Context context, String filePath) throws IOException {
        String[] paths = context.getAssets().list(filePath);
        if (paths.length > 0) {
            File file = new File(getConfigPath(context) + File.separator + filePath);
            boolean mkdirs = file.mkdirs();
            Log.i(TAG, "copyAssetsFile mkdirs: " + mkdirs);
            for (String path : paths) {
                String newPath = filePath + File.separator + path;
                copyAssetsFile(context, newPath);
            }
        } else {
            Log.i(TAG, "copyAssetsFile filePath: " + filePath);
            InputStream inputStream = context.getAssets().open(filePath);
            copyFile(context, inputStream, filePath);
        }
    }

    public void deleteConfigFile(Context context, String filePath) {
        String path = getConfigPath(context) + File.separator + filePath;
        deleteFiles(context, path);
    }

    public void copyFile(Context context, String path, String newPath) throws IOException {
        File file = new File(getConfigPath(context) + File.separator + path);
        if (file.exists()) {
            InputStream inputStream = new FileInputStream(path);
            copyFile(context, inputStream, newPath);
        } else {
            Log.i(TAG, "copyFile: file not exists");
        }
    }

    public void deleteFiles(Context context, String filePath) {
        File file = new File(filePath);
        if (file.exists()) {
            if (file.isDirectory()) {
                String[] list = file.list();
                for (String path : list) {
                    deleteFiles(context, filePath + File.separator + path);
                }
            } else {
                file.delete();
            }
        }
    }

    private String getConfigPath(Context context) {
        return context.getExternalCacheDir().getAbsolutePath();
    }

    private void copyFile(Context context, InputStream inputStream, String newPath) throws IOException {
        File newFile = new File(getConfigPath(context) + File.separator + newPath);
        if (!newFile.exists()) {
            newFile.createNewFile();
        }
        FileOutputStream outputStream = new FileOutputStream(newFile);
        byte[] b = new byte[1024];
        int len;
        while ((len = inputStream.read(b)) != -1) {
            outputStream.write(b, 0, len);
        }
        outputStream.flush();
        outputStream.close();
        inputStream.close();
    }

}
