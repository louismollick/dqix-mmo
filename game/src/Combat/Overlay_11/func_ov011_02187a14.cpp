#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/SPRSprite.h"

struct ScriptValue_ov011_02184c30 {
    int type_0_;
    union { int unknown_0_; float unknown1_0_; } value_4_;
};

struct Struct_ov011_02187a14_2 {
    ScriptValue_ov011_02184c30 id_0_;
    ScriptValue_ov011_02184c30 heapId_8_;
    ScriptValue_ov011_02184c30 sourceId_10_;
};

extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);
extern "C" ARM void* GetCurrentMenu_ov017_021b2164(void);
extern "C" ARM void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" ARM void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" ARM int func_ov023_021f6f10(void* arg0);
extern "C" ARM void* func_ov011_021845f8(void* arg0, int arg1);

struct Struct_ov011_02185020_3;
#if defined(jpn)
extern "C" ARM Struct_ov011_02185020_3* func_ov011_02185110(Struct_ov011_02185020_3* arg0);
#else
extern "C" ARM Struct_ov011_02185020_3* func_ov011_02185110(Struct_ov011_02185020_3* arg0);
#endif
#if defined(jpn)
extern "C" ARM void* func_ov011_0218513c(void* arg0);
#else
extern "C" ARM void* func_ov011_0218513c(void* arg0);
#endif
extern "C" ARM int InitSPRSpriteMenuObject_ov023_021f6f20(void* object, int menu, int id, int heapId, int textureNodeId, unsigned int fileName);
extern "C" ARM void* GetMenuObjectSprite_ov023_021f7318(void* object);

struct Struct_02012fa4;
extern "C" ARM void func_ov023_021f7320(void* arg0);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

struct Struct_ov011_02187a14 {
    int unknown_0_[0xac / 4];
};

// USA: AddCurrentMenuSpriteClone_ov011_02187a14
extern "C" ARM int AddCurrentMenuSpriteClone_ov011_02187a14(struct Struct_ov011_02187a14_2* params) {
    int id = func_ov011_02184c30(&params->id_0_);
    int heapId = func_ov011_02184c30(&params->heapId_8_);
    int sourceId = func_ov011_02184c30(&params->sourceId_10_);

    void* menu = GetCurrentMenu_ov017_021b2164();
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* sourceObject = FindMenuObjectById_ov023_021f6880(objectList, sourceId);
    func_ov023_021f6f10(sourceObject);

    void* heap = func_ov011_021845f8(menu, heapId);
    if (heap == 0) return 0;

    ((SafeAllocator*)((char*)heap + 4))->GetSizeWithLargestBlockRemoved();
    void* object = ((SafeAllocator*)((char*)heap + 4))->Allocate(0xac);
    if (object == 0) return 0;

    Struct_ov011_02187a14 objectTemplate;
    func_ov011_02185110((Struct_ov011_02185020_3*)&objectTemplate);
    memcpy(object, &objectTemplate, sizeof(objectTemplate));

    if (InitSPRSpriteMenuObject_ov023_021f6f20(object, (int)menu, id, heapId, 0, 0) == 0) {
        func_ov011_0218513c(&objectTemplate);
        return 0;
    }

    void* sourceSprite = GetMenuObjectSprite_ov023_021f7318(sourceObject);
    void* sprite = GetMenuObjectSprite_ov023_021f7318(object);
    ((SPRSprite*)((struct Struct_02012fa4*)sourceSprite))->CloneTo((SPRSprite*)((struct Struct_02012fa4*)sprite));
    func_ov023_021f7320(object);
    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)objectList, (struct MenuObject_ov004_0215c30c_2*)object);
    func_ov011_0218513c(&objectTemplate);
    return 1;
}
