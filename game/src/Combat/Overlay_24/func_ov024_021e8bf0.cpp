#include <globaldefs.h>

struct Struct_ov024_021e8bf0 {
    unsigned char unknown_0_0_:1;
    unsigned char isDodged_0_1_:1;
    unsigned char isShieldBlocked_0_2_:1;
    unsigned char isAbsorbedByDoppelganger_0_3_:1;
    unsigned char isAbsorbedByMist_0_4_:1;
    unsigned char isSoulAsylumProtected_0_5_:1;
    unsigned char isKnightWatchProtected_0_6_:1;
    unsigned char unknown_0_7_:1;
};

// USA: ClearMessageOfAvoidedEffect_ov024_021e8bf0
extern "C" ARM void ClearMessageOfAvoidedEffect_ov024_021e8bf0(void* actionRunner, char* target, short* messageId) {
    struct Struct_ov024_021e8bf0* targetFlags = (struct Struct_ov024_021e8bf0*)(target + 0x1c);
    if (targetFlags->isShieldBlocked_0_2_ || targetFlags->isDodged_0_1_ || targetFlags->isAbsorbedByDoppelganger_0_3_ || targetFlags->isAbsorbedByMist_0_4_ || targetFlags->isSoulAsylumProtected_0_5_ || targetFlags->isKnightWatchProtected_0_6_) {
        *messageId = 0;
    }
}
