/* The air between DS consoles (see air.h): shared memory between the
 * processes of one PC, one ring of frames per sender (single writer, so no
 * locks), and each console's current tick. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "air.h"
#include "nds.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sched.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#endif

#define RING 128
#define INRING 8192                               /* frames of inputs kept (2 min 17 s) */
#define HASHN 64

typedef struct {
    volatile uint64_t count;                      /* frames written */
    volatile uint64_t read;                       /* the console's own position (writers don't overtake it by INRING) */
    uint8_t pad[48];
    volatile uint32_t v[INRING];
} AirInput;

typedef struct {
    volatile uint64_t tick;       /* next tick this console processes */
    volatile uint32_t gone;       /* stopped for good */
    volatile uint32_t attached;
    uint8_t pad[48];
} AirConsole;

typedef struct {
    volatile uint32_t magic, count;
    uint8_t pad0[56];
    AirConsole con[AIR_MAX];
    volatile uint64_t wr[AIR_MAX];                /* frames written by each sender */
    uint8_t pad1[64 - 8 * AIR_MAX % 64];
    volatile uint64_t rd[AIR_MAX][AIR_MAX];       /* rd[receiver][sender]: frames it has taken */
    AirFrame ring[AIR_MAX][RING];
    AirInput in[AIR_MAX];
    volatile uint64_t hash_frame[AIR_MAX][HASHN];  /* frame + 1 (0 = empty) */
    volatile uint64_t hash[AIR_MAX][HASHN];
} AirShared;

#define AIR_MAGIC 0x52494151u                    /* "QAIR" */

static AirShared* g_air;
static int g_me = -1, g_n;
static char g_air_name[160];                     /* the shared memory's name (not the browser's) */
void (*air_idle_hook)(void);

/* frames taken from the rings with rx_tick <= now, not yet delivered */
#define LOCAL 64
static AirFrame g_q[LOCAL];
static uint64_t g_qseq[LOCAL];
static int g_qn;
static uint64_t g_pulled_seq;

/* Every access to the shared air goes through these. Natively the air is
 * mapped into this process. In the browser each console is its own wasm
 * instance in its own Worker, so the air can't be in any one console's
 * memory: it is a SharedArrayBuffer the page hands every Worker (Module.air),
 * reached through small JS imports. g_air is then only the base the field
 * offsets are taken from, an address no wasm memory reaches (a stray direct
 * access traps instead of silently reading this console's own memory). */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define AIR_BASE ((uintptr_t)0xC0000000u)
static inline uint32_t air_off(const volatile void* p) { return (uint32_t)((uintptr_t)p - AIR_BASE); }
/* Waiting (relax) parks on the bell; every store rings it, and wakes
 * sleepers only if there are any (Module.airI32[0] counts them, [1] is the bell). */
