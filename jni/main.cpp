// Pelacak versi 4
#include <mod/amlmod.h>
#include <dlfcn.h>
#include <stdio.h>

MYMOD(net.custom.markerprobe, MarkerProbe, 0.4, user)

static bool called = false;
static int lines = 0;

static void Write(const char* path, const char* s) {
    FILE* f = fopen(path, "a");
    if (f) { fprintf(f, "%s\n", s); fclose(f); }
}
static void Log(const char* s) {
    if (lines++ > 200) return;
    Write("/storage/emulated/0/Android_unprotected/data/com.rockstargames.gtasa/marker_log.txt", s);
    Write("/storage/emulated/0/Android_unprotected/data/com.rockstargames.gtasa/files/marker_log.txt", s);
    Write("/storage/emulated/0/Android/data/com.rockstargames.gtasa/files/marker_log.txt", s);
}

__attribute__((constructor)) static void Opened() { Log("v4: file .so dibuka"); }

DECL_HOOKv(WeaponEffectsRender) {
    if (!called) { called = true; Log("v4: Render dipanggil"); }
    WeaponEffectsRender();
}

ON_MOD_LOAD() {
    Log("v4: OnModLoad jalan");
    void* h = dlopen("libGTASA.so", RTLD_LAZY);
    if (!h) { Log("libGTASA tidak ditemukan"); return; }
    void* render = dlsym(h, "_ZN14CWeaponEffects6RenderEv");
    Log(render ? "Render: ketemu" : "Render: TIDAK ketemu");
    if (render) HOOK(WeaponEffectsRender, render);
    Log("v4: hook terpasang");
}
