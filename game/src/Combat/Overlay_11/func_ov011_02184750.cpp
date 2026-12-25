#include <globaldefs.h>

struct MenuObjectList_ov011_02184750;
extern "C" ARM void DrawMenuObjects2D_ov023_021f69bc(struct MenuObjectList_ov011_02184750* objectList);

// USA: DrawMenu2D_ov011_02184750
extern "C" ARM void DrawMenu2D_ov011_02184750(void* menu) {
    DrawMenuObjects2D_ov023_021f69bc((struct MenuObjectList_ov011_02184750*)((char*)menu + 0x118));
}