EM_JS(int, air_js_attach, (uint32_t size), {
    const a = Module.air;
    if (!a || a.byteLength < size + 64) return 0;
    Module.airU8 = new Uint8Array(a, 64); Module.airI32 = new Int32Array(a, 0, 16);
    Module.airI32x = new Int32Array(a, 64); Module.airI64 = new BigUint64Array(a, 64);
    Module.airRing = () => { const b = Module.airI32; Atomics.add(b, 1, 1); if (Atomics.load(b, 0)) Atomics.notify(b, 1); };
    return 1;
});
EM_JS(uint64_t, air_js_ld64, (uint32_t off), { return Atomics.load(Module.airI64, off >> 3); });
EM_JS(void, air_js_st64, (uint32_t off, uint64_t v), { Atomics.store(Module.airI64, off >> 3, v); Module.airRing(); });
EM_JS(uint32_t, air_js_ld32, (uint32_t off), { return Atomics.load(Module.airI32x, off >> 2); });
EM_JS(void, air_js_st32, (uint32_t off, uint32_t v), { Atomics.store(Module.airI32x, off >> 2, v); Module.airRing(); });
EM_JS(void, air_js_get, (void* dst, uint32_t off, uint32_t n), { HEAPU8.set(Module.airU8.subarray(off, off + n), dst); });
EM_JS(void, air_js_put, (uint32_t off, const void* src, uint32_t n), { Module.airU8.set(HEAPU8.subarray(src, src + n), off); });
/* returns the bell; sleeps (up to ms) only while it still reads `seen` */
EM_JS(int, air_js_bell_wait, (int seen, double ms), {
    const b = Module.airI32;
    Atomics.add(b, 0, 1);
    if (Atomics.load(b, 1) === seen) Atomics.wait(b, 1, seen, ms);
    Atomics.sub(b, 0, 1);
    return Atomics.load(b, 1);
});
EM_JS(int, air_js_bell, (void), { return Atomics.load(Module.airI32, 1); });
static uint64_t ld(const volatile uint64_t* p) { return air_js_ld64(air_off(p)); }
static void st(volatile uint64_t* p, uint64_t v) { air_js_st64(air_off(p), v); }
static uint32_t ld32(const volatile uint32_t* p) { return air_js_ld32(air_off(p)); }
static void st32(volatile uint32_t* p, uint32_t v) { air_js_st32(air_off(p), v); }
static void air_get(void* dst, const volatile void* src, size_t n) { air_js_get(dst, air_off(src), (uint32_t)n); }
static void air_put(volatile void* dst, const void* src, size_t n) { air_js_put(air_off(dst), src, (uint32_t)n); }
#else
static uint64_t ld(const volatile uint64_t* p) { return __atomic_load_n(p, __ATOMIC_ACQUIRE); }
static void st(volatile uint64_t* p, uint64_t v) { __atomic_store_n(p, v, __ATOMIC_RELEASE); }
static uint32_t ld32(const volatile uint32_t* p) { return __atomic_load_n(p, __ATOMIC_ACQUIRE); }
static void st32(volatile uint32_t* p, uint32_t v) { __atomic_store_n(p, v, __ATOMIC_RELEASE); }
static void air_get(void* dst, const volatile void* src, size_t n) { memcpy(dst, (const void*)src, n); }
static void air_put(volatile void* dst, const void* src, size_t n) { memcpy((void*)dst, src, n); }
#endif
#define FRAME_HEAD offsetof(AirFrame, data)
/* a frame out of a ring: its header, then only the bytes it has */
static void read_frame(AirFrame* out, const AirFrame* f) {
    air_get(out, f, FRAME_HEAD);
    if (out->len > AIR_FRAME_MAX) out->len = AIR_FRAME_MAX;
    air_get(out->data, f->data, out->len);
}
static uint64_t frame_tick(const AirFrame* f) { return ld(&f->rx_tick); }

static double now_ms(void) {
#ifdef _WIN32
    static LARGE_INTEGER f; if (!f.QuadPart) QueryPerformanceFrequency(&f);
    LARGE_INTEGER c; QueryPerformanceCounter(&c); return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
#else
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
#endif
}
/* waiting for another console: spin briefly (it is usually microseconds
 * away), then let others run, and after a couple of milliseconds sleep in
 * short naps so a console waiting on a friend's buttons doesn't burn a core. */
