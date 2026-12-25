#include <globaldefs.h>

struct Struct_ov023_021e2c38 {
    char unknown_0_[0xc];
    short parentId_c_;
    char unknown_e_[0x10 - 0xe];
    short prevSiblingId_10_;
    char unknown_12_[0x16 - 0x12];
    unsigned char flags_16_;
};

extern "C" struct Struct_ov023_021e2c38* FindLayoutGroup_ov023_021db4e4(void*);

// USA: IsLayoutGroupShown_ov023_021e2c38
extern "C" ARM int IsLayoutGroupShown_ov023_021e2c38(void* layout) {
    int isShown = 1;
    struct Struct_ov023_021e2c38* group = FindLayoutGroup_ov023_021db4e4(layout);
    int hiddenResult = 0;
    int shownResult = isShown;
    while (group != 0) {
        isShown = (group->flags_16_ & 1) ? shownResult : hiddenResult;
        if (isShown == 0) break;
        while (group->prevSiblingId_10_ > 0) {
            group = FindLayoutGroup_ov023_021db4e4(layout);
        }
        if (group->parentId_c_ >= 0) {
            group = FindLayoutGroup_ov023_021db4e4(layout);
        }
    }
    return isShown;
}
