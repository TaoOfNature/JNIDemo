package com.amani.jnisdk;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.os.Build;
import android.os.IBinder;

public class JNIService extends Service {
    private static final int ID = 0xF1;

    @Override
    public IBinder onBind(Intent intent) {
        return new JNIServiceBinder(this).asBinder();
    }

    @Override
    public void onCreate() {
        super.onCreate();
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            NotificationManager notificationManager = (NotificationManager) getSystemService(Context.NOTIFICATION_SERVICE);
            NotificationChannel channel = new NotificationChannel(JNIService.class.getPackage().getName(), JNIService.class.getSimpleName(), NotificationManager.IMPORTANCE_LOW);
            notificationManager.createNotificationChannel(channel);
            Notification.Builder builder = new Notification.Builder(this, channel.getId());
            builder.setContentText("beyond");
            builder.setContentTitle("amani");
            builder.setSmallIcon(R.mipmap.ic_launcher);
//            builder.setLargeIcon();
            notificationManager.notify(ID, builder.build());
        }
    }

    @Override
    public void onDestroy() {
        super.onDestroy();
        NotificationManager notificationManager = (NotificationManager) getSystemService(Context.NOTIFICATION_SERVICE);
        notificationManager.cancel(ID);
    }
}