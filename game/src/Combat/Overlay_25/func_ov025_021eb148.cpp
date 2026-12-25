#include <globaldefs.h>

struct Struct_ov025_021e88d8 {
    int loadTaskId_0_;
    short effectId_4_;
    short effectFileNumber_6_;
    unsigned char effectNameKind_8_;
    unsigned char loadState_9_;
};

extern "C" void ClearBattleEffectLoad_ov025_021e8a20(struct Struct_ov025_021e88d8* effectLoad);
extern "C" int func_ov025_021eb188(void* arg0, struct Struct_ov025_021e88d8* arg1);

// USA: func_ov025_021eb148
extern "C" ARM int func_ov025_021eb148(void* arg0, short arg1, int arg2, unsigned char arg3) {
    struct Struct_ov025_021e88d8 var0;
    ClearBattleEffectLoad_ov025_021e8a20(&var0);
    var0.effectId_4_ = arg1;
    var0.effectFileNumber_6_ = arg2;
    var0.effectNameKind_8_ = arg3;
    return func_ov025_021eb188(arg0, &var0);
}
