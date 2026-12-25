#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov004_0216dfd8_84 = 0x50, Enum_ov004_0216dfd8_32625 = 0x7c9d };
#define data_ov004_02170708 data_ov004_02170fb4
#else
enum { Enum_ov004_0216dfd8_84 = 0x54, Enum_ov004_0216dfd8_32625 = 0x7f71 };
#endif

#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
#if defined(jpn)
extern "C" void InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, void* arg4, int fileName, int isSubScreen, int bgIndex);
#else
extern "C" void InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, int arg4, void* fileName, int isSubScreen, int bgIndex, int priority);
#endif

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char data_ov004_02170708;
extern char gTitleLowerSunsetBGPath_ov004_02170720;
extern char gTitleLowerNightBGPath_ov004_02170739;
extern char gBackgroundMenuObjectVtable_ov023_021fe4f0;

struct Struct_ov004_0216dfd8 { void* unknown_0_; char unknown_4_[Enum_ov004_0216dfd8_84 - 4]; };

// USA: func_ov004_0216dfd8
extern "C" ARM int func_ov004_0216dfd8(void* arg0) {
    void* var0 = 0;
    unsigned char var1 = *((unsigned char*)GameState::GetInstance() + Enum_ov004_0216dfd8_32625);
    switch (var1) {
        case 0: var0 = &data_ov004_02170708; break;
        case 1: var0 = &gTitleLowerSunsetBGPath_ov004_02170720; break;
        case 2: var0 = &gTitleLowerNightBGPath_ov004_02170739; break;
    }

    void* var2 = func_ov011_021845f8(arg0, 3);
    if (!var2) {
        return 0;
    }
    ((SafeAllocator*)((char*)var2 + 4))->GetSizeWithLargestBlockRemoved();
    void* var3 = ((SafeAllocator*)((char*)var2 + 4))->Allocate(Enum_ov004_0216dfd8_84);
    if (!var3) {
        return 0;
    }

    struct Struct_ov004_0216dfd8 var4;
    var4.unknown_0_ = &gBackgroundMenuObjectVtable_ov023_021fe4f0;
    memcpy(var3, &var4, sizeof(Struct_ov004_0216dfd8));

#if defined(jpn)
    InitBackgroundMenuObject_ov023_021f745c(var3, arg0, 0x67, 3, var0, 0, 3, 2);
#else
    InitBackgroundMenuObject_ov023_021f745c(var3, arg0, 0x67, 3, 0, var0, 0, 3, 2);
#endif

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(arg0), (struct MenuObject_ov004_0215c30c_2*)var3);
    return 0;
}
