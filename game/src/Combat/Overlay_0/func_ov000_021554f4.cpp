#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "GameState/BattleRecordSnapshot.h"

#if defined(jpn)
#define func_020a0644 func_020a23bc
#endif

struct Struct_ov000_021554f4_5 {
    signed int unknown_0_0_ : 3;
    signed int unknown_0_3_ : 3;
    signed int unknown_0_6_ : 3;
    signed int charmBuff_1_1_ : 3;
    signed int unknown_1_4_ : 3;
    signed int unknown_1_7_ : 3;
    signed int unknown_2_2_ : 3;
};

struct Struct_ov000_021554f4_9 {
    unsigned short poisonType_0_0_ : 2;
    unsigned short inactiveCause_0_2_ : 4;
    unsigned short dazzleType_0_6_ : 3;
    unsigned short fourceType_1_1_ : 3;
};

struct Struct_ov000_021554f4_10 {
    unsigned char stance_0_0_ : 4;
    unsigned char tensionStage_0_4_ : 4;
};

struct Struct_ov000_021554f4_11 {
    unsigned int statusFlags_0_;
    unsigned int timedEffectFlags_4_;
};

struct Struct_ov000_021554f4_12 {
    unsigned short currHP_0_;
    char unknown_2_[0x14 - 0x2];
    Struct_ov000_021554f4_11 statusFlags_14_;
    char unknown_1c_[0x21 - 0x1c];
    unsigned char unknown_21_;
    Struct_ov000_021554f4_9 unknown_22_;
    unsigned char unknown_24_;
    char unknown_25_[0x2e - 0x25];
    short rageTargetIndex_2e_;
    char unknown_30_[0x58 - 0x30];
    Struct_ov000_021554f4_5 buffStages_58_;

    unsigned short inline_ov000_021554f4() { return unknown_22_.poisonType_0_0_; }
    unsigned short inline_ov000_021554f4_2() { return unknown_22_.inactiveCause_0_2_; }
    unsigned short inline_ov000_021554f4_3() { return unknown_22_.dazzleType_0_6_; }
    unsigned short inline_ov000_021554f4_4() { return unknown_22_.fourceType_1_1_; }
    unsigned char inline_ov000_021554f4_5() { return unknown_21_; }
    unsigned char inline_ov000_021554f4_6() { return unknown_24_; }
};

struct Struct_ov000_021554f4 {
    char unknown_0_[8];
    short monsterId_8_;
};

struct Struct_ov000_021554f4_2 {
    char unknown_0_[0x138];
    Struct_ov000_021554f4_12* pCurrentStats_138_;
    char unknown_13c_[0x144 - 0x13c];
    Struct_ov000_021554f4* pMonsterData_144_;
    char unknown_148_[0x181 - 0x148];
    unsigned char isRageMessagePending_181_;
    unsigned char isEnragedByAction_182_;

    Struct_ov000_021554f4_12* inline_ov000_021554f4_7() { return pCurrentStats_138_; }
};

struct Struct_ov000_021554f4_3 {
    Struct_ov000_021554f4_11 statusFlags_0_[2];
    short monsterId_10_;
    short attackerIndex_12_;
    unsigned short actionId_14_;
    short turnCount_16_;
    Struct_ov000_021554f4_9 statusTypes_18_[2];
    Struct_ov000_021554f4_10 stancesAndTension_1c_[2];
    unsigned char defeatFlags_1e_;
    unsigned char isCriticalHit_1f_;
    float hpRatio_20_;
    unsigned char weaponType_24_;
    unsigned char isRegularMapBoss_25_;
    unsigned char isLegacyMapBoss_26_;
    Struct_ov000_021554f4_5 buffStages_28_[2];
    unsigned short equippedItemIds_30_[8];
};

struct Struct_ov000_021554f4_4 {
    char unknown_0_[0x24];
    unsigned char isRegularMapBoss_24_;
    unsigned char isLegacyMapBoss_25_;
};

struct Struct_ov000_021554f4_6 {
    char unknown_0_[0x5c60];
    Struct_ov000_021554f4_3 defeatRecords_5c60_[16];
    char unknown_6060_[0x8e04 - 0x6060];
    short lastDefeatedEnemyIndex_8e04_;
    signed char lastDefeatRecordIndex_8e06_;
    unsigned char defeatRecordCount_8e07_;
    char unknown_8e08_[0x8e18 - 0x8e08];
    Struct_ov000_021554f4_4* pBattleSetup_8e18_;
    char unknown_8e1c_[4];
    int turnCount_8e20_;
};

struct Struct_ov000_021554f4_7 {
    char unknown_0_[4];
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
};

struct Struct_ov000_021554f4_8 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 4;
    unsigned int weaponType_8_4_ : 5;
};

