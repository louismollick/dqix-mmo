#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov004_0216e0c0_84 = 0x50, Enum_ov004_0216e0c0_32625 = 0x7c9d };
#else
enum { Enum_ov004_0216e0c0_84 = 0x54, Enum_ov004_0216e0c0_32625 = 0x7f71 };
#endif

#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
#if defined(jpn)
extern "C" void InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, void* arg4, int fileName, int isSubScreen, int bgIndex);
#else
extern "C" void InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, void* arg4, void* fileName, int isSubScreen, int bgIndex, int priority);
#endif

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char data_ov004_02170752;
extern char gTitleUpperDayBGFileName_ov004_02170761;
extern char gTitleUpperSunsetBGArchivePath_ov004_02170770;
extern char gTitleUpperSunsetBGFileName_ov004_02170780;
extern char gTitleUpperNightBGArchivePath_ov004_02170790;
extern char gTitleUpperNightBGFileName_ov004_021707a0;
extern char gBackgroundMenuObjectVtable_ov023_021fe4f0;

struct BackgroundMenuObject_ov004_0216e0c0 { void* pVtable_0_; char unknown_4_[Enum_ov004_0216e0c0_84 - 4]; };

// USA: AddTitleUpperBackground_ov004_0216e0c0
extern "C" ARM int AddTitleUpperBackground_ov004_0216e0c0(void* menu) {
    void* fileName = 0;
#if !defined(jpn)
    void* archivePath = 0;
#endif
    unsigned char titleBackgroundIndex = *((unsigned char*)GameState::GetInstance() + Enum_ov004_0216e0c0_32625);
    switch (titleBackgroundIndex) {
#if defined(jpn)
        case 0: fileName = &gTitleUpperDayBGFileName_ov004_02170761; break;
#else
        case 0: archivePath = &data_ov004_02170752; fileName = &gTitleUpperDayBGFileName_ov004_02170761; break;
#endif
#if defined(jpn)
        case 1: fileName = &gTitleUpperSunsetBGFileName_ov004_02170780; break;
#else
        case 1: archivePath = &gTitleUpperSunsetBGArchivePath_ov004_02170770; fileName = &gTitleUpperSunsetBGFileName_ov004_02170780; break;
#endif
#if defined(jpn)
        case 2: fileName = &gTitleUpperNightBGFileName_ov004_021707a0; break;
#else
        case 2: archivePath = &gTitleUpperNightBGArchivePath_ov004_02170790; fileName = &gTitleUpperNightBGFileName_ov004_021707a0; break;
#endif
    }

    void* heap = func_ov011_021845f8(menu, 3);
    if (!heap) {
        return 0;
    }
    ((SafeAllocator*)((char*)heap + 4))->GetSizeWithLargestBlockRemoved();
    void* object = ((SafeAllocator*)((char*)heap + 4))->Allocate(Enum_ov004_0216e0c0_84);
    if (!object) {
        return 0;
    }

    struct BackgroundMenuObject_ov004_0216e0c0 objectTemplate;
    objectTemplate.pVtable_0_ = &gBackgroundMenuObjectVtable_ov023_021fe4f0;
    memcpy(object, &objectTemplate, sizeof(BackgroundMenuObject_ov004_0216e0c0));

#if defined(jpn)
    InitBackgroundMenuObject_ov023_021f745c(object, menu, 0x69, 3, fileName, 1, 2, 0);
#else
    InitBackgroundMenuObject_ov023_021f745c(object, menu, 0x69, 3, archivePath, fileName, 1, 2, 0);
#endif

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(menu), (struct MenuObject_ov004_0215c30c_2*)object);
    return 0;
}
