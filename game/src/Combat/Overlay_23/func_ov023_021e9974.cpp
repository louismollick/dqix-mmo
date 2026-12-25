#include <globaldefs.h>

struct Struct_ov023_021e9974 {
    char unknown_0_[0x10];
    unsigned int accoladeCount_10_0_ : 9;
};

extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: SetScriptRefToAccoladeCount_ov023_021e9974
extern "C" ARM int SetScriptRefToAccoladeCount_ov023_021e9974(void* scriptRef) {
    char records[0xb0];
    GetBattleRecords_020ac4c0(records);
    SetScriptRefInt_ov017_021d6134(scriptRef, ((struct Struct_ov023_021e9974*)records)->accoladeCount_10_0_);
    return 1;
}
