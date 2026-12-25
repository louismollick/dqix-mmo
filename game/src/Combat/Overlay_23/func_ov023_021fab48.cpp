#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/OBJSpriteSet.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);

struct Struct_0205af18;
extern "C" void* GetSpriteSetMetatile_ov023_021fa854(char* spriteSet, unsigned int metatileIndex);
extern "C" void ReserveOBJPalette_ov023_021f6e10(void* objectList, int isSubScreen, unsigned int paletteIndex);
extern "C" int GetMessageWindow_020421a0();

extern "C" int func_ov023_021fad20(const void* arg0, const char* arg1, const void** arg2, unsigned int* arg3);

struct SpriteAnimationList_02043368;

struct Struct_ov023_021f6d14_2 { unsigned int startOffset_0_; int unknown_4_; void* pPrevious_8_; void* pNext_c_; };
struct Struct_ov023_021f6d14;
extern "C" void ReserveOBJVRAMRange_ov023_021f6d14(struct Struct_ov023_021f6d14* objectList, struct Struct_ov023_021f6d14_2* range);

extern const char gNCERExtension_ov023_021fec44[];
extern const char gNCGRExtension_ov023_021fec49[];
extern const char gNCLRExtension_ov023_021fec4e[];
extern const char gNANRExtension_ov023_021fec53[];

// USA: LoadMenuObjectSpriteSet_ov023_021fab48
extern "C" ARM void LoadMenuObjectSpriteSet_ov023_021fab48(void* object, void* menu, const void* archive, int archiveSize) {
#if defined(jpn)
 enum {Enum_ov023_021fab48_36=0x20, Enum_ov023_021fab48_96=0x5c, Enum_ov023_021fab48_108=0x68, Enum_ov023_021fab48_120=0x74, Enum_ov023_021fab48_124=0x78, Enum_ov023_021fab48_116=0x70, Enum_ov023_021fab48_114=0x6e, Enum_ov023_021fab48_728=0x228, Enum_ov023_021fab48_100=0x60, Enum_ov023_021fab48_732=0x22c, Enum_ov023_021fab48_740=0x234, Enum_ov023_021fab48_736=0x230, Enum_ov023_021fab48_742=0x236};
#else
 enum {Enum_ov023_021fab48_36=0x24, Enum_ov023_021fab48_96=0x60, Enum_ov023_021fab48_108=0x6c, Enum_ov023_021fab48_120=0x78, Enum_ov023_021fab48_124=0x7c, Enum_ov023_021fab48_116=0x74, Enum_ov023_021fab48_114=0x72, Enum_ov023_021fab48_728=0x2d8, Enum_ov023_021fab48_100=0x64, Enum_ov023_021fab48_732=0x2dc, Enum_ov023_021fab48_740=0x2e4, Enum_ov023_021fab48_736=0x2e0, Enum_ov023_021fab48_742=0x2e6};
#endif
    if (archive == 0 || archiveSize == 0) return;
    void* heap = func_ov011_021845f8(menu, *(unsigned short*)((char*)object + 8));
    if (heap == 0) return;
    ((SafeAllocator*)((char*)heap + 4))->GetSizeWithLargestBlockRemoved();

    const void* file;
    unsigned int fileSize;
    if (func_ov023_021fad20(archive, gNCERExtension_ov023_021fec44, &file, &fileSize) != 0) {
        ((OBJSpriteSet*)((char*)object + Enum_ov023_021fab48_36))->LoadFromNitroFile((void*)((void*)file), (int)fileSize, (SafeAllocator*)((char*)heap + 4));
    }
    if (func_ov023_021fad20(archive, gNCGRExtension_ov023_021fec49, &file, &fileSize) != 0) {
        ((OBJSpriteSet*)((char*)object + Enum_ov023_021fab48_36))->LoadFromNitroFile((void*)((void*)file), (int)fileSize, (SafeAllocator*)((char*)heap + 4));
    }
    if (func_ov023_021fad20(archive, gNCLRExtension_ov023_021fec4e, &file, &fileSize) != 0) {
        ((OBJSpriteSet*)((char*)object + Enum_ov023_021fab48_36))->LoadFromNitroFile((void*)((void*)file), (int)fileSize, (SafeAllocator*)((char*)heap + 4));
    }
    if (func_ov023_021fad20(archive, gNANRExtension_ov023_021fec53, &file, &fileSize) != 0) {
        void* spriteList = ((SafeAllocator*)((char*)heap + 4))->Allocate(8);
        if (spriteList != 0) {
            ((OBJSpriteSet::List*)((struct SpriteAnimationList_02043368*)spriteList))->Reset();
            *(void**)((char*)object + Enum_ov023_021fab48_96) = spriteList;
            ((OBJSpriteSet*)((char*)object + Enum_ov023_021fab48_36))->LoadFromNitroFile((void*)((void*)file), (int)fileSize, (SafeAllocator*)((char*)heap + 4));
        }
    }

    ((SafeAllocator*)((char*)heap + 4))->GetSizeWithLargestBlockRemoved();
    void* objectList;
    int usedObjVRAMEnd = *(int*)((char*)object + Enum_ov023_021fab48_108);
    objectList = GetMenuObjectList_ov011_021849c8(menu);
    *(int*)((char*)object + Enum_ov023_021fab48_120) = 0;
    *(int*)((char*)object + Enum_ov023_021fab48_124) = usedObjVRAMEnd;
    ReserveOBJVRAMRange_ov023_021f6d14((struct Struct_ov023_021f6d14*)objectList, (struct Struct_ov023_021f6d14_2*)((char*)object + Enum_ov023_021fab48_120));

    for (unsigned int i = 0; i < *(unsigned short*)((char*)object + Enum_ov023_021fab48_114); i++) {
        void* metatile = GetSpriteSetMetatile_ov023_021fa854((char*)object + Enum_ov023_021fab48_36, (unsigned short)i);
        if (metatile != 0) {
            int paletteIndex = ((int)((OBJSpriteSet*)((int)((char*)object + Enum_ov023_021fab48_36)))->GetMetatilePalette((const OBJSpriteSet::Metatile*)((struct Struct_0205af18*)metatile)));
            unsigned char isSubScreen = *(unsigned char*)((char*)object + Enum_ov023_021fab48_116);
            ReserveOBJPalette_ov023_021f6e10(objectList, isSubScreen, (unsigned int)paletteIndex);
        }
    }

    char* messageWindow = (char*)GetMessageWindow_020421a0();
    *(void**)(messageWindow + Enum_ov023_021fab48_728) = (char*)object + Enum_ov023_021fab48_36;
    *(int*)(messageWindow + Enum_ov023_021fab48_732) = *(int*)((char*)object + Enum_ov023_021fab48_100);
    *(short*)(messageWindow + Enum_ov023_021fab48_740) = 0;
    *(int*)(messageWindow + Enum_ov023_021fab48_736) = *(int*)((char*)object + Enum_ov023_021fab48_96);
    *(unsigned char*)(messageWindow + Enum_ov023_021fab48_742) = 1;
}
