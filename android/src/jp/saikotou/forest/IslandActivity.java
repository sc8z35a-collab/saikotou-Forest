package jp.saikotou.forest;

import android.app.Activity;
import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.media.AudioManager;
import android.opengl.GLSurfaceView;
import android.os.Build;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.widget.Toast;
import java.io.InputStream;
import java.io.IOException;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

/** The UI thread only publishes normalized touches. All game state belongs to
 * the rendering thread, including saves and gesture recognition. */
public final class IslandActivity extends Activity {
    static { System.loadLibrary("saikotou"); }

    private volatile long engine;
    private volatile boolean resumed;
    private CoastView view;
    private volatile boolean pack;
    private volatile boolean failed;
    private volatile boolean audible;
    private AudioManager sound;
    private final Runnable checkAudio = new Runnable() {
        @Override public void run() {
            audible = sound != null && !sound.isStreamMute(AudioManager.STREAM_MUSIC) &&
                    sound.getStreamVolume(AudioManager.STREAM_MUSIC) > 0;
            view.postDelayed(this, 900);
        }
    };

    private static native long open(AssetManager assets, String dir);
    private static native void surface(long ptr);
    private static native void resize(long ptr, int width, int height);
    private static native int render(long ptr, long nanos, boolean audible);
    private static native void touch(long ptr, int action, int id, float x, float y);
    private static native void pause(long ptr);
    private static native void close(long ptr);

    // The platform decoder keeps identical WebP files usable across GPU vendors.
    private static Bitmap decode(AssetManager assets, String name) {
        BitmapFactory.Options opts = new BitmapFactory.Options();
        opts.inScaled = false;
        opts.inPreferredConfig = Bitmap.Config.ARGB_8888;
        opts.inPremultiplied = true;
        try (InputStream in = assets.open(name, AssetManager.ACCESS_STREAMING)) {
            return BitmapFactory.decodeStream(in, null, opts);
        } catch (IOException e) {
            return null;
        }
    }

    private void immersive() {
        Window w = getWindow();
        w.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON |
                   WindowManager.LayoutParams.FLAG_FULLSCREEN);
        if (Build.VERSION.SDK_INT >= 28) {
            WindowManager.LayoutParams p = w.getAttributes();
            p.layoutInDisplayCutoutMode = Build.VERSION.SDK_INT >= 30 ?
                    WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS :
                    WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            w.setAttributes(p);
        }
        if (Build.VERSION.SDK_INT >= 30) {
            w.setDecorFitsSystemWindows(false);
            WindowInsetsController c = w.getInsetsController();
            if (c != null) {
                c.hide(WindowInsets.Type.systemBars());
                c.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
            }
        } else {
            w.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN |
                    View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY |
                    View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_STABLE |
                    View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN);
        }
    }
    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        immersive();
        sound = getSystemService(AudioManager.class);
        setVolumeControlStream(AudioManager.STREAM_MUSIC);
        engine = open(getAssets(), getFilesDir().getAbsolutePath());
        view = new CoastView();
        setContentView(view);
    }
    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) immersive();
    }
    @Override protected void onStart() {
        super.onStart();
        if (view != null) view.onResume();
    }
    @Override protected void onResume() {
        super.onResume();
        immersive();
        if (view == null) return;
        resumed = true;
        checkAudio.run();
        view.setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
    }
    @Override protected void onPause() {
        if (view != null) {
            resumed = false;
            view.removeCallbacks(checkAudio);
            // Do not wait on a long GPU frame from the UI thread here.
            view.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
            view.queueEvent(() -> { if (engine != 0) pause(engine); });
        }
        super.onPause();
    }
    @Override protected void onStop() {
        if (view != null) view.onPause();
        super.onStop();
    }
    @Override protected void onDestroy() {
        if (engine != 0) { close(engine); engine = 0; }
        super.onDestroy();
    }
    @Override public void onBackPressed() {
        if (pack && view != null) {
            view.queueEvent(() -> touch(engine,4,0,0,0));
        } else {
            super.onBackPressed();
        }
    }
    private final class CoastView extends GLSurfaceView implements GLSurfaceView.Renderer {
        CoastView(){
            super(IslandActivity.this);
            setEGLContextClientVersion(3);
            setEGLConfigChooser(8,8,8,8,24,0);
            setPreserveEGLContextOnPause(true);
            setRenderer(this);
            setRenderMode(RENDERMODE_CONTINUOUSLY);
        }
        @Override public void onSurfaceCreated(GL10 gl,EGLConfig config){ surface(engine); }
        @Override public void onSurfaceChanged(GL10 gl,int w,int h){ resize(engine,w,h); }
        @Override public void onDrawFrame(GL10 gl){
            if (!resumed || failed || engine == 0) return;
            int status = render(engine,System.nanoTime(),audible);
            pack = status == 1;
            if (status < 0) {
                failed = true;
                runOnUiThread(() -> {
                    Toast.makeText(IslandActivity.this, "3D描画の初期化に失敗しました", Toast.LENGTH_LONG).show();
                    finish();
                });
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