static double g_wait_start;
static inline void cpu_relax(void) {                            /* a spin-wait hint to the CPU */
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_pause();
#elif defined(__aarch64__)
    __asm__ __volatile__("yield");
#endif
}
static void relax(unsigned* spins) {
    if (rt_yield()) return;                                     /* one of several consoles on a thread: let the others run */
    ++*spins;
#ifdef __EMSCRIPTEN__
    /* a Worker may block: spin a little, then sleep until some console stores something */
    static int seen;
    if (*spins < 64) return;
    int b = air_js_bell();
    if (b != seen) { seen = b; return; }                         /* something changed since the last look: look again */
    seen = air_js_bell_wait(seen, 5.0);
    return;
#endif
    if (*spins < 256) { cpu_relax(); return; }
    if (*spins == 256) g_wait_start = now_ms();
    if (now_ms() - g_wait_start < 2.0) {
#ifdef _WIN32
        SwitchToThread();
#else
        sched_yield();
#endif
        return;
    }
#ifdef _WIN32
    Sleep(1);
#else
    static long nap = -1; if (nap < 0) { const char* e = getenv("DQIX_NAP_US"); nap = e ? atol(e) * 1000 : 250000; }   /* tests: Windows naps ~1-2 ms */
    struct timespec t = { 0, nap }; nanosleep(&t, NULL);
#endif
}
/* what this console is waiting for right now (for the window and the session log) */
static struct { int kind, k; uint64_t want, have; double since; } g_wait;
enum { W_NONE, W_TICK, W_RING, W_INPUT, W_INRING };
static char g_names[AIR_MAX][32];
void air_set_name(int k, const char* name) { if (k >= 0 && k < AIR_MAX) snprintf(g_names[k], sizeof g_names[k], "%s", name); }
static const char* who(int k) {
    static char b[48];
    if (k >= 0 && k < AIR_MAX && g_names[k][0]) snprintf(b, sizeof b, "%s's", g_names[k]); else snprintf(b, sizeof b, "player %d's", k + 1);
    return b;
}
static void wait_begin(int kind, int k, uint64_t want) { g_wait.kind = kind; g_wait.k = k; g_wait.want = want; g_wait.since = 0; }
static void wait_end(void) { g_wait.kind = W_NONE; }
double air_waiting_ms(void) { return g_wait.kind && g_wait.since > 0 ? now_ms() - g_wait.since : 0; }
int air_wait_describe(char* buf, size_t n, int* console) {
    if (!g_wait.kind || !g_air) return 0;
    int k = g_wait.k;
    *console = k;
    switch (g_wait.kind) {
    case W_TICK: snprintf(buf, n, "waiting for %s DS to catch up (it is at tick %llu, this one needs %llu)", who(k),
                          (unsigned long long)ld(&g_air->con[k].tick), (unsigned long long)g_wait.want); break;
    case W_RING: snprintf(buf, n, "waiting for %s DS to take its wireless frames", who(k)); break;
    case W_INPUT: snprintf(buf, n, "waiting for %s buttons for frame %llu (have up to %llu)", who(k),
                           (unsigned long long)g_wait.want, (unsigned long long)ld(&g_air->in[k].count)); break;
    case W_INRING: snprintf(buf, n, "waiting for %s DS to use up its buttons", who(k)); break;
    }
    return 1;
}
/* every console's progress, one line (session log) */
void air_status(char* buf, size_t n) {
    buf[0] = 0;
    if (!g_air) return;
    size_t o = 0;
    for (int k = 0; k < g_n && o < n; k++)
        o += (size_t)snprintf(buf + o, n - o, "%sP%d tick %llu in %llu/%llu%s", k ? ", " : "", k + 1,
                              (unsigned long long)ld(&g_air->con[k].tick), (unsigned long long)ld(&g_air->in[k].read),
                              (unsigned long long)ld(&g_air->in[k].count), ld32(&g_air->con[k].gone) ? " gone" : "");
}

/* The radio was off up to this tick: frames that reached this console by then
 * went unheard. While the radio is off this console doesn't wait for the
 * others, so some of those frames may only be written later - they must
 * still go unheard, or what is heard would depend on how fast each PC runs
 * (the PCs of a session would drift apart). */
static uint64_t g_deaf_until;

/* While waiting, take such unheard frames out of the rings: a console far
 * behind may be sending them, and with its ring to us full it would wait
 * for us while we wait for it (seen with 4 PCs in co-op: a console whose
 * radio came back on 1.4 s ahead of the others). Which frames go is decided
 * by their ticks alone, so it is the same on every PC. */
static void drain_deaf(void) {
    if (!g_air) return;
    for (int k = 0; k < g_n; k++) {
        if (k == g_me) continue;
        uint64_t r0 = ld(&g_air->rd[g_me][k]), r = r0;
        while (r < ld(&g_air->wr[k]) && frame_tick(&g_air->ring[k][r % RING]) <= g_deaf_until) r++;
        if (r != r0) st(&g_air->rd[g_me][k], r);
    }
}

/* wait helper: calls the idle hook every 15 ms or so */
static void waiting(double* last) {
    drain_deaf();
    double t = now_ms();
    if (g_wait.kind && g_wait.since == 0) g_wait.since = t;
    if (*last == 0) *last = t;
    else if (t - *last > 15) { *last = t; if (air_idle_hook) air_idle_hook(); }
}

