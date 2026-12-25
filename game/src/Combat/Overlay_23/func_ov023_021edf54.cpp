#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include <Filesystem/BackgroundLoader.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
struct Struct_02010088;
struct Struct_ov023_021edf54;
struct EventSyncEntry_020e385c;
struct Struct_020a0858;
struct Struct_020a0300;

struct Struct_ov023_021ed7e0 {
    unsigned int unknown_0_0_ : 10;
    unsigned int isFullyRecorded_1_2_ : 1;
    unsigned int firstDropCount_1_3_ : 7;
    unsigned int secondDropCount_2_2_ : 7;
    unsigned int unknown_3_1_ : 7;
};

struct Struct_ov023_021edf54_17 { int unknown_0_[6]; };
struct Struct_ov023_021edf54_18 { int unknown_0_[9]; };
struct Struct_ov023_021edf54_22 { int unknown_0_[22]; };
struct Struct_ov023_021edf54_23 { int unknown_0_[41]; };
struct Struct_ov023_021edf54_24 { int unknown_0_[13]; };
struct Struct_ov023_021edf54_25 { int unknown_0_[88]; };
struct Struct_ov023_021edf54_26 { int unknown_0_[39]; };
struct Struct_ov023_021edf54_27 { short unknown_0_[13]; };
struct Struct_ov023_021edf54_28 { short unknown_0_[8]; };
struct Struct_ov023_021edf54_29 { short unknown_0_[14]; };
struct Struct_ov023_021edf54_30 { short unknown_0_[96]; };
struct Struct_ov023_021edf54_31 { char unknown_0_[13]; };
struct Struct_ov023_021edf54_32 { char unknown_0_[27]; };
struct Struct_ov023_021edf54_2 { char unknown_0_[384]; };
struct Struct_ov023_021edf54_3 { char unknown_0_[36]; };
struct Struct_ov023_021edf54_4 { char unknown_0_[9]; };
struct Struct_ov023_021edf54_5 { char unknown_0_[24]; };

#if defined(jpn)
struct Struct_ov023_021edf54_6 { char unknown_0_[231]; };
enum { Enum_ov023_021edf54_48 = 0xc, Enum_ov023_021edf54_0 = -0xc, Enum_ov023_021edf54_0_2 = -0x84, Enum_ov023_021edf54_0_3 = 0x1f0,
       Enum_ov023_021edf54_0_4 = -0x220, Enum_ov023_021edf54_0_5 = -0x1d0 };
#else
enum { Enum_ov023_021edf54_48 = 0x30, Enum_ov023_021edf54_0 = 0, Enum_ov023_021edf54_0_2 = 0, Enum_ov023_021edf54_0_3 = 0,
       Enum_ov023_021edf54_0_4 = 0, Enum_ov023_021edf54_0_5 = 0 };
#endif

struct Struct_ov023_021edf54_7 {
    Struct_ov023_021edf54_17 unknown_0_;
    Struct_ov023_021edf54_18 unknown_18_;
    Struct_ov023_021edf54_22 unknown_3c_;
    Struct_ov023_021edf54_23 currentStats_94_;
    Struct_ov023_021edf54_24 experience_138_;
    Struct_ov023_021edf54_27 levels_16c_;
    Struct_ov023_021edf54_31 revocationCounts_186_;
    Struct_ov023_021edf54_25 equipment_194_;
    Struct_ov023_021edf54_25 battleParams_2f4_;
    Struct_ov023_021edf54_28 heldItems_454_;
    Struct_ov023_021edf54_32 skillPoints_464_;
    unsigned long long hiddenStartTimestamp_480_;
    Struct_ov023_021edf54_29 appearance_488_;
    Struct_ov023_021edf54_30 vocationEquipment_4a4_;
    unsigned short remainingSkillPoints_564_;
    unsigned short unknown_566_;
    short objectIndex_568_;
    unsigned char color_56a_;
    unsigned char unknown_56b_;
    unsigned char isHiddenFromMonsters_56c_;
    unsigned char isHiddenByHolyWater_56d_;
    unsigned char isReloadPending_56e_;
#if defined(jpn)
    Struct_ov023_021edf54_6 unknown_56f_;
#else
    unsigned char sharedNameBuffer_56f_;
    Struct_ov023_021edf54_2 equipmentNames_570_;
#endif
    Struct_ov023_021edf54_25 equipData_6f0_;
    Struct_ov023_021edf54_26 seedBonuses_850_;
    Struct_ov023_021edf54_3 learnedSkillEntries_8ec_;
    Struct_ov023_021edf54_4 learnedSpells_910_;
    Struct_ov023_021edf54_17 unknown_91c_;
    Struct_ov023_021edf54_5 unknown_934_;
    int tactic_94c_;
    int vocation_950_;
    unsigned short takenVocations_954_;
    short unknown_956_;
    short unknown_958_;
    short unknown_95a_;
    short unknown_95c_;
    short unknown_95e_;
    unsigned short unknown_960_;
    unsigned short unknown_962_;

};

