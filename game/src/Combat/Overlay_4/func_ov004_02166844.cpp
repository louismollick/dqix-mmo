#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov004_02166844_0 = 1, Enum_ov004_02166844_1 = 0, Enum_ov004_02166844_2402 = 0x790, Enum_ov004_02166844_6144 = 0x1400, Enum_ov004_02166844_356 = 0x394, Enum_ov004_02166844_392 = 0x3b8 };
#else
enum { Enum_ov004_02166844_0 = 0, Enum_ov004_02166844_1 = 1, Enum_ov004_02166844_2402 = 0x962, Enum_ov004_02166844_6144 = 0x1800, Enum_ov004_02166844_356 = 0x164, Enum_ov004_02166844_392 = 0x188 };
#endif

#include "Memory/SafeAllocator.h"
#include "Resource/QuestScript.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_0208b9a0 {
    unsigned int pEntries_0_;
    unsigned short count_4_, capacity_6_;
    unsigned int pQuestNumbers_8_;
    unsigned short questNumberCount_c_, textMask_e_;
};
extern "C" void InitQuestMessages_0208d82c(struct Struct_0208b9a0* questMessages);
extern "C" int* GetQuestManager_02094d6c(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int* displayWindow, int layers, int isEffectEnabled);
extern "C" void* func_0205ec34(void);
extern "C" void func_02095b30(int* arg0, int arg1);
extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* FindMenuQuestDisplay_ov004_02165e70(void* menu, int id);

extern void* gQuestList_ov004_0217101c[2];
extern int gQuestListHeapSize_ov004_0217059c;

struct Struct_ov004_02166844 {
    int pQuests_0_, pExtraQuests_4_, pFirstShownQuest_8_;
    Struct_0208b9a0 questMessages_c_;
    SafeAllocator allocators_1c_[2];
    int loadTaskId_44_;
    short questCount_48_, extraQuestCount_4a_, shownQuestCount_4c_, questMessageCount_4e_;
    unsigned char loadStep_50_0_ : 6;
    unsigned char isExtraQuestList_50_6_ : 1;
    unsigned char isSortedByStatus_50_7_ : 1;
    unsigned char savedQuestStates_51_[0x66];
    int pSavedQuestRecords_b8_;
};

// USA: OpenQuestList_ov004_02166844
extern "C" ARM int OpenQuestList_ov004_02166844(void* menu) {
    char* heap;
    gQuestList_ov004_0217101c[Enum_ov004_02166844_0] = 0;
    int* questManager = GetQuestManager_02094d6c();
    char* flagManager = (char*)func_0205ec34();
    heap = (char*)func_ov011_021845f8(menu, 0);
    if (heap == 0) {
        return 0;
    }

    gQuestList_ov004_0217101c[Enum_ov004_02166844_0] = ((SafeAllocator*)(heap + 4))->Allocate(sizeof(Struct_ov004_02166844));
    void* paletteColor = ((SafeAllocator*)(heap + 4))->Allocate(2);
    if (paletteColor != 0) {
        *(short*)paletteColor = 0x7de0;
        CleanInvalidateCacheRange((const void*)(paletteColor), 2);
        LoadToMainBGStandardPalette(paletteColor, 0x12, 2);
        CleanCacheRange(paletteColor, 2);
    }

    Struct_ov004_02166844* questList = (Struct_ov004_02166844*)gQuestList_ov004_0217101c[Enum_ov004_02166844_0];
    if (questList == 0) {
        return 0;
    }
    questList->pQuests_0_ = 0;
    questList->pExtraQuests_4_ = 0;
    questList->pFirstShownQuest_8_ = 0;
    InitQuestMessages_0208d82c(&questList->questMessages_c_);
    questList->allocators_1c_[0].ResetAllocatorPointer();
    questList->loadTaskId_44_ = -1;
    questList->questCount_48_ = 0;
    questList->extraQuestCount_4a_ = 0;
    questList->shownQuestCount_4c_ = 0;
    questList->questMessageCount_4e_ = 0;
    questList->loadStep_50_0_ = 0;
    questList->isExtraQuestList_50_6_ = 0;
    questList->isSortedByStatus_50_7_ = 1;
    memset(questList->savedQuestStates_51_, 0, sizeof(questList->savedQuestStates_51_));
    questList->pSavedQuestRecords_b8_ = 0;

    int heapSize = gQuestListHeapSize_ov004_0217059c;
    void* heapStart = ((SafeAllocator*)(heap + 4))->Allocate(heapSize);
    ((Struct_ov004_02166844*)gQuestList_ov004_0217101c[Enum_ov004_02166844_0])->allocators_1c_[0].CreateTypeA(heapStart, heapSize);
    heapSize = gQuestListHeapSize_ov004_0217059c;
    heapStart = ((SafeAllocator*)(heap + 4))->Allocate(heapSize);
    ((Struct_ov004_02166844*)gQuestList_ov004_0217101c[Enum_ov004_02166844_0])->allocators_1c_[1].CreateTypeA(heapStart, heapSize);

    char* questDisplay = (char*)FindMenuQuestDisplay_ov004_02165e70(menu, 7);
    if (questDisplay != 0) {
        unsigned short* questDisplayFields = (unsigned short*)(questDisplay + 0x34);
        questDisplayFields[0x6d] |= 0x10;
    }
    questDisplay[0x110] = 0;

    memcpy(((Struct_ov004_02166844*)gQuestList_ov004_0217101c[Enum_ov004_02166844_0])->savedQuestStates_51_, flagManager + 0x2cc, 0x66);
    ((Struct_ov004_02166844*)gQuestList_ov004_0217101c[Enum_ov004_02166844_0])->pSavedQuestRecords_b8_ = *(int*)((char*)questManager + 0xa0);
    LoadQuestRecords_020956b8((Struct_020956b8*)questManager, (SafeAllocator*)(heap + 4));
    func_02095b30(questManager, 1);

    gQuestList_ov004_0217101c[Enum_ov004_02166844_1] = 0;
    gQuestList_ov004_0217101c[Enum_ov004_02166844_1] = ((SafeAllocator*)(heap + 4))->Allocate(0x20);
    for (unsigned char i = 0; i < 8; i++) {
        ((void**)gQuestList_ov004_0217101c[Enum_ov004_02166844_1])[i] = 0;
        ((void**)gQuestList_ov004_0217101c[Enum_ov004_02166844_1])[i] = ((SafeAllocator*)(heap + 4))->Allocate(0x80);
    }

    char* messageWindow = (char*)GetMessageWindow_020421a0();
    *(unsigned char*)(messageWindow + 0x1000 + Enum_ov004_02166844_2402) = 1;
    SetDisplayWindowInsideLayers_020e2d24((int*)(messageWindow + Enum_ov004_02166844_356 + Enum_ov004_02166844_6144), 9, 1);
    SetDisplayWindowInsideLayers_020e2d24((int*)(messageWindow + Enum_ov004_02166844_392 + Enum_ov004_02166844_6144), 0x19, 1);
    return 0;
}
