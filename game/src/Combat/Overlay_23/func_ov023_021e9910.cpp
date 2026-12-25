#include <globaldefs.h>

struct Struct_ov023_021e9910 {
    char unknown_0_[0xc];
    unsigned int unknown_c_0_ : 14;
    unsigned int completedGrottoCount_d_6_ : 14;
};

extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: SetScriptRefToCompletedGrottoCount_ov023_021e9910
extern "C" ARM int SetScriptRefToCompletedGrottoCount_ov023_021e9910(void* scriptRef) {
    char records[0xb0];
    GetBattleRecords_020ac4c0(records);
    SetScriptRefInt_ov017_021d6134(scriptRef, ((struct Struct_ov023_021e9910*)records)->completedGrottoCount_d_6_);
    return 1;
}