struct Struct_ov023_021edf54_8 {
    unsigned char memberIndex_0_;
    unsigned char vocation_1_;
    unsigned char level_2_;
    unsigned char isDead_3_;
    int experience_4_;
    char name_8_[Enum_ov023_021edf54_48];
    Struct_ov023_021edf54_7 memberData_38_;
};

struct Struct_ov023_021edf54_9 {
    char unknown_0_[0x10];
    unsigned char isNothingGained_10_;
    char unknown_11_[0xf4 - 0x11];
    char experienceAdjustTable_f4_[0x24];
    Struct_ov023_021edf54_8 snapshots_118_[4];
    unsigned char snapshotCount_2798_;
    char partyOrder_2799_[4];
    unsigned char partyOrderCount_279d_;
};

struct Struct_ov023_021edf54_10 {
    Struct_ov023_021edf54_9* pPhaseState_0_;
};

struct Struct_ov023_021edf54_11 {
    char unknown_0_[0x134];
    const char* pBaseStats_134_;
    char unknown_138_[0x150 + Enum_ov023_021edf54_0 - 0x138];
    Struct_ov023_021edf54_7* pPartyMemberData_150_;
};

struct Struct_ov023_021edf54_12 {
    unsigned short unknown_0_0_ : 3;
    unsigned short defeatCount_0_3_ : 11;
    unsigned short unknown_1_6_ : 2;
    unsigned short monsterId_2_;
    short monsterListId_4_;
    unsigned char isFullyRecorded_6_;
    char unknown_7_[3];
};

struct Struct_ov023_021edf54_13 {
    unsigned char enemyCount_0_;
    unsigned char unknown_1_0_ : 6;
    unsigned char kindCount_1_6_ : 2;
    char unknown_2_[0x4e - 2];
    unsigned short firstMonsterId_4e_;
};

struct Struct_ov023_021edf54_14 {
    char unknown_0_[0x81b0];
    Struct_ov023_021edf54_13 encounter_81b0_;
    char unknown_8200_[0x8d66 - 0x8200];
    Struct_ov023_021edf54_12 defeatedMonsters_8d66_[17];
    char unknown_8e10_[0x8e15 - 0x8e10];
    unsigned char unknown_8e15_;
    char unknown_8e16_[0x8e20 - 0x8e16];
    int turnCount_8e20_;
    char unknown_8e24_[0x8e28 - 0x8e24];
    int unknown_8e28_;
    int unknown_8e2c_;
    int entryCount_8e30_;
    unsigned int metalExperience_8e34_;
    char unknown_8e38_[0x8e3c - 0x8e38];
    float experienceMultiplier_8e3c_;
    float goldMultiplier_8e40_;

    unsigned char inline_ov023_021edf54() const { return unknown_8e15_; }
    int inline_ov023_021edf54_2() const { return unknown_8e28_; }
    int inline_ov023_021edf54_3() const { return unknown_8e2c_; }
};

