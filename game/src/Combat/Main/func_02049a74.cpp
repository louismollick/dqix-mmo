#include <globaldefs.h>

extern "C" int IsCombatantImmobile_02048bd0(unsigned char* combatant);
extern "C" int IsCombatantShownIncapacitated_02048c68(unsigned char* combatant);
struct Struct_02010088;
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char* combatant);

struct Struct_02049a74 {
    unsigned char unknown_0_[0x20];
    unsigned int unknown_20_;
    unsigned char unknown_24_[0x56 - 0x24];
    unsigned char unknown_56_;
};

struct Struct_02048f64 {
    unsigned char unknown_0_[0x13c];
    struct Struct_02049a74* pBattleState_13c_;
};

// USA: func_02049a74
extern "C" ARM void func_02049a74(struct Struct_02048f64* arg0) {
    if (arg0->pBattleState_13c_ == NULL) return;
    if (IsCombatantImmobile_02048bd0((unsigned char*)arg0)) return;
    if (IsCombatantShownIncapacitated_02048c68((unsigned char*)arg0)) return;
    if (arg0->pBattleState_13c_->unknown_56_ == 0) return;
    if (IsDead_02010088((struct Struct_02010088*)arg0)) return;
    if (IsCombatantOnBattlefield_02049ee8((unsigned char*)arg0)) {
        arg0->pBattleState_13c_->unknown_20_ |= 4;
    }
}
