#include <jni.h>
#include <link.h>
#include <cstring>
#include <cstdint>
#include <sys/mman.h>
#include <android/log.h>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "VNC", __VA_ARGS__)
#define MAXLEN 16

/* ===== BEDDEL HNA (offsets dyal l'version dyalek) ===== */
#define OFF_HEAD   0x1A2B3C4
#define OFF_RECOIL 0x2B3C4D5
#define OFF_DAMAGE 0x3C4D5E6
#define OFF_SEE    0x4D5E6F7
/* ====================================================== */

static uintptr_t g_base = 0;

static int cb(struct dl_phdr_info *i, size_t, void *) {
    if (strstr(i->dlpi_name, "libil2cpp.so")) { g_base = i->dlpi_addr; return 1; }
    return 0;
}
static uintptr_t base() {
    if (!g_base) dl_iterate_phdr(cb, nullptr);
    return g_base;
}

static void wr(uintptr_t a, const uint8_t *d, int n) {
    uintptr_t pg = a & ~0xFFFULL;
    size_t sz = ((a + n) - pg + 0xFFF) & ~0xFFFULL;
    mprotect((void *)pg, sz, PROT_READ | PROT_WRITE | PROT_EXEC);
    memcpy((void *)a, d, n);
    __builtin___clear_cache((char *)a, (char *)(a + n));
}

struct P { uintptr_t addr; uint8_t on[MAXLEN]; uint8_t off[MAXLEN]; int len; };

static P tbl[4];

extern "C" JNIEXPORT void JNICALL
Java_com_vnc_panel_Menu_Init(JNIEnv *, jclass) {
    uintptr_t b = base();
    if (!b) { LOG("libil2cpp ma tle9ach"); return; }

    tbl[0] = { b + OFF_HEAD,   {0x1F,0x00,0x00,0x71}, {0x1F,0x04,0x00,0x71}, 4 };
    tbl[1] = { b + OFF_RECOIL, {0xE0,0x43,0x20,0x1E,0xC0,0x03,0x5F,0xD6},
                              {0x1F,0x20,0x03,0xD5,0x1F,0x20,0x03,0xD5}, 8 };
    tbl[2] = { b + OFF_DAMAGE, {0x40,0x8F,0xA8,0x52,0x00,0x00,0x27,0x1E,0xC0,0x03,0x5F,0xD6},
                              {0x1F,0x20,0x03,0xD5,0x1F,0x20,0x03,0xD5,0x1F,0x20,0x03,0xD5}, 12 };
    tbl[3] = { b + OFF_SEE,    {0x00,0xF0,0xA7,0x52,0x00,0x00,0x27,0x1E,0xC0,0x03,0x5F,0xD6},
                              {0x1F,0x20,0x03,0xD5,0x1F,0x20,0x03,0xD5,0x1F,0x20,0x03,0xD5}, 12 };

    for (int i = 0; i < 4; i++)
        memcpy(tbl[i].off, (void *)tbl[i].addr, tbl[i].len);

    LOG("panel ready, base=%p", (void *)b);
}

extern "C" JNIEXPORT void JNICALL
Java_com_vnc_panel_Menu_Toggle(JNIEnv *, jclass, jint id, jboolean on) {
    if (id < 0 || id > 3 || !g_base) return;
    P &p = tbl[id];
    wr(p.addr, on ? p.on : p.off, p.len);
}