struct Struct_ov023_021edf54_15 {
    char unknown_0_[8];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[2];
    int scriptedBattleId_c_;
    char unknown_10_[0x25 - 0x10];
    unsigned char isLegacyMapBoss_25_;
    char unknown_26_[0x2a - 0x26];
    signed char ownerObjectIndex_2a_;
};

struct Struct_ov023_021edf54_16 {
    char unknown_0_[0x29c + Enum_ov023_021edf54_0_2];
    Struct_ov023_021edf54_14* pBattle_29c_;
    Struct_ov023_021edf54_15* pBattleSetup_2a0_;
    char unknown_2a4_[0xeac - 0x2a4];
    int step_eac_;
    char unknown_eb0_[0x5758 - 0xeb0 + Enum_ov023_021edf54_0_3 - Enum_ov023_021edf54_0_2];
    int experienceGains_5758_[4];
    int goldEarned_5768_;
    char unknown_576c_[0x58c0 - 0x576c];
    int totalExperience_58c0_;
    int totalGold_58c4_;
    unsigned char livingMemberMask_58c8_;
    unsigned char resultMessageKind_58c9_;
    unsigned short resultMonsterId_58ca_;
    unsigned short turnCount_58cc_;
    char unknown_58ce_[0x58d0 - 0x58ce];
    char drops_58d0_[0x5900 - 0x58d0];
    unsigned char dropCount_5900_;
    signed char dropRecipientMask_5901_;
    char unknown_5902_[0x6e24 - 0x5902];
    int isTreasureMapDropped_6e24_;
    unsigned short treasureMapItemId_6e28_;
};

struct Struct_ov023_021edf54_19 {
    char unknown_0_[0x42e2 + Enum_ov023_021edf54_0_4];
    unsigned char isHostLost_42e2_;
};

struct Struct_ov023_021edf54_20 {
    char unknown_0_[0x19b2 + Enum_ov023_021edf54_0_5];
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov023_021edf54_21 {
    char unknown_0_[0x68];
    char unknown_68_[0xb0 - 0x68];
};

extern "C" Struct_ov023_021edf54_10 _ZZ21inline_ov023_021f4c04vE1s;

extern "C" {
int UpdateExperienceAdjustTableLoad_ov023_021f5340(void* experienceAdjustTable);
void* func_0202ae18();
int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov023_021edf54_14* battle, short* indices, int maxCount, unsigned int filterFlags);
int CollectAllEnemyCombatantIndices_ov000_0215ec1c(Struct_ov023_021edf54_14* battle, short* indices, int maxCount, int arg3);
int CalculateExperienceShare_ov023_021f4098(Struct_ov023_021edf54_16* battleScene, int partyMemberIndex, int experienceOverride);
void RollBattleDrops_ov023_021f454c(Struct_ov023_021edf54_16* battleScene);
void QueueBattleResultPacket_ov017_021cd218(unsigned short fieldMonsterId, unsigned short totalGold, unsigned short turnCount, unsigned short livingMemberMask, unsigned short resultMessageKind, unsigned short resultMonsterId);
void QueueBattleExperiencePacket_ov017_021cd590(unsigned short fieldMonsterId, int* experienceGains, int isExperienceGiven, int arg3);
void QueueBattleDropPackets_ov017_021cd35c(unsigned short fieldMonsterId, char* drops, unsigned char dropCount, signed char dropRecipientMask);
void func_ov017_021cd4c8(unsigned short arg0, unsigned short arg1, signed char arg2);
int IsLocalWirelessGuest_0202c540(void* wireless);
int SetDefeatedMonsterListEntries_020abe84(void* arg0, short* monsterIds, Struct_ov023_021ed7e0* entries, int count);
int func_ov023_021f5150(Struct_ov023_021edf54_16* arg0, Struct_ov023_021edf54_15* arg1, int* arg2, int* arg3, int arg4);
}

