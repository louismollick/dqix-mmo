#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(int menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void*);
extern "C" void RedrawMenuWindow_ov023_021f809c(void* window, int menu);

// USA: SetMenuWindowPageNumbers_ov023_021f6630
extern "C" ARM void SetMenuWindowPageNumbers_ov023_021f6630(int menu, int id, short page, short pageCount) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* window = FindMenuObjectById_ov023_021f6880(objectList, id);
    if (window == NULL) {
        return;
    }
    int type = func_ov023_021f6f10(window);
    if (type != 6) {
        return;
    }
    short* var3 = (short*)((char*)window + 0x100);
    var3[2] = page;
    var3[3] = pageCount;
    RedrawMenuWindow_ov023_021f809c(window, menu);
}
