#include <globaldefs.h>

struct MenuObjectList_ov011_02184760;
extern "C" ARM void CopyMenuObjectsToVRAM_ov023_021f69ec(struct MenuObjectList_ov011_02184760* objectList);

// USA: CopyMenuToVRAM_ov011_02184760
extern "C" ARM void CopyMenuToVRAM_ov011_02184760(void* menu) {
    CopyMenuObjectsToVRAM_ov023_021f69ec((struct MenuObjectList_ov011_02184760*)((char*)menu + 0x118));
}