/* this console is switched off: nobody waits for it any more */
static void air_leave(void) { if (g_air && g_me >= 0) st32(&g_air->con[g_me].gone, 1); }
void air_leave_now(void) { air_leave(); }
/* how far all the consoles have got, together (a host sees whether anything moved) */
uint64_t air_progress(void) {
    if (!g_air) return 0;
    uint64_t p = 0;
    for (int k = 0; k < g_n; k++) p += ld(&g_air->con[k].tick) + ld(&g_air->in[k].count) * 1000003u + ld(&g_air->in[k].read) * 7919u + ld32(&g_air->con[k].gone);
    return p;
}

int air_init(const char* name, int index, int count) {
    if (count < 1 || count > AIR_MAX || index < 0 || index >= count) return 0;
    size_t size = sizeof(AirShared);
    char nm[160];
#ifdef __EMSCRIPTEN__
    (void)nm;
    if (!air_js_attach((uint32_t)size)) { LOG_WARN("air: the page gave no SharedArrayBuffer of %u bytes (Module.air)\n", (unsigned)size + 64); return 0; }
    g_air = (AirShared*)AIR_BASE;
#elif defined(_WIN32)
    snprintf(nm, sizeof nm, "Local\\dqix-air-%s", name);
    HANDLE h = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, (DWORD)size, nm);
    if (!h) { LOG_WARN("air: cannot create shared memory %s\n", nm); return 0; }
    g_air = (AirShared*)MapViewOfFile(h, FILE_MAP_ALL_ACCESS, 0, 0, size);
#else
    snprintf(nm, sizeof nm, "/dqix-air-%s", name);
    snprintf(g_air_name, sizeof g_air_name, "%s", nm);
    int fd = shm_open(nm, O_CREAT | O_RDWR, 0600);
    if (fd < 0) { LOG_WARN("air: cannot open shared memory %s\n", nm); return 0; }
    /* macOS: a POSIX shared memory object can only be sized once; the second console finds it sized */
    if (ftruncate(fd, (off_t)size) != 0) { struct stat st; if (fstat(fd, &st) != 0 || (size_t)st.st_size < size) { close(fd); return 0; } }
    void* p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    g_air = p == MAP_FAILED ? NULL : (AirShared*)p;
#endif
    if (!g_air) return 0;
    if (ld32(&g_air->magic) != AIR_MAGIC) { st32(&g_air->count, (uint32_t)count); st32(&g_air->magic, AIR_MAGIC); }
    g_me = index; g_n = count;
    st32(&g_air->con[g_me].attached, 1);
#ifdef _WIN32
    { HMODULE w = LoadLibraryA("winmm.dll");                    /* 1 ms sleeps instead of 15.6 ms */
      typedef unsigned (__stdcall *TBP)(unsigned); TBP tbp = w ? (TBP)(void*)GetProcAddress(w, "timeBeginPeriod") : NULL;
      if (tbp) tbp(1); }
#endif
    atexit(air_leave);
    LOG_INFO("air: console %d of %d (%s)\n", index + 1, count, name);
    return 1;
}

int air_active(void) { return g_air != NULL; }
/* The shared memory's name goes once every console has it mapped (the memory stays until they all
 * end): nothing else joins later, and a name left behind would hold the memory after them. */
void air_forget_name(void) {
#if !defined(_WIN32) && !defined(__EMSCRIPTEN__)
    if (!g_air || !g_air_name[0]) return;
    for (int k = 0; k < g_n; k++) if (!ld32(&g_air->con[k].attached)) return;
    shm_unlink(g_air_name);
    g_air_name[0] = 0;
#endif
}
int air_index(void) { return g_me; }
int air_count(void) { return g_n; }
void air_set_gone(int index) { if (g_air && index >= 0 && index < g_n) st32(&g_air->con[index].gone, 1); }

