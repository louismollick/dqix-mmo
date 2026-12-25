#include <globaldefs.h>

struct Struct_ov025_021e88d8 {
    int loadTaskId_0_;
    short effectId_4_;
    short effectFileNumber_6_;
    unsigned char effectNameKind_8_;
    unsigned char loadState_9_;
};

// USA: ClearBattleEffectLoad_ov025_021e8a20
extern "C" ARM void ClearBattleEffectLoad_ov025_021e8a20(struct Struct_ov025_021e88d8* effectLoad) {
    effectLoad->effectId_4_ = 0;
    effectLoad->effectFileNumber_6_ = 0;
    effectLoad->effectNameKind_8_ = 0;
    effectLoad->loadState_9_ = 0;
    effectLoad->loadTaskId_0_ = -1;
}