extern "C" Struct_ov023_021edf54_20* GetMessageWindow_020421a0();
extern "C" void StopCombatantSidestep_02049ae4(unsigned char* combatant);
extern "C" void func_ov023_021f50fc();
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void func_020a0858(Struct_020a0858* arg0, unsigned int arg1);
extern "C" void func_020a0300(Struct_020a0300* arg0, unsigned int arg1);
extern "C" int SetBattleRecords_020ac494(void* records);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" int func_ov000_02160fd4(void* arg0, int arg1);
extern "C" void func_ov023_021ed7e0(Struct_ov023_021ed7e0* arg0);
extern "C" int GetDefeatedMonsterListEntries_020ac020(void* arg0, short* monsterIds, int* entries, int count);
extern "C" unsigned short GetLevel_0202053c(void* gameObject);
extern "C" int IsDead_02010088(Struct_02010088* object);
extern "C" int func_ov023_021eea98(Struct_ov023_021edf54* arg0);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" EventSyncEntry_020e385c* GetEventSyncTable_020e3808();
extern "C" void AddEventSyncPlayer_020e39d4(EventSyncEntry_020e385c* entry, int protagonistObjectIndex, int type, int eventId);

static inline unsigned int inline_020417b0_2(float arg0, int arg1) {
    return arg1 * arg0;
}

static inline unsigned int inline_ov023_021edf54_4(float arg0, unsigned int arg1) {
    return arg1 * arg0;
}

