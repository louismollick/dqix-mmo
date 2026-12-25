#if defined(jpn)
#define R(j,u) (j)
#define data_ov023_021ff4b0 data_ov023_021fe73c
#define func_ov023_021fc408 func_ov023_021fb700
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
struct Struct_ov004_0216b120;
extern "C" int func_ov023_021fc408(struct Struct_ov004_0216b120* arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9);

struct MenuObjectList_ov004_0215c30c;
struct MenuObject_ov004_0215c30c_2;
extern "C" void AppendMenuObject_ov023_021f67ac(struct MenuObjectList_ov004_0215c30c* objectList, struct MenuObject_ov004_0215c30c_2* object);

extern char data_ov023_021ff4b0;

struct Struct_ov004_0216b120_2 { void* pVtable_0_; char unknown_4_[0x30 - 4]; };

// USA: AddMenuFilledRect_ov004_0216b120
extern "C" ARM void AddMenuFilledRect_ov004_0216b120(void* menu, int id, int heapId, int windowId, int x, int y, int width, int height) {
    void* heap = func_ov011_021845f8(menu, heapId);
    void* rect = ((SafeAllocator*)((char*)heap + 4))->Allocate(0x30);
    if (!rect) {
        return;
    }

    struct Struct_ov004_0216b120_2 rectTemplate;
    rectTemplate.pVtable_0_ = &data_ov023_021ff4b0;
    memcpy(rect, &rectTemplate, sizeof(Struct_ov004_0216b120_2));

    func_ov023_021fc408((struct Struct_ov004_0216b120*)rect, (int)menu, id, heapId, windowId, x, y, width, height, 0xf);

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    AppendMenuObject_ov023_021f67ac((struct MenuObjectList_ov004_0215c30c*)objectList, (struct MenuObject_ov004_0215c30c_2*)rect);
}
