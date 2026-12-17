package jp.saikotou.forest;

import android.app.Activity;
import android.content.res.AssetManager;
import android.app.ActivityManager;
import android.app.AlertDialog;
import android.app.ApplicationExitInfo;
import android.app.GameManager;
import android.app.GameState;
import android.content.SharedPreferences;
import android.opengl.GLES30;
import android.os.PerformanceHintManager;
import android.os.PowerManager;
import android.os.Process;
import android.util.Log;
import android.view.Surface;
import android.window.OnBackInvokedCallback;
import android.window.OnBackInvokedDispatcher;
import java.util.List;
import android.media.AudioManager;
import android.opengl.GLSurfaceView;
import android.os.Build;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

/** The UI thread only publishes normalized touches. All game state belongs to
 * the rendering thread, including saves and gesture recognition. */
public final class IslandActivity extends Activity {
    private static final String TAG = "Saikotou";
    private static final boolean POCO = "onyx".equalsIgnoreCase(Build.DEVICE) ||
            Build.MODEL.startsWith("25053PC47") || "POCO F7".equalsIgnoreCase(Build.MODEL);
    private boolean recovery;
    private SharedPreferences startup;
    private PowerManager power;
    private GameManager game;
    private volatile int heat;
    private final OnBackInvokedCallback closePack = () -> {
        if (this.view != null) this.view.queueEvent(() -> touch(this.engine,4,0,0,0));
    };
    private final PowerManager.OnThermalStatusChangedListener temperatures = status -> {
        heat = status;
        updateRefresh();
    };

    private volatile long engine;
    private volatile boolean resumed;
    private CoastView view;
    private boolean pack;
    private volatile boolean failed;
    private volatile boolean audible;
    private AudioManager sound;
    private final Runnable checkAudio = new Runnable() {
        @Override public void run() {
            try {
                audible = sound != null && !sound.isStreamMute(AudioManager.STREAM_MUSIC) &&
                        sound.getStreamVolume(AudioManager.STREAM_MUSIC) > 0;
            } catch (RuntimeException unavailable) { audible = false; }
            view.postDelayed(this, 900);
        }
    };

    private static native long open(AssetManager assets, String dir);
    private static native void surface(long ptr, boolean recovery, boolean poco);
    private static native void resize(long ptr, int width, int height);
    private static native int render(long ptr, long nanos, boolean audible, int heat);
    private static native String failure(long ptr);
    private static native void touch(long ptr, int action, int id, float x, float y);
    private static native void pause(long ptr);
    private static native void close(long ptr);

    private void immersive() {
        WindowInsetsController c = getWindow().getInsetsController();
        if (c != null) {
            c.hide(WindowInsets.Type.systemBars());
            c.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
        }
    }

    private void updateRefresh() {
        if (view == null) return;
        Surface target = view.getHolder().getSurface();
        if (!target.isValid()) return;
        float hz = recovery || heat >= PowerManager.THERMAL_STATUS_SEVERE ? 30f :
                heat >= PowerManager.THERMAL_STATUS_MODERATE ? 60f : 120f;
        try {
            target.setFrameRate(hz, Surface.FRAME_RATE_COMPATIBILITY_DEFAULT,
                    Surface.CHANGE_FRAME_RATE_ONLY_IF_SEAMLESS);
        } catch (RuntimeException ex) { Log.w(TAG,"Display controls unavailable",ex); }
    }

    private void loading(boolean active) {
        try {
            if (game != null) game.setGameState(new GameState(active,GameState.MODE_GAMEPLAY_INTERRUPTIBLE));
        } catch (RuntimeException ex) { Log.w(TAG,"Game state unavailable",ex); }
    }

