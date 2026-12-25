#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_ov008_021870e4 {
    unsigned char unknown_0_[0x40];
    unsigned char unknown_40_0_ : 1;
    unsigned char unknown_40_1_ : 1;
    unsigned char unknown_40_2_ : 1;
};
extern int gStandAnimationName_ov008_0218b495;

struct Struct_ov008_02184754 { char unknown_0_[0xb18]; unsigned int flags_b18_; };

// USA: RestoreBattleRecordsModelStandAnimation_ov008_021870e4
extern "C" ARM void RestoreBattleRecordsModelStandAnimation_ov008_021870e4(struct Struct_ov008_02184754* battleRecords, unsigned int tickCount) {
    if (!(battleRecords->flags_b18_ & 0x4000)) return;
    if (!((Object3D*)((struct Struct_ov008_021870e4*)((char*)battleRecords + 0x790)))->HasAnimationReachedEnd()) return;
    ((Object3D*)((char*)battleRecords + 0x790))->MaybeSetRegularAnimation((char const*)&gStandAnimationName_ov008_0218b495, 0);
    battleRecords->flags_b18_ &= ~0x4000;
}
