package com.androi.idroid;

/** What iDroid's camera code asks of its host app. */
final class Kernel {
    static java.io.File home(android.content.Context c) { return c.getFilesDir(); }
    static void shutdown() { }
}