// USA: UpdateBattleEndRewardsPhase_ov023_021edf54
extern "C" ARM int UpdateBattleEndRewardsPhase_ov023_021edf54(Struct_ov023_021edf54_16* battleScene) {
    void* wireless;
    int distinctMonsterIds[8];
    int gainedMetalExperience[4];
    short indices[0x10];
    short livingIndices[4];
    GameState* gameState = GameState::GetInstance();
    if (!UpdateExperienceAdjustTableLoad_ov023_021f5340(_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->experienceAdjustTable_f4_))
        return battleScene->step_eac_;
    if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0)
        return battleScene->step_eac_;

    Struct_ov023_021edf54_19* gameResources = (Struct_ov023_021edf54_19*)GetGameResources();
    Struct_ov023_021edf54_20* messageWindow = GetMessageWindow_020421a0();
    wireless = func_0202ae18();

    Struct_ov023_021edf54_14* battle = battleScene->pBattle_29c_;
    if (battle != 0) {
        int i;
        int count;
        GameState* gameState = GameState::GetInstance();
        count = 0;
        count += CollectPartyCombatantIndices_ov000_0215e9fc(battle, indices, 0x10, count);
        count += CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, indices + count, 0x10 - count, 0);
        for (i = 0; i < count; i++) {
            GameObject* combatant = gameState->GetCombatantByIndex(indices[i]);
            if (combatant != 0)
                StopCombatantSidestep_02049ae4((unsigned char*)combatant);
        }
    }
    func_ov023_021f50fc();

    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_ == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
        {
            int experience = battleScene->pBattle_29c_->inline_ov023_021edf54_2();
            float experienceMultiplier = battleScene->pBattle_29c_->experienceMultiplier_8e3c_;
            battleScene->totalExperience_58c0_ = (unsigned int)(experience * experienceMultiplier);
        }
        {
            int gold = battleScene->pBattle_29c_->inline_ov023_021edf54_3();
            float goldMultiplier = battleScene->pBattle_29c_->goldMultiplier_8e40_;
            battleScene->totalGold_58c4_ = (unsigned int)(gold * goldMultiplier);
        }
        battleScene->turnCount_58cc_ = battleScene->pBattle_29c_->turnCount_8e20_;

        int livingCount = CollectPartyCombatantIndices_ov000_0215e9fc(battleScene->pBattle_29c_, livingIndices, 4, 1);
        battleScene->livingMemberMask_58c8_ = 0;
        for (int i = 0; i < livingCount; i++)
            battleScene->livingMemberMask_58c8_ |= 1 << livingIndices[i];

        int experienceOverride = 0;
        for (int i = 0; i < 4; i++) {
            if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i))
                battleScene->experienceGains_5758_[i] = CalculateExperienceShare_ov023_021f4098(battleScene, i, experienceOverride);
        }

        Struct_ov023_021edf54_14* battle = battleScene->pBattle_29c_;
        int entryCount = battle->entryCount_8e30_;
        int battleDefeatCount;
        int kindCount;
        int i;
        int j;
        Struct_ov023_021edf54_12* defeatedMonsters = battle->defeatedMonsters_8d66_;
        if (entryCount == 0) {
            Struct_ov023_021edf54_13* encounter = &battle->encounter_81b0_;
            unsigned char instantDefeatCount = battle->inline_ov023_021edf54();
            int isEncounterInstantlyDefeated = 0;
            if (encounter->enemyCount_0_ <= instantDefeatCount)
                isEncounterInstantlyDefeated = 1;
            if (encounter->kindCount_1_6_ > 1) {
                if (isEncounterInstantlyDefeated == 0)
                    battleScene->resultMessageKind_58c9_ = 5;
                else
                    battleScene->resultMessageKind_58c9_ = 8;
                battleScene->resultMonsterId_58ca_ = 0;
            } else if (encounter->enemyCount_0_ > 1) {
                if (isEncounterInstantlyDefeated == 0)
                    battleScene->resultMessageKind_58c9_ = 4;
                else
                    battleScene->resultMessageKind_58c9_ = 7;
                battleScene->resultMonsterId_58ca_ = encounter->firstMonsterId_4e_;
            } else {
                if (isEncounterInstantlyDefeated == 0)
                    battleScene->resultMessageKind_58c9_ = 3;
                else
                    battleScene->resultMessageKind_58c9_ = 6;
                battleScene->resultMonsterId_58ca_ = encounter->firstMonsterId_4e_;
            }
        } else {
            battleDefeatCount = 0;
            kindCount = 0;
            for (i = 0; i < entryCount; i++) {
                battleDefeatCount += defeatedMonsters[i].defeatCount_0_3_;
                for (j = 0; j < kindCount; j++) {
                    if (defeatedMonsters[i].monsterId_2_ == distinctMonsterIds[j])
                        break;
                }
                if (j == kindCount)
                    distinctMonsterIds[kindCount++] = defeatedMonsters[i].monsterId_2_;
            }
            if (battleDefeatCount == 1) {
                battleScene->resultMessageKind_58c9_ = 0;
                battleScene->resultMonsterId_58ca_ = defeatedMonsters[0].monsterId_2_;
            } else if (kindCount > 1) {
                battleScene->resultMessageKind_58c9_ = 2;
                battleScene->resultMonsterId_58ca_ = 0;
            } else {
                battleScene->resultMessageKind_58c9_ = 1;
                battleScene->resultMonsterId_58ca_ = defeatedMonsters[0].monsterId_2_;
            }
        }

        RollBattleDrops_ov023_021f454c(battleScene);
        QueueBattleResultPacket_ov017_021cd218(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->totalGold_58c4_, battleScene->turnCount_58cc_, battleScene->livingMemberMask_58c8_, battleScene->resultMessageKind_58c9_, battleScene->resultMonsterId_58ca_);
        if (battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ == 0) {
            QueueBattleExperiencePacket_ov017_021cd590(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->experienceGains_5758_, 0, 0);
            QueueBattleDropPackets_ov017_021cd35c(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->drops_58d0_, battleScene->dropCount_5900_, battleScene->dropRecipientMask_5901_);
            if (battleScene->isTreasureMapDropped_6e24_ != 0)
                func_ov017_021cd4c8(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->treasureMapItemId_6e28_, battleScene->dropRecipientMask_5901_);
            if (battleScene->pBattle_29c_->metalExperience_8e34_ != 0) {
                unsigned int metalExperience = inline_ov023_021edf54_4(battleScene->pBattle_29c_->experienceMultiplier_8e3c_, battleScene->pBattle_29c_->metalExperience_8e34_);
                GameState* gameState = GameState::GetInstance();
                for (int i = 0; i < 4; i++) {
                    if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i))
                        gainedMetalExperience[i] = CalculateExperienceShare_ov023_021f4098(battleScene, i, metalExperience);
                }
                QueueBattleExperiencePacket_ov017_021cd590(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, gainedMetalExperience, 0, 1);
                int protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
                Struct_ov023_021edf54_21 records;
                GetBattleRecords_020ac4c0(&records);
                func_020a0858((Struct_020a0858*)&records, gainedMetalExperience[protagonistObjectIndex]);
                func_020a0300((Struct_020a0300*)records.unknown_68_, gainedMetalExperience[protagonistObjectIndex]);
                SetBattleRecords_020ac494(&records);
            }
        }
    } else {
        if (gameResources->isHostLost_42e2_ != 0)
            SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
        if (IsLocalWirelessGuest_0202c540(wireless) && battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ != 0)
            messageWindow->hasTextSound_19b2_ = 0;
        if (!func_ov000_02160fd4(battleScene, 0x2000))
            return battleScene->step_eac_;
        if (!func_ov000_02160fd4(battleScene, 0x4000))
            return battleScene->step_eac_;
        if (!func_ov000_02160fd4(battleScene, 0x8000))
            return battleScene->step_eac_;
    }

    Struct_ov023_021edf54_12* defeatedMonster;
    int i;
    Struct_ov023_021edf54_12* defeatedMonsters;
    int entryCount;
    Struct_ov023_021edf54_14* battleForDefeats = battleScene->pBattle_29c_;
    entryCount = battleForDefeats->entryCount_8e30_;
    defeatedMonsters = battleForDefeats->defeatedMonsters_8d66_;
    for (i = 0; i < entryCount; i++) {
        defeatedMonster = &defeatedMonsters[i];
        Struct_ov023_021ed7e0 entry;
        func_ov023_021ed7e0(&entry);
        short monsterListId = defeatedMonster->monsterListId_4_;
        if (GetDefeatedMonsterListEntries_020ac020(0, &monsterListId, (int*)&entry, 1)) {
            unsigned int totalDefeatCount = entry.unknown_0_0_ + defeatedMonster->defeatCount_0_3_;
            if (totalDefeatCount > 999)
                totalDefeatCount = 999;
            entry.unknown_0_0_ = totalDefeatCount;
            if (defeatedMonster->isFullyRecorded_6_ != 0)
                entry.isFullyRecorded_1_2_ = defeatedMonster->isFullyRecorded_6_;
            SetDefeatedMonsterListEntries_020abe84(0, &monsterListId, &entry, 1);
        }
    }

    Struct_ov023_021edf54_8* snapshot = _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->snapshots_118_;
    for (int i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i)) {
            Struct_ov023_021edf54_11* member = (Struct_ov023_021edf54_11*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
            if (member != 0) {
                snapshot->memberIndex_0_ = i;
                snapshot->vocation_1_ = member->pPartyMemberData_150_->vocation_950_;
                snapshot->level_2_ = GetLevel_0202053c(member);
                snapshot->isDead_3_ = IsDead_02010088((Struct_02010088*)member);
                snapshot->experience_4_ = battleScene->experienceGains_5758_[i] + func_ov023_021eea98((Struct_ov023_021edf54*)member);
                Struct_ov023_021edf54_7* memberData = (Struct_ov023_021edf54_7*)func_02053c6c((unsigned char*)member);
                snapshot->memberData_38_.unknown_0_ = memberData->unknown_0_;
                snapshot->memberData_38_.unknown_18_ = memberData->unknown_18_;
                snapshot->memberData_38_.unknown_3c_ = memberData->unknown_3c_;
                snapshot->memberData_38_.currentStats_94_ = memberData->currentStats_94_;
                snapshot->memberData_38_.experience_138_ = memberData->experience_138_;
                snapshot->memberData_38_.levels_16c_ = memberData->levels_16c_;
                snapshot->memberData_38_.revocationCounts_186_ = memberData->revocationCounts_186_;
                snapshot->memberData_38_.equipment_194_ = memberData->equipment_194_;
                snapshot->memberData_38_.battleParams_2f4_ = memberData->battleParams_2f4_;
                snapshot->memberData_38_.heldItems_454_ = memberData->heldItems_454_;
                snapshot->memberData_38_.skillPoints_464_ = memberData->skillPoints_464_;
                snapshot->memberData_38_.hiddenStartTimestamp_480_ = memberData->hiddenStartTimestamp_480_;
                snapshot->memberData_38_.appearance_488_ = memberData->appearance_488_;
                snapshot->memberData_38_.vocationEquipment_4a4_ = memberData->vocationEquipment_4a4_;
                snapshot->memberData_38_.remainingSkillPoints_564_ = memberData->remainingSkillPoints_564_;
                snapshot->memberData_38_.unknown_566_ = memberData->unknown_566_;
                snapshot->memberData_38_.objectIndex_568_ = memberData->objectIndex_568_;
                snapshot->memberData_38_.color_56a_ = memberData->color_56a_;
                snapshot->memberData_38_.unknown_56b_ = memberData->unknown_56b_;
                snapshot->memberData_38_.isHiddenFromMonsters_56c_ = memberData->isHiddenFromMonsters_56c_;
                snapshot->memberData_38_.isHiddenByHolyWater_56d_ = memberData->isHiddenByHolyWater_56d_;
                snapshot->memberData_38_.isReloadPending_56e_ = memberData->isReloadPending_56e_;
#if defined(jpn)
                snapshot->memberData_38_.unknown_56f_ = memberData->unknown_56f_;
#else
                snapshot->memberData_38_.sharedNameBuffer_56f_ = memberData->sharedNameBuffer_56f_;
                snapshot->memberData_38_.equipmentNames_570_ = memberData->equipmentNames_570_;
#endif
                snapshot->memberData_38_.equipData_6f0_ = memberData->equipData_6f0_;
                snapshot->memberData_38_.seedBonuses_850_ = memberData->seedBonuses_850_;
                snapshot->memberData_38_.learnedSkillEntries_8ec_ = memberData->learnedSkillEntries_8ec_;
                snapshot->memberData_38_.learnedSpells_910_ = memberData->learnedSpells_910_;
                snapshot->memberData_38_.unknown_91c_ = memberData->unknown_91c_;
                snapshot->memberData_38_.unknown_934_ = memberData->unknown_934_;
                snapshot->memberData_38_.tactic_94c_ = memberData->tactic_94c_;
                snapshot->memberData_38_.vocation_950_ = memberData->vocation_950_;
                snapshot->memberData_38_.takenVocations_954_ = memberData->takenVocations_954_;
                snapshot->memberData_38_.unknown_956_ = memberData->unknown_956_;
                snapshot->memberData_38_.unknown_958_ = memberData->unknown_958_;
                snapshot->memberData_38_.unknown_95a_ = memberData->unknown_95a_;
                snapshot->memberData_38_.unknown_95c_ = memberData->unknown_95c_;
                snapshot->memberData_38_.unknown_95e_ = memberData->unknown_95e_;
                snapshot->memberData_38_.unknown_960_ = memberData->unknown_960_;
                snapshot->memberData_38_.unknown_962_ = memberData->unknown_962_;
                strcpy(snapshot->name_8_, member->pBaseStats_134_);
                snapshot++;
                _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->snapshotCount_2798_++;
            }
        }
    }
    _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->partyOrderCount_279d_ = GetPartyOrder_020114ec((char*)gameState, _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->partyOrder_2799_);

    if (battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ == 0)
        _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->isNothingGained_10_ = func_ov023_021f5150(battleScene, battleScene->pBattleSetup_2a0_, battleScene->experienceGains_5758_, &battleScene->goldEarned_5768_, 0) ? 1 : 0;

    if (IsLocalWirelessGuest_0202c540(wireless) && battleScene->pBattleSetup_2a0_->scriptedBattleId_c_ == 0x13)
        AddEventSyncPlayer_020e39d4(GetEventSyncTable_020e3808(), 0, 1, 0x71e8);
    return 2;
}
