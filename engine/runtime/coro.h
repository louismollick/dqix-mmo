/* Minimal coroutines: one native stack per game thread.
 * Windows uses Fibers, WebAssembly uses JSPI, everything else uses ucontext. */
#pragma once
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
typedef struct { LPVOID fiber; } Coro;
static inline void coro_init_main(Coro* c) { c->fiber = ConvertThreadToFiber(NULL); if (!c->fiber) c->fiber = GetCurrentFiber(); }
static inline void coro_create(Coro* c, void (*fn)(void), size_t stack) {
    c->fiber = CreateFiber(stack, (LPFIBER_START_ROUTINE)(void*)fn, NULL);
}
static inline void coro_switch(Coro* from, Coro* to) { (void)from; SwitchToFiber(to->fiber); }
#elif defined(__EMSCRIPTEN__)
/* WebAssembly with JSPI (-sJSPI -sJSPI_EXPORTS=main,coro_jspi_entry): every
 * coroutine is its own suspendable wasm stack, started by a promising export.
 * A switch resolves the target's pending promise (or starts it) and suspends
 * this stack on a promise of its own; the event loop's microtasks resume it.
 * JSPI switches the wasm stack only, so each coroutine also gets its own
 * shadow stack (Emscripten's in-memory C stack): its stack pointer is saved
 * when it switches out and restored when it runs again. */
#include <emscripten.h>
typedef struct { int id; } Coro;
/* threads.c keeps its Coros in fixed slots and starts a new coroutine in a
 * slot whose old one is dead (never resumed again), so ids and shadow stacks
 * belong to the slot's address and are reused: dropping the old promise lets
 * the browser free the dead coroutine's suspended wasm stack. */
#define CORO_JSPI_MAX 256
static void (*g_coro_jspi_fns[CORO_JSPI_MAX])(void);
static Coro* g_coro_jspi_slot[CORO_JSPI_MAX];
static char* g_coro_jspi_stack[CORO_JSPI_MAX];
static int g_coro_jspi_n = 1;                   /* 0 = main */
EMSCRIPTEN_KEEPALIVE void coro_jspi_entry(int id) { g_coro_jspi_fns[id](); }
EM_JS(void, coro_jspi_reset, (int id, void* top), {
    (Module.__coroSP || (Module.__coroSP = []))[id] = top;
    if (Module.__coroRes) Module.__coroRes[id] = null;
});
EM_ASYNC_JS(void, coro_jspi_switch, (int from, int to), {
    const R = Module.__coroRes || (Module.__coroRes = []), SP = Module.__coroSP || (Module.__coroSP = []);
    SP[from] = _emscripten_stack_get_current();
    const mine = new Promise(r => { R[from] = r; });
    const t = R[to];
    if (t) { R[to] = null; t(); }
    else queueMicrotask(() => { __emscripten_stack_restore(SP[to]); Module._coro_jspi_entry(to).catch(handleException); });   /* first run of `to` */
    await mine;
    __emscripten_stack_restore(SP[from]);
});
static inline void coro_init_main(Coro* c) { c->id = 0; }
static inline void coro_create(Coro* c, void (*fn)(void), size_t stack) {
    int id = 1;
    while (id < g_coro_jspi_n && g_coro_jspi_slot[id] != c) id++;
    if (id == g_coro_jspi_n) {
        if (id >= CORO_JSPI_MAX) abort();
        g_coro_jspi_n++;
        g_coro_jspi_slot[id] = c;
        g_coro_jspi_stack[id] = (char*)malloc(stack);
    }
    c->id = id;
    g_coro_jspi_fns[id] = fn;
    coro_jspi_reset(id, (void*)(((uintptr_t)(g_coro_jspi_stack[id] + stack)) & ~(uintptr_t)15));
}
static inline void coro_switch(Coro* from, Coro* to) { coro_jspi_switch(from->id, to->id); }
#else
/* ucontext starts a coroutine (setcontext, once); every switch after that is
 * _setjmp/_longjmp, which make no system call: swapcontext saves and restores
 * the signal mask on every switch, and the game switches threads (and to the
 * ARM7) hundreds of times a frame: most of the shadow's time once it draws
 * nothing (apps/shadow). glibc's fortified longjmp refuses to
 * jump to another stack: threads.c, the only user, is built without it (build.mk). */
#include <ucontext.h>
#include <setjmp.h>
typedef struct { ucontext_t ctx; void* stack; jmp_buf jb; int started; } Coro;
static inline void coro_init_main(Coro* c) { c->stack = NULL; c->started = 1; }
static inline void coro_create(Coro* c, void (*fn)(void), size_t stack) {
    getcontext(&c->ctx);
    c->stack = malloc(stack);
    c->ctx.uc_stack.ss_sp = c->stack;
    c->ctx.uc_stack.ss_size = stack;
    c->ctx.uc_link = NULL;
    makecontext(&c->ctx, fn, 0);
    c->started = 0;
}
static inline void coro_switch(Coro* from, Coro* to) {
    if (_setjmp(from->jb)) return;                  /* switched back to */
    if (to->started) _longjmp(to->jb, 1);
    to->started = 1; setcontext(&to->ctx);          /* its first run */
}
#endif
