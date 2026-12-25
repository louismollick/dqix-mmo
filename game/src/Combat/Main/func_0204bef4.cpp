#include <globaldefs.h>

struct Struct_0204bef4 {
    unsigned short packedBattleZone_0_; // 0x0
};

// USA: GetFieldZoneId_0204bef4
extern "C" ARM int GetFieldZoneId_0204bef4(struct Struct_0204bef4* groundAttributes) {
    unsigned short packedId = groundAttributes->packedBattleZone_0_;
    unsigned short hundreds = packedId & 0x1f;
    unsigned short tens = (packedId & 0x3e0) >> 5;
    unsigned short ones = (packedId & 0x7c00) >> 10;
    return 20000 + hundreds * 100 + tens * 10 + ones;
}
