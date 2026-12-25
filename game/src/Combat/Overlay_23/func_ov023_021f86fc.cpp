#include <globaldefs.h>
#include "Graphics/BGLayer.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(int menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void** objectList, int id);
extern "C" void* GetMenuObjectBGLayer_ov023_021f79e4(void* object);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);
extern "C" int GetTextWindowCornerOverlap_0204fd00(void* textWindow, int cornerMask);

// USA: FillBGUnderMenuWindow_ov023_021f86fc
extern "C" ARM void FillBGUnderMenuWindow_ov023_021f86fc(unsigned char* window, int menu) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* layerObject = FindMenuObjectById_ov023_021f6880((void**)objectList, window[0x108]);
    if (!layerObject) return;
    void* bgLayer = GetMenuObjectBGLayer_ov023_021f79e4(layerObject);
    if (!IsTextWindowOpen_0204c7e0(window + 0x20)) return;
    if (window[0xe5] & 0x20) return;
    if (window[0xe5] & 0x80) return;
    short x = *(short*)(window + 0xcc);
    short y = *(short*)(window + 0xce);
    short width = *(short*)(window + 0xc8);
    short height = *(short*)(window + 0xe0);
    ((BGLayer*)(bgLayer))->SetTileInRectangle(1, x, y, width, height, 0);
    if (height == 0) return;
    if (!GetTextWindowCornerOverlap_0204fd00(window + 0x20, 1))
        ((BGLayer*)(bgLayer))->SetTileInRectangle(2, x, y, 1, 1, 0);
    if (!GetTextWindowCornerOverlap_0204fd00(window + 0x20, 2))
        ((BGLayer*)(bgLayer))->SetTileInRectangle(0x402, (short)(x + width - 1), y, 1, 1, 0);
    if (!GetTextWindowCornerOverlap_0204fd00(window + 0x20, 4))
        ((BGLayer*)(bgLayer))->SetTileInRectangle(0x802, x, (short)(y + height - 1), 1, 1, 0);
    if (!GetTextWindowCornerOverlap_0204fd00(window + 0x20, 8))
        ((BGLayer*)(bgLayer))->SetTileInRectangle(0xc02, (short)(x + width - 1), (short)(y + height - 1), 1, 1, 0);
}
