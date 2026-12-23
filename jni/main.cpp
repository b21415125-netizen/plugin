// Pelacak versi 3
#include <mod/amlmod.h>
#include <dlfcn.h>
#include <stdio.h>

MYMOD(net.custom.markerprobe, MarkerProbe, 0.3, user)

static bool inMarker = false;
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

__attribute__((constructor)) static void Opened() { Log("v3: file .so dibuka"); }

DECL_HOOKv(WeaponEffectsRender) {
    inMarker = true;
