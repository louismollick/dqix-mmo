#include <globaldefs.h>
#include "GameState/GameState.h"

struct Random;
struct Struct_02010088;
struct ModifiableCombatStats_02088660;
struct Struct_02088674;

struct Struct_ov000_0215858c {
    char unknown_0_[0x22];
    unsigned short unknown_22_0_ : 9;
    unsigned short fourceType_23_1_ : 3;
    unsigned short unknown_23_4_ : 4;
    char unknown_24_[0xa];
    short rageTargetIndex_2e_;
    char unknown_30_[0xb];
    unsigned char unknown_3b_0_ : 1;
    unsigned char unknown_3b_1_ : 1;
    unsigned char unknown_3b_2_ : 6;
    unsigned char unknown_3c_;
    char unknown_3d_[0x41];
    unsigned char rageTurns_7e_;
    char unknown_7f_[3];
    unsigned char dazzleWearOffCount_82_;
    unsigned char spellcastingBlockWearOffCount_83_;
    unsigned char reflectWearOffCount_84_;
    unsigned char vanishWearOffCount_85_;
    unsigned char feelTheBurnWearOffCount_86_;
    unsigned char rotstopperWearOffCount_87_;
    char unknown_88_;
    unsigned char reverseCycleWearOffCount_89_;
    unsigned char almaMaterWearOffCount_8a_;
    char unknown_8b_[2];
    unsigned char fourceWearOffCount_8d_;
    unsigned char holyImpregnableWearOffCount_8e_;
    unsigned char fireBarrierWearOffCount_8f_;
    unsigned char iceBarrierWearOffCount_90_;
    unsigned char attackBuffWearOffCount_91_;
    unsigned char defenseBuffWearOffCount_92_;
    unsigned char agilityBuffWearOffCount_93_;
    unsigned char charmBuffWearOffCount_94_;
    unsigned char magicalMightBuffWearOffCount_95_;
    unsigned char magicalMendingBuffWearOffCount_96_;
    unsigned char spellResistanceBuffWearOffCount_97_;
    unsigned char breathResistanceBuffWearOffCount_98_;
    unsigned char blockChanceBuffWearOffCount_99_;
    unsigned char evasionBuffWearOffCount_9a_;
    unsigned char unknown_9b_;
    unsigned char unknown_9c_;
    char unknown_9d_;
    unsigned char eerieLightWearOffCount_9e_;
    char unknown_9f_;
    unsigned char twocusPocusWearOffCount_a0_;
    unsigned char rageWearOffCount_a1_;
};

#define AILMENTS(combatant) ((struct Struct_ov000_0215858c*)(combatant)->currentStats_)

int NextRandomMax(struct Random* random, int max);

extern "C" void* GetNextActionResult_ov000_0215e958(struct Random* battle);
extern "C" void AddCombatantMessageResult_ov000_021584e8(struct Random* battle, void* result, GameObject* combatant, int actor, int messageId, int flagIndex);

