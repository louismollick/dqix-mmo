#if defined(jpn)
#define R(j,u) (j)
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

struct Struct_ov011_0218792c_2 {
    ScriptValue_ov011_02184c30 unknown_0_;
    ScriptValue_ov011_02184c30 unknown_8_;
    ScriptValue_ov011_02184c30 unknown_10_;
    ScriptValue_ov011_02184c30 unknown_18_;
    ScriptValue_ov011_02184c30 unknown_20_;
};

extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);
extern "C" ARM void* GetCurrentMenu_ov017_021b2164(void);
extern "C" ARM void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" ARM void* GetMenuObjectList_ov011_021849c8(void* menu);
#if defined(jpn)
extern "C" ARM int InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, int arg4, int fileName, int isSubScreen, int bgIndex);
#else
extern "C" ARM int InitBackgroundMenuObject_ov023_021f745c(void* object, void* menu, int id, int heapId, int arg4, int fileName, int isSubScreen, int bgIndex, int priority);
#endif

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char gBackgroundMenuObjectVtable_ov023_021fe4f0;

struct Struct_ov011_0218792c { void* unknown_0_; char unknown_4_[R(0x50, 0x54) - 4]; };

// USA: func_ov011_0218792c
extern "C" ARM int func_ov011_0218792c(struct Struct_ov011_0218792c_2* arg0) {
    int var0 = func_ov011_02184c30(&arg0->unknown_0_);
    int var1 = func_ov011_02184c30(&arg0->unknown_8_);
    int var2 = func_ov011_02184c30(&arg0->unknown_10_);
    int var3 = func_ov011_02184c30(&arg0->unknown_18_);
    int var4 = func_ov011_02184c30(&arg0->unknown_20_);

    void* var5 = GetCurrentMenu_ov017_021b2164();
    void* var6 = func_ov011_021845f8(var5, var1);
    if (var6 == 0) return 0;

    ((SafeAllocator*)((char*)var6 + 4))->GetSizeWithLargestBlockRemoved();
    void* var7 = ((SafeAllocator*)((char*)var6 + 4))->Allocate(R(0x50, 0x54));
    if (var7 == 0) return 0;

    struct Struct_ov011_0218792c var8;
    var8.unknown_0_ = &gBackgroundMenuObjectVtable_ov023_021fe4f0;
    memcpy(var7, &var8, sizeof(Struct_ov011_0218792c));

#if defined(jpn)
    if (InitBackgroundMenuObject_ov023_021f745c(var7, var5, var0, var1, 0, var2, var3, var4) == 0) return 0;
#else
    if (InitBackgroundMenuObject_ov023_021f745c(var7, var5, var0, var1, 0, 0, var2, var3, var4) == 0) return 0;
#endif

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(var5), (struct MenuObject_ov004_0215c30c_2*)var7);
    return 1;
}
