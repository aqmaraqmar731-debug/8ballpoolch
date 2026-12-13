package com.eightballpool.bp; // ← Schimbă cu package-ul tău

import android.app.Activity;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.content.Intent;
import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.PixelFormat;
import android.graphics.drawable.BitmapDrawable;
import android.media.AudioManager;
import android.media.ToneGenerator;
import android.net.Uri;
import android.os.Bundle;
import android.os.Build;
import android.util.Base64;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import javax.net.ssl.HttpsURLConnection;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.app.NotificationCompat;
import androidx.core.app.NotificationManagerCompat;

public class MainActivity extends AppCompatActivity {

    // Logo-ul Telegram este stocat în fișierul separat: TelegramLogoBase64.java
    private static View floatingButtonView = null;
    private static final String NOTIFICATION_CHANNEL_ID = "watanengine_panel";
    private static final String PREFS_NAME = "watanengine_remote_notifications";
    private static final String SEEN_IDS_KEY = "seen_notification_ids";
    private static volatile Context appContext;
    private static ToneGenerator uiTone;

    /** Small, non-blocking UI feedback used by the native menu controls. */
    public static synchronized void playUiSound(int kind) {
        try {
            if (uiTone == null) {
                uiTone = new ToneGenerator(AudioManager.STREAM_MUSIC, 52);
            }
            final int tone = kind == 1
                    ? ToneGenerator.TONE_PROP_ACK
                    : (kind == 2 ? ToneGenerator.TONE_PROP_NACK : ToneGenerator.TONE_PROP_BEEP2);
            uiTone.startTone(tone, kind == 1 ? 105 : 58);
        } catch (Throwable ignored) {
            // Audio feedback must never interfere with login or menu logic.
        }
    }

    /** Fetches panel JSON using Android's platform TLS trust store. */
    public static byte[] fetchRemotePanelSettings(String endpointUrl) {
        HttpsURLConnection connection = null;
        try {
            URL endpoint = new URL(endpointUrl);
            if (!"https".equalsIgnoreCase(endpoint.getProtocol())) {
                return "__NETWORK_ERROR__: HTTPS is required".getBytes(StandardCharsets.UTF_8);
            }
            connection = (HttpsURLConnection) endpoint.openConnection();
            connection.setRequestMethod("GET");
            connection.setConnectTimeout(5000);
            connection.setReadTimeout(10000);
            connection.setUseCaches(false);
            connection.setInstanceFollowRedirects(false);
            connection.setRequestProperty("Accept", "application/json");
            connection.setRequestProperty("Cache-Control", "no-cache");
            connection.setRequestProperty("User-Agent", "QP5-RemoteControl/1.0");

            int statusCode = connection.getResponseCode();
            if (statusCode != HttpsURLConnection.HTTP_OK) {
                return ("__HTTP_STATUS__:" + statusCode).getBytes(StandardCharsets.UTF_8);
            }

            try (InputStream input = connection.getInputStream();
                 ByteArrayOutputStream output = new ByteArrayOutputStream()) {
                byte[] chunk = new byte[4096];
                int count;
                int total = 0;
                while ((count = input.read(chunk)) != -1) {
                    total += count;
                    if (total > 512 * 1024) return "__RESPONSE_TOO_LARGE__".getBytes(StandardCharsets.UTF_8);
                    output.write(chunk, 0, count);
                }
                return output.toByteArray();
            }
        } catch (Exception error) {
            String detail = error.getClass().getSimpleName();
            if (error.getMessage() != null && !error.getMessage().isEmpty()) {
                detail += ": " + error.getMessage();
            }
            return ("__NETWORK_ERROR__: " + detail).getBytes(StandardCharsets.UTF_8);
        } finally {
            if (connection != null) connection.disconnect();
        }
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        appContext = getApplicationContext();
        prepareRemoteNotificationChannel(this);
        requestNotificationPermissionIfNeeded(this);
        //setContentView(R.layout.activity_main);

        // Invocare din MainActivity
        floatingbtn(this);
    }

