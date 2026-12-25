#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

struct ScriptValue_ov011_02184c30 {
    int type_0_;
    union { int unknown_0_; float unknown1_0_; } value_4_;
};

struct Struct_ov011_02187e20 {
    ScriptValue_ov011_02184c30 id_0_;
    ScriptValue_ov011_02184c30 heapId_8_;
};

extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);
extern "C" ARM void* GetCurrentMenu_ov017_021b2164(void);
extern "C" ARM void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" ARM void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" ARM int func_ov004_02167820(void* arg0, void* arg1, int arg2, int arg3);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern int data_ov004_021705f8;

struct Struct_ov011_02187e20_4 : OBJSpriteSet {
    Struct_ov011_02187e20_4() { Reset(); }
    ~Struct_ov011_02187e20_4() { Destroy(); }
};

struct Struct_ov011_02187e20_3 {
    char unknown_0_[4];
    StringList unknown_4_;
    char unknown_1c_[0x60 - 0x1c];
    Struct_ov011_02187e20_4 unknown_60_;
    char unknown_b4_[0xe4 - 0xb4];
};

struct Struct_ov011_02187e20_2 {
    void* pVtable_0_;
    char unknown_4_[0x20 - 4];
    SafeAllocator unknown_20_;
    Struct_ov011_02187e20_3 unknown_34_;

    Struct_ov011_02187e20_2() : pVtable_0_(&data_ov004_021705f8) {}
};

// USA: AddCurrentMenuQuestDisplay_ov011_02187e20
extern "C" ARM int AddCurrentMenuQuestDisplay_ov011_02187e20(struct Struct_ov011_02187e20* params) {
    int id = func_ov011_02184c30(&params->id_0_);
    int heapId = func_ov011_02184c30(&params->heapId_8_);

    void* menu = GetCurrentMenu_ov017_021b2164();
    void* heap = func_ov011_021845f8(menu, heapId);
    if (heap == 0) return 0;

    ((SafeAllocator*)((char*)heap + 4))->GetSizeWithLargestBlockRemoved();
    void* object = ((SafeAllocator*)((char*)heap + 4))->Allocate(0x118);
    if (object == 0) return 0;

    struct Struct_ov011_02187e20_2 objectTemplate;
    memcpy(object, &objectTemplate, sizeof(Struct_ov011_02187e20_2));

    if (func_ov004_02167820(object, menu, id, heapId) == 0) return 0;

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)objectList, (struct MenuObject_ov004_0215c30c_2*)object);
    return 1;
}
