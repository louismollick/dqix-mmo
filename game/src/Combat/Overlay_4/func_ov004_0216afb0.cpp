#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
struct Struct_ov004_0216afb0;
extern "C" void func_ov023_021f89f4(struct Struct_ov004_0216afb0* arg0, void* arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char gTextLabelMenuObjectVtable_ov023_021fe708;

struct Struct_ov004_0216afb0_2 { void* pVtable_0_; char unknown_4_[0x50 - 4]; };

// USA: AddMenuTextLabel_ov004_0216afb0
extern "C" ARM void AddMenuTextLabel_ov004_0216afb0(void* menu, int id, int heapId, int windowId,
    int stringId, int x, int y, int fontSize, unsigned char isEnabled) {
    void* heap = func_ov011_021845f8(menu, heapId);
    void* label = ((SafeAllocator*)((char*)heap + 4))->Allocate(0x50);
    if (!label) return;

    struct Struct_ov004_0216afb0_2 labelTemplate;
    labelTemplate.pVtable_0_ = &gTextLabelMenuObjectVtable_ov023_021fe708;
    memcpy(label, &labelTemplate, sizeof(Struct_ov004_0216afb0_2));

    int colorIndex = 0xf;
    if (isEnabled == 0) colorIndex = 3;
    func_ov023_021f89f4((struct Struct_ov004_0216afb0*)label, menu, id, heapId, windowId, 0x192, stringId, x, y, fontSize, colorIndex);

    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)GetMenuObjectList_ov011_021849c8(menu), (struct MenuObject_ov004_0215c30c_2*)label);
}
