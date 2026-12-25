#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct MenuObject_ov004_02153978;
extern "C" void* GetMenuGridCursorObject_ov023_021f6590(void*);
extern "C" unsigned int GetMenuObjectId_ov023_021f6f08(MenuObject_ov004_02153978*);
typedef void* (*Type_ov004_0215513c)(void*, int);

// USA: GetItemListCursorCategory_ov004_0215513c
#pragma optimize_for_size off
extern "C" ARM int GetItemListCursorCategory_ov004_0215513c(void* menu, short* categoryGroup, short* category, short* subcategory) {
    *subcategory = -1;
    short noCategory = *subcategory;
    *category = noCategory;
    *categoryGroup = noCategory;
    void* cursorObject = ((Type_ov004_0215513c)GetMenuGridCursorObject_ov023_021f6590)(menu, 5);
    if (!cursorObject) return (int)cursorObject;
    unsigned int cursorObjectId = GetMenuObjectId_ov023_021f6f08((MenuObject_ov004_02153978*)cursorObject);
    switch (cursorObjectId) {
        case 0x1a:
            *categoryGroup = 0;
            return 0;
        case 0x1b:
            *category = 8;
            return 8;
        case 0x1c:
            cursorObjectId = 9;
            *category = 9;
            break;
    }
    return cursorObjectId;
}
