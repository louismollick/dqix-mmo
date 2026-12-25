#include <globaldefs.h>
#include "std_library_functions.h"
struct GameObject_02032e58;

struct Struct_02010604;
extern "C" void func_02048c50(unsigned char*);
extern "C" void ResumeAnimation_0203400c(GameObject_02032e58*);
extern "C" void MarkCombatantHidden_020d76d8(unsigned char* combatantSlots, int combatantIndex);
extern "C" int IsActionResultFlagSet_ov000_02159f18(void* battle, unsigned long long flags, unsigned int flagIndex);
extern "C" void SetMotion_02033b88(Struct_02010604* object, int motion);
extern "C" void PauseAnimation_02033fec(GameObject_02032e58*);
extern "C" void func_02048c38(unsigned char*);
extern "C" void ClearCombatantEffectSlot_020d7334(unsigned char*, int);
extern "C" void SetCombatantStatusEffect_020d6f9c(void* combatantSlots, int combatantIndex, int effectId);

extern const char gDamageAnimationName_ov000_021838d8[];

enum Enum_ov000_02162dc4 { Enum_ov000_02162dc4_0, Enum_ov000_02162dc4_1, Enum_ov000_02162dc4_2, Enum_ov000_02162dc4_3, Enum_ov000_02162dc4_4, Enum_ov000_02162dc4_5 };
enum Enum_ov000_02162dc4_B { Enum_ov000_02162dc4_B_0, Enum_ov000_02162dc4_B_1, Enum_ov000_02162dc4_B_2, Enum_ov000_02162dc4_B_3, Enum_ov000_02162dc4_B_4, Enum_ov000_02162dc4_B_5 };

struct Struct_ov000_02162dc4_2 {
    char unknown_0_[4];
    short objectIndex_4_;
    char unknown_6_[0x14 - 6];
    char* pActiveAnimationRecord_14_;
    char unknown_18_[0xc1 - 0x18];
    unsigned char unknown_c1_0_ : 4;
    unsigned char idlePose_c1_4_ : 4;
};

struct Struct_ov000_02162dc4 {
#if defined(jpn)
    char unknown_0_[0x218];
    void* pBattle_29c_;
    char unknown_21c_[0xe20 - 0x21c];
#else
    char unknown1_0_[0x29c];
    void* pBattle_29c_;
    char unknown_2a0_[0xea4 - 0x2a0];
#endif
    unsigned char* pCombatantSlots_ea4_;
};

inline int inline_ov000_02162dc4(Struct_ov000_02162dc4* arg0, unsigned long long arg1, unsigned int arg2, unsigned int arg3,
                       unsigned int arg4, unsigned int arg5) {
    return !IsActionResultFlagSet_ov000_02159f18(arg0->pBattle_29c_, arg1, arg4) &&
           ((arg2 & arg3) || IsActionResultFlagSet_ov000_02159f18(arg0->pBattle_29c_, arg1, arg5));
}

inline int inline_ov000_02162dc4_2(int arg0) { return (arg0 >= 0xc0 && arg0 <= 0xc7) ? 1 : 0; }

