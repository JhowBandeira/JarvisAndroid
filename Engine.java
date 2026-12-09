package br.com.jgb.jarvis;
final class Engine {
 static { System.loadLibrary("jarvis"); }
 static native boolean load(byte[] path);
 static native byte[] generate(byte[][] roles,byte[][] messages,int limit);
 static native void stop(); static native void resetStop(); static native void unload();
}