void air_reach(uint64_t tick, int listening) {
    if (!g_air) return;
    st(&g_air->con[g_me].tick, tick);
    if (!listening || tick <= AIR_LOOKAHEAD) return;
    uint64_t need = tick - AIR_LOOKAHEAD;
    for (int k = 0; k < g_n; k++) {
        if (k == g_me) continue;
        unsigned spins = 0; double last = 0;
        if (ld(&g_air->con[k].tick) >= need || ld32(&g_air->con[k].gone)) continue;
        wait_begin(W_TICK, k, need);
        while (ld(&g_air->con[k].tick) < need && !ld32(&g_air->con[k].gone)) { relax(&spins); waiting(&last); }
        wait_end();
    }
}

void air_send(uint64_t rx_tick, int kind, int aid, uint32_t cmd_id, const uint8_t* data, int len) {
    if (!g_air || len <= 0) return;
    if (len > AIR_FRAME_MAX) len = AIR_FRAME_MAX;
    uint64_t w = ld(&g_air->wr[g_me]);
    /* ring full: wait until every receiver that is still around has taken the oldest */
    for (int k = 0; k < g_n; k++) {
        if (k == g_me) continue;
        unsigned spins = 0; double last = 0;
        wait_begin(W_RING, k, w);
        while (w - ld(&g_air->rd[k][g_me]) >= RING && !ld32(&g_air->con[k].gone)) { relax(&spins); waiting(&last); }
        wait_end();
    }
    AirFrame* f = &g_air->ring[g_me][w % RING], h;
    memset(&h, 0, FRAME_HEAD);
    h.rx_tick = rx_tick; h.cmd_id = cmd_id; h.kind = (uint8_t)kind; h.aid = (uint8_t)aid; h.from = (uint8_t)g_me;
    h.len = (uint16_t)len;
    air_put(f, &h, FRAME_HEAD);
    air_put(f->data, data, (size_t)len);
    st(&g_air->wr[g_me], w + 1);
}


/* move every frame that starts by `now` from the rings into the local queue, in (tick, sender) order */
static void pull(uint64_t now) {
    for (;;) {
        int best = -1; uint64_t bt = 0;
        for (int k = 0; k < g_n; k++) {
            if (k == g_me) continue;
            uint64_t r = ld(&g_air->rd[g_me][k]);
            if (r >= ld(&g_air->wr[k])) continue;
            uint64_t t = frame_tick(&g_air->ring[k][r % RING]);
            if (t <= g_deaf_until) { st(&g_air->rd[g_me][k], r + 1); k--; continue; }   /* sent while we were deaf */
            if (t > now) continue;
            if (best < 0 || t < bt) { best = k; bt = t; }
        }
        if (best < 0) return;
        uint64_t r = ld(&g_air->rd[g_me][best]);
        const AirFrame* f = &g_air->ring[best][r % RING];
        AirFrame h; air_get(&h, f, FRAME_HEAD);
        if (h.kind == AIR_REPLY && (int)(h.cmd_id >> 28) != g_me) { st(&g_air->rd[g_me][best], r + 1); continue; }   /* a reply to another host */
        if (g_qn == LOCAL) { memmove(&g_q[0], &g_q[1], sizeof(AirFrame) * (LOCAL - 1)); memmove(&g_qseq[0], &g_qseq[1], 8 * (LOCAL - 1)); g_qn--; }
        read_frame(&g_q[g_qn], f);
        g_qseq[g_qn++] = g_pulled_seq++;
        st(&g_air->rd[g_me][best], r + 1);
    }
}

static void drop(int i) {
    memmove(&g_q[i], &g_q[i + 1], sizeof(AirFrame) * (size_t)(g_qn - i - 1));
    memmove(&g_qseq[i], &g_qseq[i + 1], 8 * (size_t)(g_qn - i - 1));
    g_qn--;
}

int air_recv(uint64_t now, AirFrame* out) {
    if (!g_air) return 0;
    pull(now);
    for (int i = 0; i < g_qn; i++) {
        if (g_q[i].kind != AIR_FRAME) continue;
        *out = g_q[i];
        drop(i);
        return 1;
    }
    return 0;
}

void air_skip(uint64_t now) {
    if (!g_air) return;
    if (now > g_deaf_until) g_deaf_until = now;
    pull(now);
    g_qn = 0;
}

