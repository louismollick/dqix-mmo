#include <globaldefs.h>

extern "C" int func_ov023_021f6f10(void*);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);

// USA: FindMenuWindowForText_ov023_021f9cb8
extern "C" ARM void* FindMenuWindowForText_ov023_021f9cb8(void* grid, void* menu, void* textObject) {
    void* objectList;
    void* window;
    unsigned short windowId;
    if (!textObject) {
        return 0;
    }
    if (func_ov023_021f6f10(textObject) != 8) {
        return 0;
    }
    windowId = *(unsigned short*)((char*)textObject + 0x34);
    objectList = GetMenuObjectList_ov011_021849c8(menu);
    window = FindMenuObjectById_ov023_021f6880(objectList, windowId);
    if (!window) {
        return 0;
    }
    if (func_ov023_021f6f10(window) != 6) {
        return 0;
    }
    return window;
}