struct Party_02048150;
struct PartyMember_02054000;
struct Struct_02052df8;

extern "C" Struct_ov000_021554f4_2* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" int IsEnraged_ov000_02155154(GameObject*);
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char*, int);
extern "C" float func_ov000_02155a04(char*);
extern "C" Struct_ov000_021554f4_8* GetEquippedWeaponItemData_02054000(PartyMember_02054000*);
extern "C" unsigned short GetEquippedItem_02052df8(Struct_02052df8*, int);
struct Struct_020a0840;
struct Struct_020a02d0;
struct Struct_020a0644;
extern "C" void AddDefeatedMonsterCount_020a0840(Struct_020a0840*, unsigned int);
extern "C" void func_020a02d0(Struct_020a02d0*, unsigned int);
extern "C" void func_020a0644(Struct_020a0644*, unsigned int);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int SetBattleRecords_020ac494(void*);

extern const signed char gDefeatRecordEquipmentSlots_ov000_02182a7c[9];

static inline int inline_ov000_021554f4_8(int arg0) { return arg0 >= 0 && arg0 <= 3; }

// USA: RecordEnemyDefeat_ov000_021554f4
extern "C" ARM void RecordEnemyDefeat_ov000_021554f4(Struct_ov000_021554f4_6* battle, int targetIndex, int attackerIndex, Struct_ov000_021554f4_7* action, unsigned char isCriticalHit, int defeatFlags) {
    GameState* gameState = GameState::GetInstance();
    Party_02048150* party = (Party_02048150*)GetParty_02010828(GameState::GetInstance());
    Struct_ov000_021554f4_2* enemy = GetEnemyByIndex_0200fea4(gameState, targetIndex);
    if (!enemy) return;
    if (enemy->inline_ov000_021554f4_7()->currHP_0_ == 0 && defeatFlags == 8) {
        int recordIndex = battle->lastDefeatRecordIndex_8e06_;
        if (recordIndex < 0) return;
        if (battle->lastDefeatedEnemyIndex_8e04_ == targetIndex) battle->defeatRecords_5c60_[recordIndex].defeatFlags_1e_ = defeatFlags;
        return;
    }
    if (enemy->pMonsterData_144_ && enemy->pMonsterData_144_->monsterId_8_ == 0xf5 && IsEnraged_ov000_02155154((GameObject*)enemy)
        && IsInParty_02086ef0(party, enemy->inline_ov000_021554f4_7()->rageTargetIndex_2e_)) {
        if (!(IsEnraged_ov000_02155154((GameObject*)enemy) && enemy->isRageMessagePending_181_) && enemy->isEnragedByAction_182_
            && IsInParty_02086ef0(party, attackerIndex)) {
            Struct_ov000_021554f4_2* defeater = (Struct_ov000_021554f4_2*)GameState::GetInstance()->GetCombatantByIndex(attackerIndex);
            if (defeater && defeater->inline_ov000_021554f4_7()->buffStages_58_.charmBuff_1_1_ == 2) IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)battle, 8);
        }
    }
    battle->lastDefeatedEnemyIndex_8e04_ = -1;
    battle->lastDefeatRecordIndex_8e06_ = -1;
    if (battle->defeatRecordCount_8e07_ >= 16) return;
    if (inline_ov000_021554f4_8(targetIndex)) return;
    battle->lastDefeatedEnemyIndex_8e04_ = targetIndex;
    battle->lastDefeatRecordIndex_8e06_ = battle->defeatRecordCount_8e07_;
    Struct_ov000_021554f4_3* defeatRecord;
    Struct_ov000_021554f4* monsterData = enemy->pMonsterData_144_;
    Struct_ov000_021554f4_2* attacker = (Struct_ov000_021554f4_2*)GameState::GetInstance()->GetCombatantByIndex(attackerIndex);
    defeatRecord = &battle->defeatRecords_5c60_[battle->defeatRecordCount_8e07_++];
    memset(defeatRecord, 0, sizeof(*defeatRecord));
    unsigned int timedEffectFlags = enemy->inline_ov000_021554f4_7()->statusFlags_14_.timedEffectFlags_4_;
    if (enemy->isRageMessagePending_181_) timedEffectFlags &= ~0x1000;
    defeatRecord->statusFlags_0_[0].statusFlags_0_ = enemy->inline_ov000_021554f4_7()->statusFlags_14_.statusFlags_0_;
    defeatRecord->statusFlags_0_[0].timedEffectFlags_4_ = timedEffectFlags;
    defeatRecord->statusTypes_18_[0].poisonType_0_0_ = enemy->inline_ov000_021554f4_7()->inline_ov000_021554f4();
    defeatRecord->statusTypes_18_[0].inactiveCause_0_2_ = enemy->inline_ov000_021554f4_7()->inline_ov000_021554f4_2();
    defeatRecord->statusTypes_18_[0].dazzleType_0_6_ = enemy->inline_ov000_021554f4_7()->inline_ov000_021554f4_3();
    defeatRecord->stancesAndTension_1c_[0].stance_0_0_ = enemy->inline_ov000_021554f4_7()->inline_ov000_021554f4_5();
    defeatRecord->stancesAndTension_1c_[0].tensionStage_0_4_ = enemy->inline_ov000_021554f4_7()->inline_ov000_021554f4_6();
    defeatRecord->statusTypes_18_[0].fourceType_1_1_ = enemy->inline_ov000_021554f4_7()->inline_ov000_021554f4_4();
    defeatRecord->buffStages_28_[0] = enemy->inline_ov000_021554f4_7()->buffStages_58_;
    defeatRecord->statusFlags_0_[1].statusFlags_0_ = attacker->inline_ov000_021554f4_7()->statusFlags_14_.statusFlags_0_;
    defeatRecord->statusFlags_0_[1].timedEffectFlags_4_ = attacker->inline_ov000_021554f4_7()->statusFlags_14_.timedEffectFlags_4_;
    defeatRecord->statusTypes_18_[1].poisonType_0_0_ = attacker->inline_ov000_021554f4_7()->inline_ov000_021554f4();
    defeatRecord->statusTypes_18_[1].inactiveCause_0_2_ = attacker->inline_ov000_021554f4_7()->inline_ov000_021554f4_2();
    defeatRecord->statusTypes_18_[1].dazzleType_0_6_ = attacker->inline_ov000_021554f4_7()->inline_ov000_021554f4_3();
    defeatRecord->stancesAndTension_1c_[1].stance_0_0_ = attacker->inline_ov000_021554f4_7()->inline_ov000_021554f4_5();
    defeatRecord->stancesAndTension_1c_[1].tensionStage_0_4_ = attacker->inline_ov000_021554f4_7()->inline_ov000_021554f4_6();
    defeatRecord->statusTypes_18_[1].fourceType_1_1_ = attacker->inline_ov000_021554f4_7()->inline_ov000_021554f4_4();
    defeatRecord->buffStages_28_[1] = attacker->inline_ov000_021554f4_7()->buffStages_58_;
    defeatRecord->monsterId_10_ = monsterData->monsterId_8_;
    defeatRecord->attackerIndex_12_ = attackerIndex;
    defeatRecord->defeatFlags_1e_ = defeatFlags;
    defeatRecord->isCriticalHit_1f_ = isCriticalHit;
    defeatRecord->turnCount_16_ = battle->turnCount_8e20_;
    defeatRecord->hpRatio_20_ = func_ov000_02155a04((char*)enemy);
    defeatRecord->weaponType_24_ = 0;
    defeatRecord->isRegularMapBoss_25_ = battle->pBattleSetup_8e18_->isRegularMapBoss_24_;
    defeatRecord->isLegacyMapBoss_26_ = battle->pBattleSetup_8e18_->isLegacyMapBoss_25_;
    if (action) defeatRecord->actionId_14_ = action->id_4_0_;
    if (inline_ov000_021554f4_8(attackerIndex)) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, attackerIndex);
        if (!member) return;
        Struct_ov000_021554f4_8* weaponItemData = GetEquippedWeaponItemData_02054000((PartyMember_02054000*)member);
        if (weaponItemData) defeatRecord->weaponType_24_ = weaponItemData->weaponType_8_4_;
        for (int i = 0; gDefeatRecordEquipmentSlots_ov000_02182a7c[i] != -1; i++)
            defeatRecord->equippedItemIds_30_[i] = GetEquippedItem_02052df8((Struct_02052df8*)member, gDefeatRecordEquipmentSlots_ov000_02182a7c[i]);
    }
    if (!IsInParty_02086ef0(party, attackerIndex)) return;
    if (defeatFlags & 1) return;
    if (defeatFlags & 2) return;
    if (defeatFlags & 4) return;
    if (defeatFlags & 0x10) return;
    if (defeatFlags & 0x20) return;
    BattleRecords_02061c04 battleRecords;
    GetBattleRecords_020ac4c0(&battleRecords);
    AddDefeatedMonsterCount_020a0840((Struct_020a0840*)&battleRecords, 1);
    func_020a02d0((Struct_020a02d0*)&battleRecords.unknown_68_, 1);
    if (attackerIndex == GetProtagonistObjectIndex_020100a8(gameState)) func_020a0644((Struct_020a0644*)&battleRecords, 1);
    SetBattleRecords_020ac494(&battleRecords);
}
