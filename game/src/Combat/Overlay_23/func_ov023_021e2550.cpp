#include <globaldefs.h>

extern "C" void* FindLayoutGroupFirstElement_ov023_021e2418(void*, short);
extern "C" ARM void* GetWindowTile_020421b0(int tileIndex);

struct Struct_ov023_021e2550 {
    char unknown_0_[0xc];
    void* content_c_;
};

// USA: SetLayoutGroupVocationIcon_ov023_021e2550
extern "C" ARM void* SetLayoutGroupVocationIcon_ov023_021e2550(void* layout, int groupId, int vocation) {
    struct Struct_ov023_021e2550* element = (struct Struct_ov023_021e2550*)FindLayoutGroupFirstElement_ov023_021e2418(layout, groupId);
    if (!element) return element;
    void* iconTiles = GetWindowTile_020421b0((vocation * 4 + 0x28) & 0xff);
    element->content_c_ = iconTiles;
    return iconTiles;
}
