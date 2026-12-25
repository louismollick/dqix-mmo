#include <globaldefs.h>

struct MenuLayoutWindowEntryList_0207f0ac;

struct MenuLayoutWindowEntry_020807c4 {
    char unknown_0_[0xa];
    short tileX_a_;
    short tileY_c_;
};

extern "C" struct MenuLayoutWindowEntry_020807c4* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac* windowEntries, int windowId);

// USA: func_020807c4
extern "C" ARM void func_020807c4(void* arg0, int arg1, short* arg2, short* arg3) {
    struct MenuLayoutWindowEntry_020807c4* var0 = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)arg0 + 0xc), arg1);
    if (var0 != NULL) {
        *arg2 = var0->tileX_a_ << 3;
        *arg3 = var0->tileY_c_ << 3;
    }
}
