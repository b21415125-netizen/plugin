// Tahap 1: plugin PELACAK. Belum mengganti marker, hanya mencatat cara game menggambarnya.
#include <mod/amlmod.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

MYMOD(net.custom.markerprobe, MarkerProbe, 0.1, user)

static const char* LOGFILE = "/storage/emulated/0/Android/data/com.rockstargames.gtasa/files/marker_log.txt";
static bool inMarker = false;
static int lines = 0;

static void Log(const char* s) {
    if (lines++ > 200) return;
    FILE* f = fopen(LOGFILE, "a");
    if (f) { fprintf(f, "%s\n", s); fclose(f); }
}

DECL_HOOKv(WeaponEffectsRender) {
    inMarker = true;
    WeaponEffectsRender();
    inMarker = false;
}

DECL_HOOK(int, Im2DRender, int type, void* verts, int num) {
    if (inMarker && verts && num > 0 && num <= 8) {
        char buf[600];
        int n = snprintf(buf, sizeof(buf), "type=%d num=%d data=", type, num);
        const unsigned int* w = (const unsigned int*)verts;
        // Semua verteks minimal 24 byte, jadi num*6 word aman dibaca
        for (int i = 0; i < num * 6 && n < 580; ++i)
            n += snprintf(buf + n, sizeof(buf) - n, "%08x ", w[i]);
        Log(buf);
    }
    return Im2DRender(type, verts, num);
}

ON_MOD_LOAD() {
    void* h = dlopen("libGTASA.so", RTLD_LAZY);
    if (!h) { Log("libGTASA tidak ditemukan"); return; }

    void* render = dlsym(h, "_ZN14CWeaponEffects6RenderEv");
    void* im2d = dlsym(h, "_Z28RwIm2DRenderPrimitive_BUGFIX15RwPrimitiveTypeP14RwOpenGLVertexi");
    if (!im2d) im2d = dlsym(h, "RwIm2DRenderPrimitive");
    if (!im2d) im2d = dlsym(h, "_Z21RwIm2DRenderPrimitive15RwPrimitiveTypeP14RwOpenGLVertexi");

    Log(render ? "Render: ketemu" : "Render: TIDAK ketemu");
    Log(im2d ? "Im2D: ketemu" : "Im2D: TIDAK ketemu");
    if (render) HOOK(WeaponEffectsRender, render);
    if (im2d) HOOK(Im2DRender, im2d);
}
