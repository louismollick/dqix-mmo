#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02053f58_424 = 0x19c };
#else
enum { Enum_02053f58_424 = 0x1a8 };
#endif

struct Struct_020236dc_7 {
    char unknown_0_[Enum_02053f58_424];
    int minimapMarkerX_1a8_;
    int minimapMarkerZ_1ac_;
};

// USA: GetPartyMemberMinimapMarkerPosition_02053f58
extern "C" ARM void GetPartyMemberMinimapMarkerPosition_02053f58(struct Struct_020236dc_7* member, int* outX, int* outZ) {
    *outX = member->minimapMarkerX_1a8_;
    *outZ = member->minimapMarkerZ_1ac_;
}