    private static void prepareRemoteNotificationChannel(Context context) {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            NotificationManager manager = (NotificationManager) context.getSystemService(Context.NOTIFICATION_SERVICE);
            if (manager != null) {
                NotificationChannel channel = new NotificationChannel(
                        NOTIFICATION_CHANNEL_ID,
                        "إشعارات لوحة التحكم",
                        NotificationManager.IMPORTANCE_HIGH
                );
                channel.setDescription("تنبيهات الصيانة والتحديثات من لوحة التحكم");
                manager.createNotificationChannel(channel);
            }
        }
    }

    private static void requestNotificationPermissionIfNeeded(Activity activity) {
        if (Build.VERSION.SDK_INT >= 33 &&
                activity.checkSelfPermission("android.permission.POST_NOTIFICATIONS") != android.content.pm.PackageManager.PERMISSION_GRANTED) {
            activity.requestPermissions(new String[]{"android.permission.POST_NOTIFICATIONS"}, 4107);
        }
    }

    /** Called from the native remote-panel polling thread. Each notification id is shown once. */
    public static void showRemoteNotification(int notificationId, String title, String body) {
        Context context = appContext;
        if (context == null || notificationId <= 0 || (title == null && body == null)) return;
        prepareRemoteNotificationChannel(context);

        SharedPreferences preferences = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE);
        String seenIds = preferences.getString(SEEN_IDS_KEY, "");
        String idToken = "," + notificationId + ",";
        if (("," + seenIds + ",").contains(idToken)) return;

        String safeTitle = (title == null || title.trim().isEmpty()) ? "تنبيه من الإدارة" : title;
        String safeBody = (body == null || body.trim().isEmpty()) ? "لديك إشعار جديد" : body;
        NotificationCompat.Builder builder = new NotificationCompat.Builder(context, NOTIFICATION_CHANNEL_ID)
                .setSmallIcon(com.eightballpool.bp.R.drawable.ic_launcher)
                .setContentTitle(safeTitle)
                .setContentText(safeBody)
                .setStyle(new NotificationCompat.BigTextStyle().bigText(safeBody))
                .setPriority(NotificationCompat.PRIORITY_HIGH)
                .setAutoCancel(true)
                .setDefaults(NotificationCompat.DEFAULT_ALL);

        if (Build.VERSION.SDK_INT >= 33 &&
                context.checkSelfPermission("android.permission.POST_NOTIFICATIONS") != android.content.pm.PackageManager.PERMISSION_GRANTED) {
            return;
        }
        NotificationManagerCompat.from(context).notify(notificationId, builder.build());

        String updatedIds = (seenIds.isEmpty() ? "" : seenIds + ",") + notificationId;
        String[] parts = updatedIds.split(",");
        int start = Math.max(0, parts.length - 200);
        StringBuilder boundedIds = new StringBuilder();
        for (int i = start; i < parts.length; i++) {
            if (parts[i].isEmpty()) continue;
            if (boundedIds.length() > 0) boundedIds.append(',');
            boundedIds.append(parts[i]);
        }
        preferences.edit().putString(SEEN_IDS_KEY, boundedIds.toString()).apply();
    }

    /**
     * Creează și afișează butonul floating draggable cu logo Telegram.
     * Poate fi invocat din orice altă clasă: MainActivity.floatingbtn(activity);
     *
     * @param activity — Activity-ul curent (necesar pentru WindowManager)
     */
    public static void floatingbtn(Activity activity) {

        // Evită duplicate dacă metoda e apelată de mai multe ori
        if (floatingButtonView != null) return;

        WindowManager windowManager = (WindowManager) activity.getSystemService(Activity.WINDOW_SERVICE);

        // ── Layout params (TYPE_APPLICATION = fără permisiune overlay) ────────
        WindowManager.LayoutParams params = new WindowManager.LayoutParams(
                WindowManager.LayoutParams.WRAP_CONTENT,
                WindowManager.LayoutParams.WRAP_CONTENT,
                WindowManager.LayoutParams.TYPE_APPLICATION,   // ← no overlay perm needed
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
                PixelFormat.TRANSLUCENT
        );
        params.gravity = Gravity.TOP | Gravity.START;
        params.x = 50;
        params.y = 200;

        // ── Container principal ───────────────────────────────────────────────
        LinearLayout container = new LinearLayout(activity);
        container.setOrientation(LinearLayout.HORIZONTAL);
        container.setGravity(Gravity.CENTER_VERTICAL);
        container.setPadding(24, 16, 28, 16);
        container.setElevation(12f);

        // Fundal rotunjit albastru Telegram
        container.setBackground(createRoundedBackground());

        // ── Icon Telegram din Base64 ──────────────────────────────────────────
        ImageView icon = new ImageView(activity);
        icon.setLayoutParams(new LinearLayout.LayoutParams(72, 72));
        icon.setScaleType(ImageView.ScaleType.FIT_CENTER);

        try {
            byte[] decodedBytes = Base64.decode(TelegramLogoBase64.LOGO, Base64.DEFAULT);
            Bitmap bitmap = BitmapFactory.decodeByteArray(decodedBytes, 0, decodedBytes.length);
            if (bitmap != null) {
                icon.setImageBitmap(bitmap);
            } else {
                // Fallback: placeholder alb dacă base64-ul nu e setat încă
                icon.setBackgroundColor(0xFFFFFFFF);
            }
        } catch (Exception e) {
            icon.setBackgroundColor(0xFFFFFFFF);
        }

        // ── Text buton ────────────────────────────────────────────────────────
        TextView text = new TextView(activity);
        LinearLayout.LayoutParams textParams = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
        );
        textParams.setMargins(16, 0, 0, 0);
        text.setLayoutParams(textParams);
        text.setText("@Zoroo_God Telegram");
        text.setTextColor(0xFFFFFFFF);
        text.setTextSize(14f);
        text.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);

        container.addView(icon);
        container.addView(text);

        // ── Click → deschide link Telegram ───────────────────────────────────
        container.setOnClickListener(v -> {
            try {
                Intent intent = new Intent(Intent.ACTION_VIEW,
                        Uri.parse("https://t.me/Zoroo_God"));
                intent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                activity.startActivity(intent);
            } catch (Exception e) {
                e.printStackTrace();
            }
        });

        // ── Drag logic (mișcare buton) ────────────────────────────────────────
        container.setOnTouchListener(new View.OnTouchListener() {
            private int initialX, initialY;
            private float initialTouchX, initialTouchY;
            private long touchStartTime;
            private static final int CLICK_DURATION_MS = 200;
            private static final int DRAG_THRESHOLD_PX = 10;
            private boolean isDragging = false;

            @Override
            public boolean onTouch(View v, MotionEvent event) {
                switch (event.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        initialX = params.x;
                        initialY = params.y;
                        initialTouchX = event.getRawX();
                        initialTouchY = event.getRawY();
                        touchStartTime = System.currentTimeMillis();
                        isDragging = false;
                        return true;

                    case MotionEvent.ACTION_MOVE:
                        float deltaX = event.getRawX() - initialTouchX;
                        float deltaY = event.getRawY() - initialTouchY;

                        if (!isDragging &&
                                (Math.abs(deltaX) > DRAG_THRESHOLD_PX ||
                                        Math.abs(deltaY) > DRAG_THRESHOLD_PX)) {
                            isDragging = true;
                        }

                        if (isDragging) {
                            params.x = initialX + (int) deltaX;
                            params.y = initialY + (int) deltaY;
                            windowManager.updateViewLayout(container, params);
                        }
                        return true;

                    case MotionEvent.ACTION_UP:
                        long clickDuration = System.currentTimeMillis() - touchStartTime;
                        if (!isDragging && clickDuration < CLICK_DURATION_MS) {
                            v.performClick(); // declanșează onClick
                        }
                        return true;
                }
                return false;
            }
        });

        // ── Adaugă butonul în fereastră ───────────────────────────────────────
        windowManager.addView(container, params);
        floatingButtonView = container;
    }

    /**
     * Elimină butonul floating (apelează în onDestroy dacă vrei cleanup).
     */
    public static void removeFloatingBtn(Activity activity) {
        if (floatingButtonView != null) {
            WindowManager wm = (WindowManager) activity.getSystemService(Activity.WINDOW_SERVICE);
            try {
                wm.removeView(floatingButtonView);
            } catch (Exception ignored) {}
            floatingButtonView = null;
        }
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        removeFloatingBtn(this);
    }

    // ── Helper: fundal rotunjit albastru Telegram ─────────────────────────────
    private static android.graphics.drawable.Drawable createRoundedBackground() {
        android.graphics.drawable.GradientDrawable shape = new android.graphics.drawable.GradientDrawable();
        shape.setShape(android.graphics.drawable.GradientDrawable.RECTANGLE);
        shape.setCornerRadius(60f);
        shape.setColor(0xFF2CA5E0); // albastru Telegram
        return shape;
    }
}
