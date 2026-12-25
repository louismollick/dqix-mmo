#if defined(jpn)
#define R(j,u) (j)
#define data_ov024_021ff8c8 data_ov023_021feb44
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

struct ScriptValue_ov011_02184c30 {
    int type_0_;
    union { int unknown_0_; float unknown1_0_; } value_4_;
};

struct Struct_ov011_02188184_2 {
    ScriptValue_ov011_02184c30 id_0_;
    ScriptValue_ov011_02184c30 heapId_8_;
    ScriptValue_ov011_02184c30 x_10_;
    ScriptValue_ov011_02184c30 y_18_;
    ScriptValue_ov011_02184c30 width_20_;
    ScriptValue_ov011_02184c30 height_28_;
    ScriptValue_ov011_02184c30 unknown_30_;
};

extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);
extern "C" ARM void* GetCurrentMenu_ov017_021b2164(void);
extern "C" ARM void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" ARM void* GetMenuObjectList_ov011_021849c8(void* menu);

struct Struct_ov011_02188184_3;
extern "C" ARM int InitMenuTouchArea_ov023_021fd320(struct Struct_ov011_02188184_3* touchArea, int menu, int id, int heapId, int x, int y, int width, int height, int arg8);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern int data_ov024_021ff8c8;

struct Struct_ov011_02188184 { void* pVtable_0_; char unknown_4_[0x30 - 4]; };

// USA: AddCurrentMenuTouchArea_ov011_02188184
extern "C" ARM int AddCurrentMenuTouchArea_ov011_02188184(struct Struct_ov011_02188184_2* params) {
    int id = func_ov011_02184c30(&params->id_0_);
    int heapId = func_ov011_02184c30(&params->heapId_8_);
    int x = func_ov011_02184c30(&params->x_10_);
    int y = func_ov011_02184c30(&params->y_18_);
    int width = func_ov011_02184c30(&params->width_20_);
    int height = func_ov011_02184c30(&params->height_28_);
    int var6 = func_ov011_02184c30(&params->unknown_30_);

    void* menu = GetCurrentMenu_ov017_021b2164();
    void* heap = func_ov011_021845f8(menu, heapId);
    if (heap == 0) return 0;

    ((SafeAllocator*)((char*)heap + 4))->GetSizeWithLargestBlockRemoved();
    void* object = ((SafeAllocator*)((char*)heap + 4))->Allocate(0x30);
    if (object == 0) return 0;

    struct Struct_ov011_02188184 objectTemplate;
    objectTemplate.pVtable_0_ = &data_ov024_021ff8c8;
    memcpy(object, &objectTemplate, sizeof(Struct_ov011_02188184));

    if (InitMenuTouchArea_ov023_021fd320((struct Struct_ov011_02188184_3*)object, (int)menu, id, heapId, x, y, width, height, var6) == 0) return 0;

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(menu), (struct MenuObject_ov004_0215c30c_2*)object);
    return 1;
}
