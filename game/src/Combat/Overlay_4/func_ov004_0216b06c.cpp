#include <globaldefs.h>

#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void func_ov023_021fbb64(void* arg0, void* arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char gNumberLabelMenuObjectVtable_ov023_021ff078;

struct Struct_ov004_0216b06c { void* pVtable_0_; char unknown_4_[0x40 - 4]; };

// USA: AddMenuNumberLabel_ov004_0216b06c
extern "C" ARM void AddMenuNumberLabel_ov004_0216b06c(void* menu, int id, int heapId, int windowId, int x, int y, int fontSize, int digitCount
#if !defined(jpn)
, unsigned char isZeroPadded
#endif
) {
    void* heap = func_ov011_021845f8(menu, heapId);
    void* label = ((SafeAllocator*)((char*)heap + 4))->Allocate(0x40);
    if (!label) return;

    struct Struct_ov004_0216b06c labelTemplate;
    labelTemplate.pVtable_0_ = &gNumberLabelMenuObjectVtable_ov023_021ff078;
    memcpy(label, &labelTemplate, sizeof(Struct_ov004_0216b06c));

    func_ov023_021fbb64(label, menu, id, heapId, windowId, x, y, fontSize, 1, digitCount, 0xf);

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(menu), (struct MenuObject_ov004_0215c30c_2*)label);
#if !defined(jpn)
    *((unsigned char*)label + 0x3d) = isZeroPadded;
#endif
}
