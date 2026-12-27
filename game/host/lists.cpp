#include "host.h"

// Observe the list the input task actually polls, not the stack of open
// windows. Browser picks can only answer that task's own confirm test.
extern "C" {
struct {
    unsigned seen, revision;
    void *owner, *window, *layout;
    int page, index;
    unsigned confirm, requested;
    int target;
    short positions[36][2];
    unsigned accepted, expires;
} gList;

unsigned char* GetCursorTextWindow_0205d8c4(void*);
int GetMenuCursorsIndex_0205c570(void*);
void* FindMenuLayoutWindowEntryByTextId_020810b4(void*, short);

static unsigned tick() { return gHost.clock / CYCLES_PER_FRAME; }

static void observe(void* owner, void* window, void* layout, int page, int index) {
    if (gList.owner != owner || gList.window != window || gList.layout != layout ||
        gList.page != page || tick() > gList.expires) {
        ++gList.revision;
        gList.accepted = gList.confirm = 0;
        gList.index = index;
    }
    // A script grid can skip one poll while updating the selected row's
    // details. Preserve that row until its next poll. Only pick() on the
    // exact current tick can consume a submitted choice.
    gList.seen = tick();
    gList.expires = gList.seen + (owner == window && gList.index != index ? 3 : 2);
    gList.owner = owner;
    gList.window = window;
    gList.layout = layout;
    gList.page = page;
    gList.index = index;
}

void ObserveTextList(unsigned char* manager, int index) {
    if (!manager[0x95]) return;
    auto* window = GetCursorTextWindow_0205d8c4(manager);
    if (!window || *(int*)(window + 0x9c) != 3) return;
    observe(manager, window, nullptr, window[0xc4] + 256 * *(int*)(manager + 0x68), index);
}

void ObserveLayoutList(void* layout, short* selected, short id, int pages) {
    auto* window = FindMenuLayoutWindowEntryByTextId_020810b4(layout, id);
    if (window) observe(selected, window, layout, pages, id);
}

static bool pick(void* owner, int index) {
    if (gInput.yesNo || owner != gList.owner || tick() != gList.seen || index != gList.index) return false;
    gList.confirm = tick();
    // A handler can test the same edge twice (e.g. last row vs
    // other rows). Keep the result stable for this poll only.
    if (gList.target != index) return false;
    if (!gList.requested) return gList.accepted == tick() && gList.accepted != 0;
    if (gList.requested != gList.revision) return false;
    gList.accepted = tick();
    gList.requested = 0;
    ++gList.revision;
    return true;
}

bool PickTextList(void* manager) {
    return manager == gList.owner && !gList.layout && GetCursorTextWindow_0205d8c4(manager) == gList.window &&
           pick(manager, GetMenuCursorsIndex_0205c570(manager));
}

bool PickLayoutList(short* selected) {
    return selected && selected == gList.owner && gList.layout && pick(selected, *selected);
}

bool PickGrid(void* grid, void* menu, int page, int index, int count, bool canConfirm) {
    if (count < 2 || count > 36) return false;
    observe(grid, grid, menu, page, index);
    return canConfirm && pick(grid, index);
}

void GridPosition(int i, int x, int y) {
    gList.positions[i][0] = x;
    gList.positions[i][1] = y;
}
}