// USA: UpdateCombatantStatusDisplay_ov000_02162dc4
extern "C" ARM void UpdateCombatantStatusDisplay_ov000_02162dc4(Struct_ov000_02162dc4* battleScene, Struct_ov000_02162dc4_2* actor, Struct_ov000_02162dc4_2* combatant,
                                        unsigned int statusFlags, int inactiveCause, int poisonType, unsigned long long resultFlags,
                                        unsigned char isStoredResult) {
    void* battle;
    int areParalysisAndConfusionShown;
    unsigned char* combatantSlots;
    int combatantIndex;
    if (combatant == NULL || (combatantSlots = battleScene->pCombatantSlots_ea4_) == NULL) return;
    combatantIndex = combatant->objectIndex_4_;
    func_02048c50((unsigned char*)combatant);
    ResumeAnimation_0203400c((GameObject_02032e58*)combatant);
    if (statusFlags & 1) {
        MarkCombatantHidden_020d76d8(combatantSlots, combatantIndex);
        return;
    }
    battle = battleScene->pBattle_29c_;
    int isMotionReset = 1;
    if (resultFlags == 0 || IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0) || IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 8) ||
        IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0x1d) || IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0x27)) {
        if (combatant->pActiveAnimationRecord_14_ != NULL && strcmp(combatant->pActiveAnimationRecord_14_, gDamageAnimationName_ov000_021838d8) == 0) {
            isMotionReset = 0;
        } else if (inactiveCause != 0 && isStoredResult == 0) {
            isMotionReset = 0;
        }
    }
    Enum_ov000_02162dc4_B idlePose = Enum_ov000_02162dc4_B_0;
    Enum_ov000_02162dc4 statusEffectId = Enum_ov000_02162dc4_5;
    if (inactiveCause != 0 && IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0x17)) {
        if (inactiveCause == 4) isMotionReset = 0;
    }
    areParalysisAndConfusionShown = 1;
    if (isStoredResult != 0 && IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0xb) &&
        (IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0x17) || IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0x18))) {
        areParalysisAndConfusionShown = 0;
    }
    if (inline_ov000_02162dc4(battleScene, resultFlags, statusFlags, 8, 0x1a, 0x18) && areParalysisAndConfusionShown) {
        if (statusEffectId == Enum_ov000_02162dc4_5) statusEffectId = Enum_ov000_02162dc4_3;
        combatant->idlePose_c1_4_ = 0;
        if (isMotionReset) SetMotion_02033b88((Struct_02010604*)combatant, 0);
        PauseAnimation_02033fec((GameObject_02032e58*)combatant);
        func_02048c38((unsigned char*)combatant);
    }
    if (inline_ov000_02162dc4(battleScene, resultFlags, statusFlags, 0x10, 0x10, 0xe)) {
        if (idlePose == Enum_ov000_02162dc4_B_0) idlePose = Enum_ov000_02162dc4_B_2;
        if (statusEffectId == Enum_ov000_02162dc4_5) statusEffectId = Enum_ov000_02162dc4_1;
        func_02048c38((unsigned char*)combatant);
        if (inline_ov000_02162dc4_2(combatantIndex)) PauseAnimation_02033fec((GameObject_02032e58*)combatant);
    } else if (combatant->idlePose_c1_4_ == 2) {
        combatant->idlePose_c1_4_ = 0;
    }
    if (inline_ov000_02162dc4(battleScene, resultFlags, statusFlags, 0x20, 0x19, 0x17) && areParalysisAndConfusionShown) {
        if (statusEffectId == Enum_ov000_02162dc4_5) statusEffectId = Enum_ov000_02162dc4_4;
        combatant->idlePose_c1_4_ = idlePose;
        if (isMotionReset) SetMotion_02033b88((Struct_02010604*)combatant, 0);
    }
    if (inline_ov000_02162dc4(battleScene, resultFlags, statusFlags, 2, 0x11, 0xf)) {
        if (statusEffectId == Enum_ov000_02162dc4_5) statusEffectId = Enum_ov000_02162dc4_0;
    }
    if (IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 0x16)) {
        if (statusEffectId == Enum_ov000_02162dc4_5) statusEffectId = Enum_ov000_02162dc4_2;
    }
    if (statusFlags & 0x80000) {
        switch (inactiveCause) {
        case 2:
            if (idlePose == Enum_ov000_02162dc4_B_0) idlePose = Enum_ov000_02162dc4_B_3;
            break;
        case 3:
            if (idlePose == Enum_ov000_02162dc4_B_0) idlePose = Enum_ov000_02162dc4_B_4;
            break;
        case 4:
            if (idlePose == Enum_ov000_02162dc4_B_0) idlePose = Enum_ov000_02162dc4_B_5;
            break;
        case 6:
        case 10:
            if (statusEffectId == Enum_ov000_02162dc4_5) statusEffectId = Enum_ov000_02162dc4_2;
            break;
        }
        if (idlePose == Enum_ov000_02162dc4_B_0) {
            combatant->idlePose_c1_4_ = 0;
            if (isMotionReset) SetMotion_02033b88((Struct_02010604*)combatant, 0);
        }
        func_02048c38((unsigned char*)combatant);
    } else {
        Enum_ov000_02162dc4_B previousIdlePose = (Enum_ov000_02162dc4_B)combatant->idlePose_c1_4_;
        if ((unsigned int)(previousIdlePose - Enum_ov000_02162dc4_B_3) <= Enum_ov000_02162dc4_B_5 - Enum_ov000_02162dc4_B_3) combatant->idlePose_c1_4_ = 0;
    }
    if (statusEffectId == Enum_ov000_02162dc4_5) {
        ClearCombatantEffectSlot_020d7334(combatantSlots, combatantIndex);
    } else {
        SetCombatantStatusEffect_020d6f9c(combatantSlots, combatantIndex, statusEffectId);
    }
    if (idlePose != Enum_ov000_02162dc4_B_0) combatant->idlePose_c1_4_ = idlePose;
    if (isMotionReset) {
        if (actor == NULL) {
            SetMotion_02033b88((Struct_02010604*)combatant, 0);
        } else if (actor != combatant) {
            SetMotion_02033b88((Struct_02010604*)combatant, 0);
        }
    }
}
