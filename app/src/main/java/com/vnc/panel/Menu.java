package com.vnc.panel;

import android.content.Context;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.view.*;
import android.widget.*;

public class Menu {
    static {
        System.loadLibrary("panel");
    }
    public static native void Init();
    public static native void Toggle(int id, boolean on);

    private static View root;
    private static WindowManager wm;
    private static WindowManager.LayoutParams lp;
    private static final String[] NAMES = {"HEAD AIM", "NO RECOIL", "DMG x", "SEE THRU"};
    private static final boolean[] STATE = new boolean[NAMES.length];

    public static void Init(Context ctx) {
        Context c = ctx.getApplicationContext();
        wm = (WindowManager) c.getSystemService(Context.WINDOW_SERVICE);

        LinearLayout box = new LinearLayout(c);
        box.setOrientation(LinearLayout.VERTICAL);
        box.setBackgroundColor(Color.parseColor("#CC111111"));
        box.setPadding(20, 20, 20, 20);

        TextView t = new TextView(c);
        t.setText("VNC PANEL");
        t.setTextColor(Color.parseColor("#00FF88"));
        t.setTextSize(13);
        box.addView(t);

        for (int i = 0; i < NAMES.length; i++) {
            final int id = i;
            Button b = new Button(c);
            b.setText(NAMES[i]);
            b.setTextSize(11);
            b.setTextColor(Color.WHITE);
            b.setBackgroundColor(Color.parseColor("#333333"));
            b.setOnClickListener(v -> {
                STATE[id] = !STATE[id];
                Toggle(id, STATE[id]);
                b.setBackgroundColor(Color.parseColor(STATE[id] ? "#00873C" : "#333333"));
            });
            box.addView(b);
        }

        lp = new WindowManager.LayoutParams(
                WindowManager.LayoutParams.WRAP_CONTENT,
                WindowManager.LayoutParams.WRAP_CONTENT,
                WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
                PixelFormat.TRANSLUCENT);
        lp.gravity = Gravity.TOP | Gravity.START;
        lp.x = 40; lp.y = 120;

        box.setOnTouchListener(new View.OnTouchListener() {
            float dx, dy; int ox, oy;
            public boolean onTouch(View v, MotionEvent e) {
                switch (e.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        dx = e.getRawX(); dy = e.getRawY(); ox = lp.x; oy = lp.y;
                        return false;
                    case MotionEvent.ACTION_MOVE:
                        lp.x = ox + (int)(e.getRawX() - dx);
                        lp.y = oy + (int)(e.getRawY() - dy);
                        wm.updateViewLayout(root, lp);
                        return true;
                }
                return false;
            }
        });

        root = box;
        wm.addView(root, lp);
        Init();
    }
}