extern "C" void ClearInactive_020884f8(unsigned char* stats);
extern "C" int IsEnraged_ov000_02155154(GameObject* combatant);
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject* combatant);
extern "C" void ClearRage_02088e64(unsigned char* stats);
extern "C" void SetEnemyRageSubsided_020488cc(unsigned char* enemy, int hasRageSubsided);
extern "C" int HasFource_02088660(struct ModifiableCombatStats_02088660* stats);
extern "C" void ClearFource_02088674(struct Struct_02088674* stats);
void UpdateCombatantAttack(int random, int combatantId);
void UpdateCombatantDefense(int random, int combatantId);
void UpdateCombatantAgility(int random, int combatantId);
void UpdateCombatantCharm(int random, int combatantId);
void UpdateCombatantMagicalMight(int random, int combatantId);
void UpdateCombatantMagicalMending(int random, int combatantId);
extern "C" int IsDazzled_ov000_02156b20(GameObject* combatant);
extern "C" void ClearDazzle_02088874(unsigned char* arg0);
extern "C" int func_ov000_0215985c(GameObject* arg0);
extern "C" void ClearSpellcastingBlock_020888c4(unsigned char* stats);
extern "C" int IsReflecting_ov000_02159874(GameObject* combatant);
extern "C" void ClearReflect_02088914(unsigned char* stats);
extern "C" int HasVanish_ov000_0215516c(GameObject* combatant);
extern "C" void ClearVanish_020889b4(void* stats);
extern "C" int HasFeelTheBurn_ov000_0215988c(GameObject* combatant);
extern "C" void ClearFeelTheBurn_02088a04(void* stats);
extern "C" int HasRotstopper_ov000_021598a4(GameObject* combatant);
extern "C" void ClearRotstopper_02088a54(unsigned char* stats);
extern "C" int HasReverseCycle_ov000_021598bc(GameObject* combatant);
extern "C" void ClearReverseCycle_02088964(unsigned char* stats);
extern "C" int HasAlmaMater_ov000_021598d4(GameObject* combatant);
extern "C" void ClearAlmaMater_02088b34(unsigned char* stats);
extern "C" int func_ov000_02156c94(GameObject* arg0);
extern "C" void ClearHolyImpregnable_02088cf4(unsigned char* stats);
extern "C" int func_ov000_02156cac(GameObject* arg0);
extern "C" void ClearEerieLight_02088d4c(unsigned char* stats);
extern "C" int func_ov000_021598ec(GameObject* arg0);
extern "C" void ClearFireBarrier_02088c38(unsigned char* stats);
extern "C" int func_ov000_02159904(GameObject* arg0);
extern "C" void ClearIceBarrier_02088c9c(unsigned char* stats);
extern "C" int HasAttackBuff_ov000_0215991c(GameObject* combatant);
extern "C" void ClearAttackBuff_02087838(void* stats);
extern "C" int HasDefenseBuff_ov000_02159934(GameObject* combatant);
extern "C" void ClearDefenseBuff_0208792c(void* stats);
extern "C" int HasAgilityBuff_ov000_0215994c(GameObject* combatant);
extern "C" void ClearAgilityBuff_02087a20(void* stats);
extern "C" int HasCharmBuff_ov000_02159964(GameObject* combatant);
extern "C" void ClearCharmBuff_02087b14(void* stats);
extern "C" int HasMagicalMightBuff_ov000_0215997c(GameObject* combatant);
extern "C" void ClearMagicalMightBuff_02087c08(void* stats);
extern "C" int HasMagicalMendingBuff_ov000_02159994(GameObject* combatant);
extern "C" void ClearMagicalMendingBuff_02087cfc(void* stats);
extern "C" int HasSpellResistanceBuff_ov000_021599ac(GameObject* combatant);
extern "C" void ClearSpellResistanceBuff_02087df0(void* stats);
extern "C" int HasBreathResistanceBuff_ov000_021599c4(GameObject* combatant);
extern "C" void ClearBreathResistanceBuff_02087efc(unsigned char* stats);
extern "C" int HasBlockChanceBuff_ov000_02156258(GameObject* combatant);
extern "C" void ClearBlockChanceBuff_020880e4(void* stats);
extern "C" int HasEvasionBuff_ov000_021563ec(GameObject* combatant);
extern "C" void ClearEvasionBuff_02087ff0(void* stats);
extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject* combatant);
extern "C" void func_020890f4(unsigned char* arg0);
extern "C" int HasRoughNTumble_ov000_02156404(GameObject* combatant);
extern "C" void func_02089144(unsigned char* arg0);
extern "C" int HasTwocusPocus_ov000_021599dc(GameObject* combatant);
extern "C" void ClearTwocusPocus_02088d9c(unsigned char* stats);

extern float data_ov000_02182ad4[];
extern float data_ov000_02182bd4[];

