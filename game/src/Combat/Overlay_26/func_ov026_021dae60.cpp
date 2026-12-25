#include <globaldefs.h>

struct Struct_ov026_021dae60 {
    char unknown_0_[0x4c];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x4c - 4];
#else
    char unknown1_50_[0x448 - 0x4c - 4];
#endif
};

struct Struct_ov026_021d8ba0_4 {
    char unknown_0_[0x958];
    struct Struct_ov026_021dae60 panels_958_[4];
};

// USA: FindPartyMemberPanel_ov026_021dae60
extern "C" ARM void* FindPartyMemberPanel_ov026_021dae60(struct Struct_ov026_021d8ba0_4* battleUI, int memberIndex) {
    int isPartyMemberIndex = (memberIndex >= 0 && memberIndex <= 3);
    if (!isPartyMemberIndex) {
        goto fail;
    }
    for (int i = 0; i < 4; i++) {
        if (battleUI->panels_958_[i].memberIndex_4c_ == memberIndex) {
            return &battleUI->panels_958_[i];
        }
    }
fail:
    return NULL;
}
