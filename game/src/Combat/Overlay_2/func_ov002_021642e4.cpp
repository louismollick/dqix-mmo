#include "Memory/SafeAllocator.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void *func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int *globalFlags, unsigned int mask);
extern "C" int GetInventoryItemByID(char *arg0, int arg1, int arg2);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void func_ov002_0215d864(char *arg0);
extern "C" void UpdatePageArrowTouch_ov002_02161b98(char *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(char *menu);
extern "C" void ReopenItemInfoPanel_ov023_021dc9e8(char *panel, SafeAllocator *allocator, int itemId, char *itemTable, int addedFlags);
extern "C" void InitItemInfoPanel_ov023_021dc134(char *panel, int itemId, int isEmbedded);
extern "C" void AllocateItemInfoPanelBuffers_ov023_021dbfd0(char *panel, SafeAllocator *allocator);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(char *panel, int itemId);
extern "C" void CloseItemInfoPanel_ov023_021dca88(char *panel);

// USA: UpdateImportantItemsWindow_ov002_021642e4
#if defined(jpn)
extern "C" ARM void UpdateImportantItemsWindow_ov002_021642e4(char *menu) {
    int step = *(int *) (menu + 0x1a88);
    char *panel = menu + 0x38;
    if (step == 0) {
        *(short *) (menu + 0x1ab0) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0xe20), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        func_ov002_0215d864(menu);
        SetGlobalFlags_020466e4((unsigned int *) func_020d6c00(), 1);
        if (*(int *) (menu + 0x22ac) & 1) {
            ((SafeAllocator *) (menu + 0x7c8))->Reset();
            ReopenItemInfoPanel_ov023_021dc9e8(panel, (SafeAllocator *) (menu + 0x7c8),
                                GetInventoryItemByID(menu, *(short *) (menu + 0x1ab0), *(signed char *) (menu + 0x1ae8)),
                                menu + 0x750, 0x50);
        } else {
            ((SafeAllocator *) (menu + 0x7c8))->Reset();
            InitItemInfoPanel_ov023_021dc134(panel,
                                GetInventoryItemByID(menu, *(short *) (menu + 0x1ab0), *(signed char *) (menu + 0x1ae8)), 0);
            struct Struct_ov002_02162e50 {
                char unknown_0_[0x6f0];
                unsigned short flags_6f0_;
            };
            ((Struct_ov002_02162e50 *) (panel))->flags_6f0_ |= 0x50;
            AllocateItemInfoPanelBuffers_ov023_021dbfd0(panel, (SafeAllocator *) (menu + 0x7c8));
            *(char **) (panel + 0x48) = menu + 0x750;
            *(int *) (menu + 0x22ac) |= 1;
        }
        (*(int *) (menu + 0x1a88))++;
    } else if (step == 1) {
        *(int *) (menu + 0x22ac) |= 4;
        UpdatePageArrowTouch_ov002_02161b98(menu);
        *(short *) (menu + 0x1ab0) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xe20));
        *(short *) (menu + 0x1aea) = GetInventoryItemByID(menu, *(short *) (menu + 0x1ab0), *(signed char *) (menu + 0x1ae8));
        SetItemInfoPanelItem_ov023_021dcae0(panel, *(short *) (menu + 0x1aea));
        if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + 0x1aea) = -1;
            *(short *) (menu + 0x1ab0) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            CloseItemInfoPanel_ov023_021dca88(panel);
        }
    }
}
#else
extern "C" ARM void UpdateImportantItemsWindow_ov002_021642e4(char *menu) {
    int step = *(int *) (menu + 0x1bc0);
    if (step == 0) {
        *(short *) (menu + 0x1be8) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0xec8), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        func_ov002_0215d864(menu);
        SetGlobalFlags_020466e4((unsigned int *) func_020d6c00(), 1);
        if (*(int *) (menu + 0x247c) & 1) {
            ((SafeAllocator *) (menu + 0x864))->Reset();
            ReopenItemInfoPanel_ov023_021dc9e8(menu + 0x50, (SafeAllocator *) (menu + 0x864),
                                GetInventoryItemByID(menu, *(short *) (menu + 0x1be8), *(signed char *) (menu + 0x1c20)),
                                menu + 0x7ec, 0x50);
        } else {
            ((SafeAllocator *) (menu + 0x864))->Reset();
            InitItemInfoPanel_ov023_021dc134(menu + 0x50,
                                GetInventoryItemByID(menu, *(short *) (menu + 0x1be8), *(signed char *) (menu + 0x1c20)), 0);
            struct Struct_ov002_02162e50 {
                char unknown_0_[0x774];
                unsigned short flags_774_;
            };
            ((Struct_ov002_02162e50 *) (menu + 0x50))->flags_774_ |= 0x50;
            AllocateItemInfoPanelBuffers_ov023_021dbfd0(menu + 0x50, (SafeAllocator *) (menu + 0x864));
            *(char **) (menu + 0x98) = menu + 0x7ec;
            *(int *) (menu + 0x247c) |= 1;
        }
        (*(int *) (menu + 0x1bc0))++;
    } else if (step == 1) {
        *(int *) (menu + 0x247c) |= 4;
        UpdatePageArrowTouch_ov002_02161b98(menu);
        *(short *) (menu + 0x1be8) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xec8));
        *(short *) (menu + 0x1c22) = GetInventoryItemByID(menu, *(short *) (menu + 0x1be8), *(signed char *) (menu + 0x1c20));
        SetItemInfoPanelItem_ov023_021dcae0(menu + 0x50, *(short *) (menu + 0x1c22));
        if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + 0x1c22) = -1;
            *(short *) (menu + 0x1be8) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            CloseItemInfoPanel_ov023_021dca88(menu + 0x50);
        }
    }
}
#endif
