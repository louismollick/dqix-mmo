#include <globaldefs.h>

extern "C" int GetMenuGridCursorCell_ov023_021f6558(void* menu, int gridId);
extern "C" void ClearShownQuestList_ov004_021660f4(void);
extern "C" void func_ov004_02165f2c(void);
extern "C" void func_ov004_02165ef4(void* arg0);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

struct Struct_ov004_02166b40 {
    char unknown_0_[0x48];
    short questCount_48_;
    short extraQuestCount_4a_;
    char unknown_4c_[4];
    unsigned char unknown_50_0_ : 6;
    unsigned char isExtraQuestList_50_6_ : 1;
    unsigned char isSortedByStatus_50_7_ : 1;
};
#if defined(jpn)
struct Struct_ov004_0217101c { unsigned int unknown_0_; struct Struct_ov004_02166b40* pQuestList_4_; };
extern Struct_ov004_0217101c gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c.pQuestList_4_
#else
extern struct Struct_ov004_02166b40* gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c
#endif

// USA: func_ov004_02166b40
#pragma optimize_for_size off
extern "C" ARM int func_ov004_02166b40(void* arg0) {
    struct Struct_ov004_02166b40* var0 = CONTEXT_VALUE;
    int var1 = GetMenuGridCursorCell_ov023_021f6558(arg0, 0x5a);
    short var2;
    if (var1 != 0xb4 && var1 == 0xb5) {
        var0->isExtraQuestList_50_6_ = 1;
        var0->isSortedByStatus_50_7_ = 1;
        var2 = var0->extraQuestCount_4a_;
    } else {
        var0->isExtraQuestList_50_6_ = 0;
        var0->isSortedByStatus_50_7_ = 1;
        var2 = var0->questCount_48_;
    }

    if (var2 != 0) {
        ClearShownQuestList_ov004_021660f4();
        func_ov004_02165f2c();
        func_ov004_02165ef4(arg0);
        QueueMenuScriptEntry_ov011_021848a0(arg0, 0x12d);
    } else {
        QueueMenuScriptEntry_ov011_021848a0(arg0, 0x66);
    }
    return 0;
}
