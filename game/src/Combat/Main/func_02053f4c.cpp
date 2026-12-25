#include <globaldefs.h>
struct Struct_020236dc_2;

struct Struct_02053f4c {
#if defined(jpn)
    char unknown_0_[0x19c];
#else
    char unknown1_0_[0x1a8];
#endif
    int minimapMarkerX_1a8_;
    int minimapMarkerZ_1ac_;
};

// USA: SetPartyMemberMinimapMarkerPosition_02053f4c
extern "C" ARM void SetPartyMemberMinimapMarkerPosition_02053f4c(Struct_020236dc_2* member, int x, int z) {
    struct Struct_02053f4c* memberView = (struct Struct_02053f4c*)member;
    memberView->minimapMarkerX_1a8_ = x;
    memberView->minimapMarkerZ_1ac_ = z;
}
