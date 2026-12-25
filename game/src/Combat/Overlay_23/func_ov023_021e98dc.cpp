#include <globaldefs.h>

struct Struct_ov023_021e98dc {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
};

extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: SetScriptRefToCanvassedGuestCount_ov023_021e98dc
extern "C" ARM int SetScriptRefToCanvassedGuestCount_ov023_021e98dc(void* scriptRef) {
    char records[0xb0];
    GetBattleRecords_020ac4c0(records);
    SetScriptRefInt_ov017_021d6134(scriptRef, ((struct Struct_ov023_021e98dc*)records)->canvassedGuestCount_11_1_);
    return 1;
}
