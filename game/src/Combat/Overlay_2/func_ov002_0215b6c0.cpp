#include <globaldefs.h>

struct Struct_ov002_0215b6c0 {
    char unknown1_0_[0x1bcc];
    int isLinkedRedrawPending_1bcc_;
};

extern "C" void RebuildMenuWindowText_ov002_0215b9a4(Struct_ov002_0215b6c0* menu, unsigned char windowId, int hasCursorMark);

// USA: RebuildMemberListWindows_ov002_0215b6c0
extern "C" ARM void RebuildMemberListWindows_ov002_0215b6c0(Struct_ov002_0215b6c0* menu) {
    menu->isLinkedRedrawPending_1bcc_ = 1;
    RebuildMenuWindowText_ov002_0215b9a4(menu, 0x10, 1);
    RebuildMenuWindowText_ov002_0215b9a4(menu, 0x13, 0);
    RebuildMenuWindowText_ov002_0215b9a4(menu, 7, 1);
    RebuildMenuWindowText_ov002_0215b9a4(menu, 8, 0);
    RebuildMenuWindowText_ov002_0215b9a4(menu, 4, 1);
}