    // Exit history and these small checkpoints stay on the phone. A user
    // stopping the app or installing an update must not enable recovery.
    private int lastFailure() {
        long since = startup.getLong("begin",0);
        if (since == 0) return 0;
        try {
            List<ApplicationExitInfo> records = getSystemService(ActivityManager.class)
                    .getHistoricalProcessExitReasons(null,0,1);
            if (records.isEmpty()) return 0;
            ApplicationExitInfo last = records.get(0);
            if (last.getTimestamp() < since) return 0;
            int reason = last.getReason();
            switch (reason) {
                case ApplicationExitInfo.REASON_CRASH:
                case ApplicationExitInfo.REASON_CRASH_NATIVE:
                case ApplicationExitInfo.REASON_ANR:
                case ApplicationExitInfo.REASON_SIGNALED:
                case ApplicationExitInfo.REASON_LOW_MEMORY:
                case ApplicationExitInfo.REASON_MEMORY_LIMITER:
                case ApplicationExitInfo.REASON_INITIALIZATION_FAILURE:
                    return reason;
                case ApplicationExitInfo.REASON_OTHER:
                    if (String.valueOf(last.getDescription()).contains("MemoryLimiter:AnonSwap")) return reason;
            }
        } catch (RuntimeException ex) { Log.w(TAG,"No exit history",ex); }
        return 0;
    }
    private void problem(String cause) {
        failed = true;
        Log.e(TAG,cause);
        runOnUiThread(() -> {
            if (isFinishing() || isDestroyed()) return;
            loading(false);
            if (view != null) view.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
            startup.edit().remove("begin").apply();
            String details = "1.5  /  Android " + Build.VERSION.RELEASE + "  /  " + Build.MODEL +
                    "\n" + (recovery ? "軽量起動" : "通常起動") + "  /  " + cause;
            new AlertDialog.Builder(this).setTitle("ゲームを開始できませんでした")
                    .setMessage(details).setCancelable(false)
                    .setPositiveButton("軽量で再起動",(d,b) -> restart(true))
                    .setNeutralButton("通常で再起動",(d,b) -> restart(false))
                    .setNegativeButton("閉じる",(d,b) -> finish()).show();
        });
    }
    private void restart(boolean safe) {
        startup.edit().putBoolean("retry",safe).apply();
        recreate();
    }
    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        Window window = getWindow();
        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        WindowManager.LayoutParams attrs = window.getAttributes();
        attrs.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS;
        window.setAttributes(attrs);
        startup = getSharedPreferences("startup15",MODE_PRIVATE);
        int reason = lastFailure();
        recovery = startup.getBoolean("retry",reason != 0);
        if (reason != 0 && startup.getBoolean("safe",false) && !startup.contains("retry")) {
            problem("前回の終了理由 " + reason + "  /  " + startup.getString("phase","起動"));
            return;
        }
        startup.edit().remove("retry").putLong("begin",System.currentTimeMillis())
                .putBoolean("safe",recovery).putString("phase","Android / EGL").apply();
        try {
            System.loadLibrary("saikotou");
            game = getSystemService(GameManager.class);
            sound = getSystemService(AudioManager.class);
            power = getSystemService(PowerManager.class);
            setVolumeControlStream(AudioManager.STREAM_MUSIC);
            engine = open(getAssets(),getFilesDir().getAbsolutePath());
            if (engine == 0) { problem("ネイティブ初期化");return; }
            view = new CoastView();
            setContentView(view);
            immersive();
        } catch (RuntimeException | LinkageError | OutOfMemoryError e) {
            problem(e.toString());
        }
    }
    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) immersive();
    }
    @Override protected void onStart() {
        super.onStart();
        if (view != null) view.onResume();
        if (power != null) {
            try {
                heat = power.getCurrentThermalStatus();
                power.addThermalStatusListener(temperatures);
            } catch (RuntimeException e) { Log.w(TAG,"Thermal controls unavailable",e); }
        }
    }
    @Override protected void onResume() {
        super.onResume();
        immersive();
        if (view == null || failed) return;
        resumed = true;
        updateRefresh();
        checkAudio.run();
        view.setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
    }
    @Override protected void onPause() {
        if (view != null) {
            resumed = false;
            view.removeCallbacks(checkAudio);
            // Do not wait on a long GPU frame from the UI thread here.
            view.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
            view.queueEvent(() -> { view.stopHint(); if (engine != 0) pause(engine); });
        }
        super.onPause();
    }
    @Override protected void onStop() {
        if (power != null) {
            try { power.removeThermalStatusListener(temperatures); }
            catch (RuntimeException e) { Log.w(TAG,"Thermal controls unavailable",e); }
        }
        if (view != null) view.onPause();
        super.onStop();
    }
    @Override protected void onDestroy() {
        if (engine != 0) { close(engine); engine = 0; }
        super.onDestroy();
    }
    private void setPack(boolean open) {
        if (pack == open || isDestroyed()) return;
        pack = open;
        if (open) getOnBackInvokedDispatcher().registerOnBackInvokedCallback(
                OnBackInvokedDispatcher.PRIORITY_DEFAULT,closePack);
        else getOnBackInvokedDispatcher().unregisterOnBackInvokedCallback(closePack);
    }
    private final class CoastView extends GLSurfaceView implements GLSurfaceView.Renderer {
        private boolean newContext,firstSwap,dirtySize,bag;
        private int width,height,frames;
        private PerformanceHintManager.Session hint;
        private boolean hintTried;
        CoastView(){
            super(IslandActivity.this);
            setEGLContextClientVersion(3);
            // Only the fullscreen resolve and UI render to the window.
            // Depth belongs to our offscreen targets, never to SurfaceFlinger.
            setEGLConfigChooser(8,8,8,8,0,0);
            setPreserveEGLContextOnPause(true);
            setRenderer(this);
        }
        @Override public void onSurfaceCreated(GL10 gl,EGLConfig config){
            firstSwap = newContext = dirtySize = true;
            frames = 0;
        }
        @Override public void onSurfaceChanged(GL10 gl,int w,int h){
            width=w;height=h;dirtySize=true;
            post(IslandActivity.this::updateRefresh);
        }
        private void stopHint(){
            try { if (hint != null) hint.close(); }
            catch (RuntimeException e) { Log.w(TAG,"Performance hint close",e); }
            hint=null;hintTried=false;
        }
        private void reportCpu(long started){
            if (recovery) return;
            try {
                if (!hintTried) {
                    hintTried=true;
                    PerformanceHintManager manager=getSystemService(PerformanceHintManager.class);
                    if (manager!=null) hint=manager.createHintSession(new int[]{Process.myTid()},8333333L);
                }
                if (hint!=null) hint.reportActualWorkDuration(Math.max(1,System.nanoTime()-started));
            } catch (RuntimeException ex) {
                stopHint();hintTried=true;
                Log.w(TAG,"Performance hint unavailable",ex);
            }
        }
        @Override public void onDrawFrame(GL10 gl){
            if (!resumed || failed || engine == 0 || width<=0 || height<=0) return;
            try {
                // Return the first buffer before map construction. GLSurfaceView
                // may otherwise hold the UI thread waiting for its first swap.
                if (firstSwap) {
                    firstSwap=false;
                    GLES30.glClearColor(.015f,.027f,.041f,1);
                    GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT);
                    loading(true);
                    return;
                }
                if (newContext) {
                    newContext=false;
                    startup.edit().putString("phase","ワールド / GPU").apply();
                    surface(engine,recovery,POCO);
                }
                if (dirtySize) {
                    dirtySize=false;
                    resize(engine,width,height);
                }
                if (!resumed) return;
                long start=System.nanoTime();
                int status=render(engine,start,audible,heat);
                if (status<0) {problem(failure(engine));return;}
                if (++frames==1) {
                    loading(false);
                    startup.edit().putString("phase","初回描画 / サウンド").apply();
                } else if (frames==30) {
                    startup.edit().remove("begin").remove("phase").apply();
                    if (recovery) post(() -> android.widget.Toast.makeText(IslandActivity.this,
                            "軽量起動中です。次回は通常画質で起動します。",android.widget.Toast.LENGTH_LONG).show());
                }
                if (frames>6) reportCpu(start);
                if (bag!=(status==1)) {
                    bag=status==1;
                    post(() -> setPack(status==1));
                }
            } catch (RuntimeException | LinkageError | OutOfMemoryError ex) {
                problem(ex.toString());
            }
        }
        // The simulation limits its time step. Preserve a real long press
        // even when the GPU queues both events during one expensive frame.
        private final long[] pressAt = new long[32];
        private void send(MotionEvent ev, int i, int a) {
            final float x = ev.getX(i)/Math.max(1,getWidth());
            final float y = ev.getY(i)/Math.max(1,getHeight());
            final int id = ev.getPointerId(i);
            if (id < 0 || id >= pressAt.length) return;
            if (a == 0) pressAt[id] = ev.getEventTime();
            final boolean held = a == 1 && ev.getEventTime() - pressAt[id] >= 540;
            queueEvent(() -> touch(engine,held ? 5 : a,id,x,y));
        }
        @Override public boolean onTouchEvent(MotionEvent e) {
            switch (e.getActionMasked()) {
                case MotionEvent.ACTION_DOWN:
                case MotionEvent.ACTION_POINTER_DOWN:
                    send(e,e.getActionIndex(),0);break;
                case MotionEvent.ACTION_MOVE:
                    for (int i=0;i<e.getPointerCount();i++) send(e,i,2);
                    break;
                case MotionEvent.ACTION_UP:
                case MotionEvent.ACTION_POINTER_UP:
                    send(e,e.getActionIndex(),1);break;
                case MotionEvent.ACTION_CANCEL:
                    queueEvent(() -> touch(engine,3,-1,0,0));break;
                default:break;
            }
            return true;
        }
    }
}
