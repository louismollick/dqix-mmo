#include <globaldefs.h>

struct Struct_ov015_02190d7c_2 { char unknown_0_[0x1a8]; int previousMenuPages_1a8_[32]; int previousMenuPageCount_228_; };

// USA: PopViewerMenuPage_ov015_021931cc
extern "C" ARM int PopViewerMenuPage_ov015_021931cc(struct Struct_ov015_02190d7c_2* scene) {
    int pageIndex = scene->previousMenuPageCount_228_;
    if (pageIndex <= 0)
        return -1;
    pageIndex = pageIndex - 1;
    scene->previousMenuPageCount_228_ = pageIndex;
    int menuPage = scene->previousMenuPages_1a8_[pageIndex];
    scene->previousMenuPages_1a8_[pageIndex] = -1;
    return menuPage;
}
