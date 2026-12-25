#include <globaldefs.h>
#if defined(jpn)
#define REGIONAL_PARAMETER
#else
#define REGIONAL_PARAMETER int p5,
#endif
#include "Memory/SafeAllocator.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"

struct MenuObject_ov023_021f6ed8;
extern "C" ARM void InitMenuObjectBase_ov023_021f6ed8(struct MenuObject_ov023_021f6ed8* object);


struct BGLayer_02020cb8_5;

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);

struct BGLayer_0204b12c;

struct Struct_ov023_021f745c;
extern "C" ARM void LoadBackgroundMenuObjectFile_ov023_021f7a08(struct Struct_ov023_021f745c* object, void* menu);

// USA: InitBackgroundMenuObject_ov023_021f745c
extern "C" ARM int InitBackgroundMenuObject_ov023_021f745c(char* object, void* menu, int id, int heapId, REGIONAL_PARAMETER int fileName, int isSubScreen, int bgIndex, int priority) {
#if defined(jpn)
 enum {Enum_ov023_021f745c_40=0x24, Enum_ov023_021f745c_72=0x44, Enum_ov023_021f745c_80=0x4c, Enum_ov023_021f745c_82=0x4e};
#else
 enum {Enum_ov023_021f745c_40=0x28, Enum_ov023_021f745c_72=0x48, Enum_ov023_021f745c_80=0x50, Enum_ov023_021f745c_82=0x52};
#endif
    InitMenuObjectBase_ov023_021f6ed8((struct MenuObject_ov023_021f6ed8*)object);
    *(short*)(object + 0x4) = 2;
    *(void**)(object + 0x20) = menu;
    *(short*)(object + 0x6) = (short)id;
    *(short*)(object + 0x8) = (short)heapId;
    *(short*)(object + 0xa) = 0;
#if defined(jpn)

#else
    *(int*)(object + 0x24) = p5;
#endif

    *(int*)(object + 0x10) = fileName;
    *(int*)(object + Enum_ov023_021f745c_72) = 0;
    ((BGLayer*)((struct BGLayer_02020cb8*)(object + Enum_ov023_021f745c_40)))->Reset();
    ((BGLayer*)((unsigned char*)(object + Enum_ov023_021f745c_40)))->ConfigureTextMode(0);

    struct BGLayer_02020cb8* bgLayer = (struct BGLayer_02020cb8*)(object + Enum_ov023_021f745c_40);
    bgLayer->isSubScreen_1c_0_ = (unsigned char)isSubScreen;
    bgLayer->bgIndex_1c_4_ = (unsigned char)bgIndex;

    ((BGLayer*)(object + Enum_ov023_021f745c_40))->SetPriority(priority);
    ((BGLayer*)((struct BGLayer_02020cb8_5*)(object + Enum_ov023_021f745c_40)))->SetOffset(0, 0);

    void* heap = func_ov011_021845f8(menu, *(unsigned short*)(object + 0x8));
    if (heap == 0) return 0;

    ((BGLayer*)((struct BGLayer_0204b12c*)(object + Enum_ov023_021f745c_40)))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)((char*)heap + 4)));
    LoadBackgroundMenuObjectFile_ov023_021f7a08((struct Struct_ov023_021f745c*)object, menu);
    *(short*)(object + Enum_ov023_021f745c_80) = 0;
    *(short*)(object + Enum_ov023_021f745c_82) = 0;
    return 1;
}