int air_take_reply(uint64_t now, uint32_t cmd_id, int aid, AirFrame* out) {
    if (!g_air) return 0;
    pull(now);
    for (int i = 0; i < g_qn; i++) {
        if (g_q[i].kind != AIR_REPLY || g_q[i].cmd_id != cmd_id || g_q[i].aid != aid) continue;
        *out = g_q[i];
        drop(i);
        return 1;
    }
    /* replies to older CMDs are of no use any more */
    for (int i = 0; i < g_qn;) { if (g_q[i].kind == AIR_REPLY && g_q[i].cmd_id != cmd_id) drop(i); else i++; }
    return 0;
}

#ifdef __EMSCRIPTEN__
/* Where things are in the air, for the page (apps/web/src/visit/air.ts): it
 * writes the buttons that come over the network into the input rings and
 * reads this PC's own console's ring and the fingerprints, straight from the
 * SharedArrayBuffer (offsets from its byte 64, after the bell). */
EMSCRIPTEN_KEEPALIVE void dqix_air_layout(uint32_t* out) {
    out[0] = sizeof(AirShared);
    out[1] = offsetof(AirShared, in); out[2] = sizeof(AirInput);
    out[3] = offsetof(AirInput, count); out[4] = offsetof(AirInput, read); out[5] = offsetof(AirInput, v); out[6] = INRING;
    out[7] = offsetof(AirShared, hash_frame); out[8] = offsetof(AirShared, hash); out[9] = HASHN;
    out[10] = offsetof(AirShared, con); out[11] = sizeof(AirConsole); out[12] = offsetof(AirConsole, gone);
}
#endif

/* DQIX_AIR="name,index,count" (tests: several copies on one PC). */
void air_init_from_env(void) {
    static int done; if (done) return; done = 1;
    const char* e = getenv("DQIX_AIR");
    if (!e) return;
    char name[64]; int idx, cnt;
    if (sscanf(e, "%63[^,],%d,%d", name, &idx, &cnt) == 3) air_init(name, idx, cnt);
}

/* ---------------------------------------------------------------- inputs */
void air_input_put(int k, uint64_t frame, uint32_t v) {
    if (!g_air || k < 0 || k >= g_n) return;
    AirInput* in = &g_air->in[k];
    uint64_t c = ld(&in->count);
    if (frame < c) return;                                    /* already there */
    while (c <= frame) {
        unsigned spins = 0; double last = 0;
        wait_begin(W_INRING, k, c);
        while (c - ld(&in->read) >= INRING && !ld32(&g_air->con[k].gone)) { relax(&spins); waiting(&last); }
        wait_end();
        st32(&in->v[c % INRING], c == frame ? v : 0);
        c++;
        st(&in->count, c);
    }
}
uint64_t air_input_count(int k) { return g_air && k >= 0 && k < g_n ? ld(&g_air->in[k].count) : 0; }
int air_input_peek(int k, uint64_t frame, uint32_t* v) {
    if (!g_air || k < 0 || k >= g_n) return 0;
    AirInput* in = &g_air->in[k];
    uint64_t c = ld(&in->count);
    if (frame >= c || c - frame > INRING) return 0;
    *v = ld32(&in->v[frame % INRING]);
    return 1;
}
uint32_t air_input_get(int k, uint64_t frame) {
    AirInput* in = &g_air->in[k];
    unsigned spins = 0; double last = 0;
    wait_begin(W_INPUT, k, frame);
    while (ld(&in->count) <= frame) { relax(&spins); waiting(&last); }
    wait_end();
    uint32_t v = ld32(&in->v[frame % INRING]);
    if (k == g_me) st(&in->read, frame);
    return v;
}

/* ---------------------------------------------------------------- fingerprints */
void air_hash_put(int k, uint64_t frame, uint64_t h) {
    if (!g_air || k < 0 || k >= g_n) return;
    int i = (int)((frame / 60) % HASHN);
    st(&g_air->hash[k][i], h);
    st(&g_air->hash_frame[k][i], frame + 1);
}
int air_hash_get(int k, uint64_t frame, uint64_t* h) {
    if (!g_air || k < 0 || k >= g_n) return 0;
    for (int i = 0; i < HASHN; i++)
        if (ld(&g_air->hash_frame[k][i]) == frame + 1) { *h = ld(&g_air->hash[k][i]); return 1; }
    return 0;
}
