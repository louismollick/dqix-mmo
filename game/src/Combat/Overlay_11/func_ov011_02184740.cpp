#include <globaldefs.h>

struct MenuObjectList_ov011_02184740;
extern "C" ARM void DrawMenuObjects3D_ov023_021f698c(struct MenuObjectList_ov011_02184740* objectList);

// USA: DrawMenu3D_ov011_02184740
extern "C" ARM void DrawMenu3D_ov011_02184740(void* menu) {
    DrawMenuObjects3D_ov023_021f698c((struct MenuObjectList_ov011_02184740*)((char*)menu + 0x118));
}