// USA: UpdateCombatantEffectWearOff_ov000_0215858c
extern "C" ARM void UpdateCombatantEffectWearOff_ov000_0215858c(struct Random* battle, int combatantId, int actor) {
    struct Struct_ov000_0215858c* stats;
    GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantId);
    if (combatant == 0) {
        return;
    }

    float roll = (float)NextRandomMax(battle, 100) / 100.0f;
    stats = AILMENTS(combatant);

    if (stats->unknown_3b_1_ != 0) {
        ClearInactive_020884f8((unsigned char*)combatant->currentStats_);
        AILMENTS(combatant)->unknown_3c_ |= 0x40;
    }
    if (IsEnraged_ov000_02155154(combatant) != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        if (stats->rageTurns_7e_ != 0) {
            stats->rageTurns_7e_ = stats->rageTurns_7e_ - 1;
            if (stats->rageTurns_7e_ == 0) {
                stats->rageTurns_7e_ = 0;
                stats->rageWearOffCount_a1_ = 1;
            }
        }

        int isTargetGone = 0;
        short idx = AILMENTS(combatant)->rageTargetIndex_2e_;
        GameState* gameState = GameState::GetInstance();
        GameObject* target = gameState->GetCombatantByIndex(idx);
        if (target == 0) {
            isTargetGone = 1;
        }
        if (target != 0 && IsDead_02010088((struct Struct_02010088*)target) != 0) {
            isTargetGone = 1;
        }
        if (target != 0 && HasLeftBattle_ov000_02153c0c(target) != 0) {
            isTargetGone = 1;
        }
        if (isTargetGone != 0) {
            stats->rageWearOffCount_a1_ = 0;
            ClearRage_02088e64((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x164, 0);
        } else if (stats->rageWearOffCount_a1_ != 0) {
            int var8 = stats->rageWearOffCount_a1_ - 1;
            float wearOffChance = data_ov000_02182ad4[var8 & 0xff];
            float var10 = roll;
            stats->rageWearOffCount_a1_ = var8;
            if (wearOffChance > var10) {
                stats->rageWearOffCount_a1_ = 0;
                ClearRage_02088e64((unsigned char*)combatant->currentStats_);
                int isPartyMember = (combatantId >= 0 && combatantId <= 3);
                if (isPartyMember == 0) {
                    SetEnemyRageSubsided_020488cc((unsigned char*)combatant, 1);
                }
                AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x164, 0);
            }
        }
    }

    if (IsDazzled_ov000_02156b20(combatant) != 0 && stats->dazzleWearOffCount_82_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->dazzleWearOffCount_82_ = stats->dazzleWearOffCount_82_ - 1;
        if (data_ov000_02182bd4[stats->dazzleWearOffCount_82_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->dazzleWearOffCount_82_ = 0;
            ClearDazzle_02088874((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1c7, 0);
        }
    }

    if (func_ov000_0215985c(combatant) != 0 && stats->spellcastingBlockWearOffCount_83_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->spellcastingBlockWearOffCount_83_ = stats->spellcastingBlockWearOffCount_83_ - 1;
        if (data_ov000_02182ad4[stats->spellcastingBlockWearOffCount_83_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->spellcastingBlockWearOffCount_83_ = 0;
            ClearSpellcastingBlock_020888c4((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d6, 0x2d);
        }
    }

    if (IsReflecting_ov000_02159874(combatant) != 0 && stats->reflectWearOffCount_84_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->reflectWearOffCount_84_ = stats->reflectWearOffCount_84_ - 1;
        if (data_ov000_02182ad4[stats->reflectWearOffCount_84_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->reflectWearOffCount_84_ = 0;
            ClearReflect_02088914((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1c3, 0);
        }
    }

    if (HasVanish_ov000_0215516c(combatant) != 0 && stats->vanishWearOffCount_85_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->vanishWearOffCount_85_ = stats->vanishWearOffCount_85_ - 1;
        if (data_ov000_02182bd4[stats->vanishWearOffCount_85_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->vanishWearOffCount_85_ = 0;
            ClearVanish_020889b4(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1c9, 0x28);
        }
    }

    if (HasFeelTheBurn_ov000_0215988c(combatant) != 0 && stats->feelTheBurnWearOffCount_86_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->feelTheBurnWearOffCount_86_ = stats->feelTheBurnWearOffCount_86_ - 1;
        if (data_ov000_02182bd4[stats->feelTheBurnWearOffCount_86_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->feelTheBurnWearOffCount_86_ = 0;
            ClearFeelTheBurn_02088a04(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d7, 0);
        }
    }

    if (HasRotstopper_ov000_021598a4(combatant) != 0 && stats->rotstopperWearOffCount_87_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->rotstopperWearOffCount_87_ = stats->rotstopperWearOffCount_87_ - 1;
        if (data_ov000_02182bd4[stats->rotstopperWearOffCount_87_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->rotstopperWearOffCount_87_ = 0;
            ClearRotstopper_02088a54((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d8, 0);
        }
    }

    if (HasReverseCycle_ov000_021598bc(combatant) != 0 && stats->reverseCycleWearOffCount_89_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->reverseCycleWearOffCount_89_ = stats->reverseCycleWearOffCount_89_ - 1;
        if (data_ov000_02182ad4[stats->reverseCycleWearOffCount_89_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->reverseCycleWearOffCount_89_ = 0;
            ClearReverseCycle_02088964((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1c4, 0);
        }
    }

    if (HasAlmaMater_ov000_021598d4(combatant) != 0 && stats->almaMaterWearOffCount_8a_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->almaMaterWearOffCount_8a_ = stats->almaMaterWearOffCount_8a_ - 1;
        if (data_ov000_02182ad4[stats->almaMaterWearOffCount_8a_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->almaMaterWearOffCount_8a_ = 0;
            ClearAlmaMater_02088b34((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1cb, 0);
        }
    }

    if (HasFource_02088660((struct ModifiableCombatStats_02088660*)combatant->currentStats_) != 0 && stats->fourceWearOffCount_8d_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->fourceWearOffCount_8d_ = stats->fourceWearOffCount_8d_ - 1;
        if (data_ov000_02182bd4[stats->fourceWearOffCount_8d_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->fourceWearOffCount_8d_ = 0;
            unsigned int fourceType = AILMENTS(combatant)->fourceType_23_1_;
            ClearFource_02088674((struct Struct_02088674*)combatant->currentStats_);
            switch (fourceType) {
            case 1:
                AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x219, 0);
                break;
            case 2:
                AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x21a, 0);
                break;
            case 3:
                AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x21b, 0);
                break;
            case 4:
                AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x21c, 0);
                break;
            case 5:
                AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x21d, 0);
                break;
            }
        }
    }

    if (func_ov000_02156c94(combatant) != 0 && stats->holyImpregnableWearOffCount_8e_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->holyImpregnableWearOffCount_8e_ = stats->holyImpregnableWearOffCount_8e_ - 1;
        if (data_ov000_02182ad4[stats->holyImpregnableWearOffCount_8e_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->holyImpregnableWearOffCount_8e_ = 0;
            ClearHolyImpregnable_02088cf4((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x25d, 0);
        }
    }

    if (func_ov000_02156cac(combatant) != 0 && stats->eerieLightWearOffCount_9e_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->eerieLightWearOffCount_9e_ = stats->eerieLightWearOffCount_9e_ - 1;
        if (data_ov000_02182ad4[stats->eerieLightWearOffCount_9e_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->eerieLightWearOffCount_9e_ = 0;
            ClearEerieLight_02088d4c((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x25e, 0);
        }
    }

    if (func_ov000_021598ec(combatant) != 0 && stats->fireBarrierWearOffCount_8f_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->fireBarrierWearOffCount_8f_ = stats->fireBarrierWearOffCount_8f_ - 1;
        if (data_ov000_02182ad4[stats->fireBarrierWearOffCount_8f_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->fireBarrierWearOffCount_8f_ = 0;
            ClearFireBarrier_02088c38((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1cc, 0);
        }
    }

    if (func_ov000_02159904(combatant) != 0 && stats->iceBarrierWearOffCount_90_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->iceBarrierWearOffCount_90_ = stats->iceBarrierWearOffCount_90_ - 1;
        if (data_ov000_02182ad4[stats->iceBarrierWearOffCount_90_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->iceBarrierWearOffCount_90_ = 0;
            ClearIceBarrier_02088c9c((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1cd, 0);
        }
    }

    if (HasAttackBuff_ov000_0215991c(combatant) != 0 && stats->attackBuffWearOffCount_91_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->attackBuffWearOffCount_91_ = stats->attackBuffWearOffCount_91_ - 1;
        if (data_ov000_02182ad4[stats->attackBuffWearOffCount_91_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->attackBuffWearOffCount_91_ = 0;
            ClearAttackBuff_02087838(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1ce, 0);
            UpdateCombatantAttack((int)battle, combatantId);
        }
    }

    if (HasDefenseBuff_ov000_02159934(combatant) != 0 && stats->defenseBuffWearOffCount_92_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->defenseBuffWearOffCount_92_ = stats->defenseBuffWearOffCount_92_ - 1;
        if (data_ov000_02182ad4[stats->defenseBuffWearOffCount_92_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->defenseBuffWearOffCount_92_ = 0;
            ClearDefenseBuff_0208792c(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1cf, 0);
            UpdateCombatantDefense((int)battle, combatantId);
        }
    }

    if (HasAgilityBuff_ov000_0215994c(combatant) != 0 && stats->agilityBuffWearOffCount_93_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->agilityBuffWearOffCount_93_ = stats->agilityBuffWearOffCount_93_ - 1;
        if (data_ov000_02182ad4[stats->agilityBuffWearOffCount_93_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->agilityBuffWearOffCount_93_ = 0;
            ClearAgilityBuff_02087a20(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1db, 0);
            UpdateCombatantAgility((int)battle, combatantId);
        }
    }

    if (HasCharmBuff_ov000_02159964(combatant) != 0 && stats->charmBuffWearOffCount_94_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->charmBuffWearOffCount_94_ = stats->charmBuffWearOffCount_94_ - 1;
        if (data_ov000_02182ad4[stats->charmBuffWearOffCount_94_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->charmBuffWearOffCount_94_ = 0;
            ClearCharmBuff_02087b14(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d0, 0);
            UpdateCombatantCharm((int)battle, combatantId);
        }
    }

    if (HasMagicalMightBuff_ov000_0215997c(combatant) != 0 && stats->magicalMightBuffWearOffCount_95_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->magicalMightBuffWearOffCount_95_ = stats->magicalMightBuffWearOffCount_95_ - 1;
        if (data_ov000_02182ad4[stats->magicalMightBuffWearOffCount_95_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->magicalMightBuffWearOffCount_95_ = 0;
            ClearMagicalMightBuff_02087c08(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d1, 0);
            UpdateCombatantMagicalMight((int)battle, combatantId);
        }
    }

    if (HasMagicalMendingBuff_ov000_02159994(combatant) != 0 && stats->magicalMendingBuffWearOffCount_96_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->magicalMendingBuffWearOffCount_96_ = stats->magicalMendingBuffWearOffCount_96_ - 1;
        if (data_ov000_02182ad4[stats->magicalMendingBuffWearOffCount_96_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->magicalMendingBuffWearOffCount_96_ = 0;
            ClearMagicalMendingBuff_02087cfc(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d2, 0);
            UpdateCombatantMagicalMending((int)battle, combatantId);
        }
    }

    if (HasSpellResistanceBuff_ov000_021599ac(combatant) != 0 && stats->spellResistanceBuffWearOffCount_97_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->spellResistanceBuffWearOffCount_97_ = stats->spellResistanceBuffWearOffCount_97_ - 1;
        if (data_ov000_02182bd4[stats->spellResistanceBuffWearOffCount_97_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->spellResistanceBuffWearOffCount_97_ = 0;
            ClearSpellResistanceBuff_02087df0(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d3, 0);
        }
    }

    if (HasBreathResistanceBuff_ov000_021599c4(combatant) != 0 && stats->breathResistanceBuffWearOffCount_98_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->breathResistanceBuffWearOffCount_98_ = stats->breathResistanceBuffWearOffCount_98_ - 1;
        if (data_ov000_02182ad4[stats->breathResistanceBuffWearOffCount_98_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->breathResistanceBuffWearOffCount_98_ = 0;
            ClearBreathResistanceBuff_02087efc((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d4, 0);
        }
    }

    if (HasBlockChanceBuff_ov000_02156258(combatant) != 0 && stats->blockChanceBuffWearOffCount_99_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->blockChanceBuffWearOffCount_99_ = stats->blockChanceBuffWearOffCount_99_ - 1;
        if (data_ov000_02182bd4[stats->blockChanceBuffWearOffCount_99_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->blockChanceBuffWearOffCount_99_ = 0;
            ClearBlockChanceBuff_020880e4(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d5, 0);
        }
    }

    if (HasEvasionBuff_ov000_021563ec(combatant) != 0 && stats->evasionBuffWearOffCount_9a_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->evasionBuffWearOffCount_9a_ = stats->evasionBuffWearOffCount_9a_ - 1;
        if (data_ov000_02182bd4[stats->evasionBuffWearOffCount_9a_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->evasionBuffWearOffCount_9a_ = 0;
            ClearEvasionBuff_02087ff0(combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1d9, 0);
        }
    }

    if (HasZeroMPCost_ov000_02153a8c(combatant) != 0 && stats->unknown_9b_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->unknown_9b_ = stats->unknown_9b_ - 1;
        if (data_ov000_02182bd4[stats->unknown_9b_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->unknown_9b_ = 0;
            func_020890f4((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1c5, 0);
        }
    }

    if (HasRoughNTumble_ov000_02156404(combatant) != 0 && stats->unknown_9c_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->unknown_9c_ = stats->unknown_9c_ - 1;
        if (data_ov000_02182bd4[stats->unknown_9c_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->unknown_9c_ = 0;
            func_02089144((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x1da, 0);
        }
    }

    if (HasTwocusPocus_ov000_021599dc(combatant) != 0 && stats->twocusPocusWearOffCount_a0_ != 0) {
        void* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            return;
        }
        stats->twocusPocusWearOffCount_a0_ = stats->twocusPocusWearOffCount_a0_ - 1;
        if (data_ov000_02182ad4[stats->twocusPocusWearOffCount_a0_] > (float)NextRandomMax(battle, 100) / 100.0f) {
            stats->twocusPocusWearOffCount_a0_ = 0;
            ClearTwocusPocus_02088d9c((unsigned char*)combatant->currentStats_);
            AddCombatantMessageResult_ov000_021584e8(battle, result, combatant, actor, 0x24b, 0);
        }
    }
}
