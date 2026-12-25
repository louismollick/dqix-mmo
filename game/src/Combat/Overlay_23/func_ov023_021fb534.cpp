#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_0203be40 func_0203b898
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" void InitMenuObjectBase_ov023_021f6ed8(void* object);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" int FindFreeOBJIndices_ov023_021f6c90(void* objectList, int isSubScreen, int count);
extern "C" ARM void ReserveOBJIndices_ov023_021f6bec(void* objectList, int isSubScreen, unsigned int firstIndex, unsigned int count);
struct Struct_02075cdc;
extern "C" void InitOBJSPRSprite_02075cdc(struct Struct_02075cdc* sprite);
extern "C" void* func_0203bd08(void);
extern "C" void* func_0203be40(void);
extern "C" void* func_0203be4c(void);
extern "C" int func_ov023_021f6e5c(void* arg0, int arg1);
extern "C" void ReserveOBJPalette_ov023_021f6e10(void* objectList, int isSubScreen, unsigned int paletteIndex);
struct Struct_ov023_021fb534;
extern "C" void func_ov023_021fb8dc(struct Struct_ov023_021fb534* arg0, void* arg1);

// USA: InitOBJSPRSpriteMenuObject_ov023_021fb534
extern "C" ARM int InitOBJSPRSpriteMenuObject_ov023_021fb534(void* object, void* menu, unsigned short id, unsigned short heapId, unsigned int fileName, int isSubScreen) {
    InitMenuObjectBase_ov023_021f6ed8(object);
    *(unsigned short*)((char*)object + 0x4) = 0xc;
    *(unsigned short*)((char*)object + 0x6) = id;
    *(unsigned short*)((char*)object + 0x8) = heapId;
    *(unsigned short*)((char*)object + 0xa) = 0;
    *(unsigned int*)((char*)object + 0x10) = fileName;
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    int firstIndex = FindFreeOBJIndices_ov023_021f6c90(objectList, isSubScreen, 1);
    ReserveOBJIndices_ov023_021f6bec(objectList, isSubScreen, firstIndex, 1);
    InitOBJSPRSprite_02075cdc((struct Struct_02075cdc*)((char*)object + 0x20));
    void* oamBuffer;
    if (isSubScreen == 0) {
        func_0203bd08();
        oamBuffer = func_0203be40();
    } else {
        func_0203bd08();
        oamBuffer = func_0203be4c();
    }
    *(void**)((char*)object + 0x34) = (char*)oamBuffer + firstIndex * 8;
    *(unsigned int*)((char*)object + 0x58) = 0;
    int paletteIndex = func_ov023_021f6e5c(objectList, isSubScreen);
    ReserveOBJPalette_ov023_021f6e10(objectList, isSubScreen, paletteIndex);
    *(unsigned int*)((char*)object + 0x5c) = paletteIndex & 0xf;
    *(unsigned int*)((char*)object + 0x60) = 0;
    *(unsigned char*)((char*)object + 0x7e) = (unsigned char)isSubScreen;
    *(unsigned short*)((char*)object + 0xa4) = 0;
    memset((char*)object + 0x94, 0, 0x10);
    *(unsigned int*)((char*)object + 0xa8) = 0;
    *(unsigned int*)((char*)object + 0xac) = 0;
#if defined(jpn)
    *(unsigned char*)((char*)object + 0xb0) = 0;
#else
    *(unsigned char*)((char*)object + 0xb0) = 0;
    *(unsigned char*)((char*)object + 0xb1) = 0;
#endif
    func_ov023_021fb8dc((struct Struct_ov023_021fb534*)object, menu);
    return 1;
}
