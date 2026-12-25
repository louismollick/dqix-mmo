#if defined(jpn)
#define R(j,u) (j)
#define data_ov015_02193d14 data_ov015_02194844
#define data_ov015_02193d2c data_ov015_0219485c
#define data_ov015_02193d38 data_ov015_02194868
#define data_ov027_021dd8e0 data_ov027_021de1a0
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct MenuObject_ov004_02153978;
extern "C" void* GetMenuGridCursorObject_ov023_021f6590(void*);
extern "C" unsigned int GetMenuObjectId_ov023_021f6f08(MenuObject_ov004_02153978*);
typedef void* (*Type_ov004_02153978)(void*, int);

// USA: GetWardrobeCursorCategory_ov004_02153978
extern "C" ARM void GetWardrobeCursorCategory_ov004_02153978(void* menu, short* categoryGroup, short* category, short* subcategory) {
    *subcategory = -1;
    short noCategory = *subcategory;
    *category = noCategory;
    *categoryGroup = noCategory;
    void* cursorObject = ((Type_ov004_02153978)GetMenuGridCursorObject_ov023_021f6590)(menu, 5);
    if (!cursorObject) return;
    switch (GetMenuObjectId_ov023_021f6f08((MenuObject_ov004_02153978*)cursorObject)) {
        case 0x1a:
            *categoryGroup = 0;
            return;
        case 0x1b:
            *category = 0;
            cursorObject = ((Type_ov004_02153978)GetMenuGridCursorObject_ov023_021f6590)(menu, 0x2a);
            if (!cursorObject) return;
            switch (GetMenuObjectId_ov023_021f6f08((MenuObject_ov004_02153978*)cursorObject)) {
                case 0x1a: *subcategory = 0; return;
                case 0x20: *subcategory = 1; return;
                case 0x1b: *subcategory = 2; return;
                case 0x21: *subcategory = 3; return;
                case 0x1c: *subcategory = 4; return;
                case 0x22: *subcategory = 5; return;
                case 0x1d: *subcategory = 6; return;
                case 0x23: *subcategory = 7; return;
                case 0x1e: *subcategory = 8; return;
                case 0x24: *subcategory = 9; return;
                case 0x1f: *subcategory = 10; return;
                case 0x25: *subcategory = 11; return;
            }
            break;
        case 0x1c:
            cursorObject = ((Type_ov004_02153978)GetMenuGridCursorObject_ov023_021f6590)(menu, 0x2b);
            if (!cursorObject) return;
            switch (GetMenuObjectId_ov023_021f6f08((MenuObject_ov004_02153978*)cursorObject)) {
                case 0x1a: *category = 1; return;
                case 0x1b: *category = 2; return;
                case 0x1c: *category = 3; return;
                case 0x1d: *category = 4; return;
                case 0x1e: *category = 5; return;
                case 0x1f: *category = 6; return;
            }
            break;
        case 0x1d:
            *categoryGroup = 3;
            *category = 7;
            return;
    }
}
