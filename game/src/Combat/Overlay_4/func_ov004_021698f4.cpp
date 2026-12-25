#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#if defined(jpn)

#define func_ov023_021f6524 func_ov004_02168f08
extern "C" void* func_ov004_02168fa4(void*, int);
#endif

extern "C" void* func_ov004_02168aa0(void* arg0, int arg1);
#define TYPE1_LOOKUP func_ov004_02168aa0
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);
extern "C" void func_ov023_021f8120(void* arg0);
extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void RemoveMenuObjectsInHeap_ov023_021f6844(void* objectList, int heapId);
struct Menu_ov004_02158dcc;
extern "C" void SetActiveMenuGrid_ov011_021849e0(struct Menu_ov004_02158dcc* menu, unsigned short gridId);
extern "C" void* func_ov023_021f6524(void* arg0, int arg1);
struct Struct_ov004_021698f4;
extern "C" void* ClearMenuGridCells_ov023_021f9c0c(struct Struct_ov004_021698f4* grid);
extern "C" void SetMenuSpritePaletteIndex_ov023_021fb274(void* menuSprite, int paletteIndex);
extern "C" void ShowOwnRecords_ov004_02169658(void* menu);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
struct Struct_ov004_0216986c {
#if defined(jpn)
 char unknown_0_[0x20];
#else
 char unknown1_0_[0x1a0];
#endif
 unsigned char isPalsListShown_1a0_; };
extern Struct_ov004_0216986c* gPalsMenu_ov004_02171030;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: SwitchToOwnRecords_ov004_021698f4
extern "C" ARM int SwitchToOwnRecords_ov004_021698f4(void* menu) {
    int hasClosedWindow = 0;
    void* ownRecordsButton = TYPE1_LOOKUP(menu, 0x1f);
    if (!ownRecordsButton) return 0;

#if defined(jpn)
    void* window = func_ov004_02168fa4(menu, 0x15);
#else
    void* window = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x15);
    if (!window || func_ov023_021f6f10(window) != 6) window = 0;
#endif

    if (window) {
        unsigned char* textWindow = (unsigned char*)window + 0x20;
        if (textWindow && IsTextWindowOpen_0204c7e0(textWindow)) {
            func_ov023_021f8120(window);
            void* heap = func_ov011_021845f8(menu, 2);
            if (heap) {
                RemoveMenuObjectsInHeap_ov023_021f6844(GetMenuObjectList_ov011_021849c8(menu), 2);
                ((SafeAllocator*)((char*)heap + 4))->Reset();
            }
            SetActiveMenuGrid_ov011_021849e0((struct Menu_ov004_02158dcc*)menu, 0);
            void* grid = func_ov023_021f6524(menu, 0x64);
            if (grid) {
                ClearMenuGridCells_ov023_021f9c0c((struct Struct_ov004_021698f4*)grid);
                hasClosedWindow = 1;
            }
        }
    }

    SetMenuSpritePaletteIndex_ov023_021fb274(ownRecordsButton, 2);
    ShowOwnRecords_ov004_02169658(menu);
    QueueMenuScriptEntry_ov011_021848a0(menu, 0x53);
    if (hasClosedWindow) {
        SetActiveMenuGrid_ov011_021849e0((struct Menu_ov004_02158dcc*)menu, 0x64);
    }

    if (gPalsMenu_ov004_02171030->isPalsListShown_1a0_ != 0) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    }
    gPalsMenu_ov004_02171030->isPalsListShown_1a0_ = 0;
    return 0;
}
