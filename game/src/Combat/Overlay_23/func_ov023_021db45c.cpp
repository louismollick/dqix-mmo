#include <globaldefs.h>

extern "C" void* FindLayoutGroup_ov023_021db4e4(void*, int);
extern "C" void AddLayoutGroupOrigin_ov023_021e2acc(void*, int, short*, short*);

struct Struct_ov023_021db45c { char unknown_0_[0xac]; short tileX_ac_; short tileY_ae_; };
struct Struct_ov023_021db45c_2 { char unknown_0_[8]; short x_8_; short y_a_; };

// USA: MoveTextWindowToLayoutGroup_ov023_021db45c
extern "C" ARM void MoveTextWindowToLayoutGroup_ov023_021db45c(void* layout, struct Struct_ov023_021db45c* textWindow, int groupId, short* outGroupX, short* outGroupY) {
    struct Struct_ov023_021db45c_2* group = (struct Struct_ov023_021db45c_2*)FindLayoutGroup_ov023_021db4e4(layout, groupId);
    if (group == 0) return;
    short originX = 0, originY = 0;
    AddLayoutGroupOrigin_ov023_021e2acc(layout, groupId, &originX, &originY);
    short pixelX = originX;
    short pixelY = originY;
    textWindow->tileX_ac_ = pixelX >> 3;
    textWindow->tileY_ae_ = pixelY >> 3;
    *outGroupX = group->x_8_;
    *outGroupY = group->y_a_;
    group->x_8_ = 0;
    group->y_a_ = 0;
}
