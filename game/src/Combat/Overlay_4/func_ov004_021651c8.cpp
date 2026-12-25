#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
#if defined(jpn)
extern "C" unsigned int func_ov023_021f6f10(void* arg0);
#define NODE_KIND_CALL func_ov023_021f6f10
#else
extern "C" int func_ov024_021f6f10(void* arg0);
#define NODE_KIND_CALL func_ov024_021f6f10
#endif
extern char* gTreasureMapScreen_ov004_02171010;

// USA: UpdateTreasureMapInfoTextLabels_ov004_021651c8
extern "C" ARM int UpdateTreasureMapInfoTextLabels_ov004_021651c8(void* menu) {
#if defined(jpn)
 enum { Enum_ov004_021651c8_2292 = 0x9f4, Enum_ov004_021651c8_2300 = 0x9fc };
#else
 enum { Enum_ov004_021651c8_2292 = 0x8f4, Enum_ov004_021651c8_2300 = 0x8fc };
#endif
    if (*(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_021651c8_2292) == 0) return 0;
    void* showInfoLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x1f5);
    if (showInfoLabel == NULL) return 0;
    if (NODE_KIND_CALL(showInfoLabel) != 1) return 0;

    unsigned char isInfoTextHiddenForShowLabel = *(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_021651c8_2300);
    if (isInfoTextHiddenForShowLabel == 0) {
        *((unsigned char*)showInfoLabel + 0xc) |= 0x8;
    } else if (isInfoTextHiddenForShowLabel == 1) {
        *((unsigned char*)showInfoLabel + 0xc) &= ~0x8;
    }

    void* hideInfoLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x1f6);
    if (hideInfoLabel == NULL) return 0;
    if (NODE_KIND_CALL(hideInfoLabel) != 1) return 0;

    unsigned char isInfoTextHiddenForHideLabel = *(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_021651c8_2300);
    if (isInfoTextHiddenForHideLabel == 0) {
        *((unsigned char*)hideInfoLabel + 0xc) &= ~0x8;
    } else if (isInfoTextHiddenForHideLabel == 1) {
        *((unsigned char*)hideInfoLabel + 0xc) |= 0x8;
    }
    return 0;
}
