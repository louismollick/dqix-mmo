#include <globaldefs.h>

extern "C" void RestoreBMDJEntryVisibility_02019678(void* zone, int arg1);

#if defined(jpn)
enum { Enum_ov000_02163710_22865 = 0x5b41, Enum_ov000_02163710_3784 = 0xe44, Enum_ov000_02163710_21976 = 0x57c8 };
#else
enum { Enum_ov000_02163710_22865 = 0x5951, Enum_ov000_02163710_3784 = 0xec8, Enum_ov000_02163710_21976 = 0x55d8 };
#endif

struct Struct_ov000_02163710 {
    unsigned char unknown_0_0_ : 3;
    unsigned char isZoneVisibilityChanged_0_3_ : 1;
    unsigned char isOddActionIndex_0_4_ : 1;
    unsigned char unknown_0_5_ : 3;
};

// USA: RestoreBattleZoneModelVisibility_ov000_02163710
extern "C" ARM void RestoreBattleZoneModelVisibility_ov000_02163710(void* battleScene, int isForced) {
    struct Struct_ov000_02163710* stagingFlags = (struct Struct_ov000_02163710*)((char*)battleScene + Enum_ov000_02163710_22865);
    if (!stagingFlags->isZoneVisibilityChanged_0_3_) {
        return;
    }
    if (isForced == 0) {
        int actionIndex = *(int*)((char*)battleScene + Enum_ov000_02163710_21976);
        if ((int)stagingFlags->isOddActionIndex_0_4_ == actionIndex % 2) {
            return;
        }
    }
    RestoreBMDJEntryVisibility_02019678((char*)battleScene + Enum_ov000_02163710_3784, 1);
    ((struct Struct_ov000_02163710*)((unsigned int)battleScene + Enum_ov000_02163710_22865))->isZoneVisibilityChanged_0_3_ = 0;
}
