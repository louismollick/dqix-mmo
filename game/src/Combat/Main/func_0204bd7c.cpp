#include <globaldefs.h>

struct GroundAttributes_0204bd7c {
    unsigned short packedBattleZone_0_; // 0x0
};

// USA: GetBattleZoneId_0204bd7c
extern "C" ARM unsigned short GetBattleZoneId_0204bd7c(struct GroundAttributes_0204bd7c* groundAttributes) {
    unsigned short packedId = groundAttributes->packedBattleZone_0_;
    unsigned short hundreds = packedId & 0x1f;
    unsigned short tens = (packedId & 0x3e0) >> 5;
    unsigned short ones = (packedId & 0x7c00) >> 10;
    return 30000 + hundreds * 100 + tens * 10 + ones;
}
