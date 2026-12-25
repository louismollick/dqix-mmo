#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

struct ScriptValue_ov011_02184c30 {
    int type_0_;
    union { int unknown_0_; float unknown1_0_; } value_4_;
};

struct Struct_ov011_02188658_2 {
    ScriptValue_ov011_02184c30 unknown_0_;
    ScriptValue_ov011_02184c30 unknown_8_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    ScriptValue_ov011_02184c30 unknown_20_;
    ScriptValue_ov011_02184c30 unknown_28_;
    ScriptValue_ov011_02184c30 unknown_30_;
};

extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);
extern "C" ARM void* GetCurrentMenu_ov017_021b2164(void);
extern "C" ARM void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" ARM void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" ARM int InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, int arg4, int fileName, int isSubScreen, int bgIndex, int priority);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char gBackgroundMenuObjectVtable_ov023_021fe4f0;

struct Struct_ov011_02188658 { void* unknown_0_; char unknown_4_[0x54 - 4]; };

// USA: func_ov011_02188658
extern "C" ARM int func_ov011_02188658(struct Struct_ov011_02188658_2* arg0) {
    int var0 = func_ov011_02184c30(&arg0->unknown_0_);
    int var1 = func_ov011_02184c30(&arg0->unknown_8_);
    int var2;
    if (arg0->unknown_10_ == 2) var2 = arg0->unknown_14_;
    else var2 = 0;
    if (var2 == 0) return 0;

    int var3;
    if (arg0->unknown_18_ == 2) var3 = arg0->unknown_1c_;
    else var3 = 0;
    if (var3 == 0) return 0;

    int var4 = func_ov011_02184c30(&arg0->unknown_20_);
    int var5 = func_ov011_02184c30(&arg0->unknown_28_);
    int var6 = func_ov011_02184c30(&arg0->unknown_30_);

    void* var7 = GetCurrentMenu_ov017_021b2164();
    void* var8 = func_ov011_021845f8(var7, var1);
    if (var8 == 0) return 0;

    ((SafeAllocator*)((char*)var8 + 4))->GetSizeWithLargestBlockRemoved();
    void* var9 = ((SafeAllocator*)((char*)var8 + 4))->Allocate(0x54);
    if (var9 == 0) return 0;

    struct Struct_ov011_02188658 var10;
    var10.unknown_0_ = &gBackgroundMenuObjectVtable_ov023_021fe4f0;
    memcpy(var9, &var10, sizeof(Struct_ov011_02188658));

    if (InitBackgroundMenuObject_ov023_021f745c(var9, var7, var0, var1, var2, var3, var4, var5, var6) == 0) return 0;

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(var7), (struct MenuObject_ov004_0215c30c_2*)var9);
    return 1;
}
