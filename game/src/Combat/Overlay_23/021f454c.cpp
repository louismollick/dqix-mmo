#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int func_02032370(int arg0);

struct Struct_02010088;
struct Struct_02053dfc;
struct Struct_02070b6c_3;

extern "C" int GetPartyOrderEntry_02011518(void* gameState, unsigned int index);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int func_02053dfc(struct Struct_02053dfc* arg0);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" unsigned short GetLevel_0202053c(void* gameObject);

struct Struct_ov023_021f454c_7 {
    unsigned short unknown_0_;
    unsigned char dropRateIndex_2_;
    unsigned char dropRateIndex_3_;
    unsigned short dropItemId_4_;
    unsigned short dropItemId_6_;
};

extern "C" struct Struct_ov023_021f454c_7* FindMonsterBattleData_02070fd0(struct Struct_02070b6c_3* table, int monsterId);

#if defined(jpn)
#define data_ov023_021fd888 data_ov023_021fcb3c
#endif
extern int data_ov023_021fd888[];

struct Struct_ov023_021f454c {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    unsigned char* pPartyMemberData_150_;
};

struct Struct_ov023_021f454c_2 {
    unsigned short unknown_0_0_ : 3;
    unsigned short defeatCount_0_3_ : 11;
    unsigned short isSecondDropGuaranteed_1_6_ : 1;
    unsigned short isFirstDropGuaranteed_1_7_ : 1;
    unsigned short monsterId_2_;
    unsigned short unknown_4_;
    unsigned char unknown_6_;
    unsigned char unknown_7_;
    unsigned char unknown_8_;
    unsigned char unrewardedDefeatCount_9_;
};

struct Struct_ov023_021f454c_3 {
    char unknown_0_[0x8d66];
    struct Struct_ov023_021f454c_2 defeatedMonsters_8d66_[12];
    char unknown_8dde_[0x8e30 - 0x8dde];
    int entryCount_8e30_;
};

struct Struct_ov023_021f454c_4 {
    char unknown_0_[0x24];
    unsigned char isRegularMapBoss_24_;
    unsigned char isLegacyMapBoss_25_;
};

struct Struct_ov023_021f454c_5 {
    unsigned short itemId_0_;
    unsigned short monsterId_2_0_ : 15;
    unsigned short unknown_3_7_ : 1;
    unsigned char dropSlot_4_;
    signed char memberIndex_5_;
};

struct Struct_ov023_021f454c_6 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    struct Struct_ov023_021f454c_3* pBattle_29c_;
    struct Struct_ov023_021f454c_4* pBattleSetup_2a0_;
#if defined(jpn)
    char unknown_220_[0x5abc - 0x220];
#else
    char unknown_2a4_[0x58cc - 0x2a4];
#endif
    unsigned short turnCount_58cc_;
    char unknown_58ce_[2];
    struct Struct_ov023_021f454c_5 drops_58d0_[8];
    unsigned char dropCount_5900_;
    signed char dropRecipientMask_5901_;
#if defined(jpn)
    char unknown_5af2_[0x7014 - 0x5af2];
#else
    char unknown_5902_[0x6e24 - 0x5902];
#endif
    int isTreasureMapDropped_6e24_;
    unsigned short treasureMapItemId_6e28_;
    unsigned char treasureMapType_6e2a_;
    unsigned char treasureMapLegacyBossID_6e2b_;
    unsigned short isTreasureMapLegacy_6e2c_;
};

#define IsSpecial(info) ((info)->isRegularMapBoss_24_ != 0 || (info)->isLegacyMapBoss_25_ != 0)

#if defined(jpn)
enum { Enum_ov023_021f454c_9196 = 0x240c };
#else
enum { Enum_ov023_021f454c_9196 = 0x23ec };
#endif

// USA: RollBattleDrops_ov023_021f454c
extern "C" ARM void RollBattleDrops_ov023_021f454c(struct Struct_ov023_021f454c_6* battleScene) {
    unsigned char treasureMapInfo[4];
    GameState* gameState;
    unsigned short mapBossMonsterId;
    int entryCount;
    float turnCount;
    int dropChancePercent;
    struct Random* random;
    int j;
    int monsterId;
    struct Struct_ov023_021f454c_2* defeatedMonsters;
    int secondDropRateIndex;
    int firstDropRateIndex;
    struct Struct_02070b6c_3* monsterBattleDataTable;
    DetailedTreasureMapData* treasureMap;
    int i;
    int treasureRate;
    struct Struct_ov023_021f454c_2* defeatedMonster;
    struct Struct_ov023_021f454c_5* drop;

    gameState = GameState::GetInstance();
    monsterBattleDataTable = (struct Struct_02070b6c_3*)((char*)battleScene->pBattleSetup_2a0_ + 0x684);
    func_0202ae18();
    treasureMap = ((ActiveGrottoClass*)((char*)GetZone3D_02012fe4() + Enum_ov023_021f454c_9196))->GetDetailedData();
    mapBossMonsterId = 0;
    if (IsSpecial(battleScene->pBattleSetup_2a0_)) {
        if (treasureMap->mapType_ == 1) {
            mapBossMonsterId = treasureMap->regular_.bossMonsterID_;
        } else if (treasureMap->mapType_ == 2) {
            mapBossMonsterId = treasureMap->legacy_.MaybeGetCurrentAlternateID();
        }
    }

    battleScene->dropCount_5900_ = 0;
    battleScene->dropRecipientMask_5901_ = 0;
    entryCount = battleScene->pBattle_29c_->entryCount_8e30_;
    defeatedMonsters = battleScene->pBattle_29c_->defeatedMonsters_8d66_;
    drop = battleScene->drops_58d0_;
    turnCount = (float)battleScene->turnCount_58cc_;
    for (i = 0; i < 5; i++) {
        dropChancePercent = 100;
        if (i > 0) {
            int partyMemberIndex = GetPartyOrderEntry_02011518(gameState, (unsigned char)(i - 1));
            struct Struct_ov023_021f454c* partyMember = (struct Struct_ov023_021f454c*)GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
            if (partyMember == 0) continue;
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, partyMemberIndex)) continue;
            if (IsDead_02010088((struct Struct_02010088*)partyMember)) continue;
            if ((float)(unsigned int)func_02053dfc((struct Struct_02053dfc*)partyMember) / turnCount < 0.5f) continue;
            if (!HasLearnedSkillEntry_02083b00(partyMember->pPartyMemberData_150_, 0xa4)) continue;
            dropChancePercent = GetLevel_0202053c(partyMember);
            drop->memberIndex_5_ = partyMemberIndex;
        } else {
            drop->memberIndex_5_ = -1;
        }

        if (IsSpecial(battleScene->pBattleSetup_2a0_)) {
            int bossEntryIndex;
            for (bossEntryIndex = 0; bossEntryIndex < entryCount; bossEntryIndex++) {
                if (mapBossMonsterId == defeatedMonsters[bossEntryIndex].monsterId_2_) break;
            }
            struct Struct_ov023_021f454c_2* defeatedBoss = 0;
            if (bossEntryIndex < entryCount) defeatedBoss = &defeatedMonsters[bossEntryIndex];
            random = GetBTRandom();
            for (int k = 2; k >= 0; k--) {
                treasureRate = treasureMap->treasureDropRates_[k];
                if (i > 0) {
                    int scaledTreasureRate = treasureRate * dropChancePercent / 100;
                    if (treasureMap->treasureDropRates_[k] >= 100) scaledTreasureRate = 0;
                    treasureRate = scaledTreasureRate;
                } else if (defeatedBoss != 0) {
                    if (defeatedBoss->isSecondDropGuaranteed_1_6_ && k == 2) treasureRate = 100;
                    if (defeatedBoss->isFirstDropGuaranteed_1_7_ && k == 1) treasureRate = 100;
                }
                if (NextRandomMax(random, 100) >= treasureRate) continue;
                treasureMap->discoveredTreasures_[k] = 1;
                if (GetTreasureMapTypeFromItemID(treasureMap->treasureItemIDs_[k], treasureMapInfo)) {
                    if (battleScene->isTreasureMapDropped_6e24_ == 0) {
                        battleScene->isTreasureMapDropped_6e24_ = 1;
                        battleScene->treasureMapItemId_6e28_ = treasureMap->treasureItemIDs_[k];
                        battleScene->treasureMapType_6e2a_ = treasureMapInfo[0];
                        battleScene->treasureMapLegacyBossID_6e2b_ = treasureMapInfo[1];
                        battleScene->isTreasureMapLegacy_6e2c_ = *(unsigned short*)&treasureMapInfo[2];
                    }
                    continue;
                }
                drop->itemId_0_ = treasureMap->treasureItemIDs_[k];
                drop->monsterId_2_0_ = mapBossMonsterId;
                struct Struct_ov023_021f454c_7* bossBattleData = FindMonsterBattleData_02070fd0(monsterBattleDataTable, mapBossMonsterId);
                if (bossBattleData != 0) {
                    if (bossBattleData->dropItemId_6_ == drop->itemId_0_) {
                        drop->dropSlot_4_ = 2;
                    } else if (bossBattleData->dropItemId_4_ == drop->itemId_0_) {
                        drop->dropSlot_4_ = 1;
                    } else {
                        drop->dropSlot_4_ = 0;
                    }
                }
                battleScene->dropCount_5900_++;
                if (battleScene->dropCount_5900_ >= 8) break;
                signed char treasureMemberIndex = drop->memberIndex_5_;
                drop++;
                drop->memberIndex_5_ = treasureMemberIndex;
            }
        }

        if (battleScene->dropCount_5900_ >= 8) break;

        for (j = 0; j < entryCount; j++) {
            defeatedMonster = &defeatedMonsters[j];
            if (defeatedMonster->defeatCount_0_3_ == defeatedMonster->unrewardedDefeatCount_9_) continue;
            monsterId = defeatedMonster->monsterId_2_;
            struct Struct_ov023_021f454c_7* monsterBattleData = FindMonsterBattleData_02070fd0(monsterBattleDataTable, monsterId);
            if (monsterBattleData == 0) continue;
            if (IsSpecial(battleScene->pBattleSetup_2a0_) && mapBossMonsterId == monsterId) continue;

            secondDropRateIndex = monsterBattleData->dropRateIndex_3_;
            int secondDropRate = data_ov023_021fd888[secondDropRateIndex];
            if (secondDropRate > 0) {
                if (i > 0) {
                    int scaledSecondDropRate = secondDropRate * 100 / dropChancePercent;
                    if (secondDropRateIndex == 0) scaledSecondDropRate = 0;
                    secondDropRate = scaledSecondDropRate;
                } else if (defeatedMonster->isSecondDropGuaranteed_1_6_) {
                    secondDropRate = 1;
                }
                if (secondDropRate > 0 && func_02032370(secondDropRate) == 0) {
                    drop->itemId_0_ = monsterBattleData->dropItemId_6_;
                    drop->monsterId_2_0_ = monsterId;
                    drop->dropSlot_4_ = 2;
                    battleScene->dropCount_5900_++;
                    if (battleScene->dropCount_5900_ >= 8) break;
                    signed char secondDropMemberIndex = drop->memberIndex_5_;
                    drop++;
                    drop->memberIndex_5_ = secondDropMemberIndex;
                    continue;
                }
            }

            firstDropRateIndex = monsterBattleData->dropRateIndex_2_;
            int firstDropRate = data_ov023_021fd888[firstDropRateIndex];
            if (firstDropRate <= 0) continue;
            if (i > 0) {
                int scaledFirstDropRate = firstDropRate * 100 / dropChancePercent;
                if (firstDropRateIndex == 0) scaledFirstDropRate = 0;
                firstDropRate = scaledFirstDropRate;
            } else if (defeatedMonster->isFirstDropGuaranteed_1_7_) {
                firstDropRate = 1;
            }
            if (firstDropRate <= 0) continue;
            if (func_02032370(firstDropRate) != 0) continue;
            drop->itemId_0_ = monsterBattleData->dropItemId_4_;
            drop->monsterId_2_0_ = monsterId;
            drop->dropSlot_4_ = 1;
            battleScene->dropCount_5900_++;
            if (battleScene->dropCount_5900_ >= 8) break;
            signed char firstDropMemberIndex = drop->memberIndex_5_;
            drop++;
            drop->memberIndex_5_ = firstDropMemberIndex;
        }

        if (battleScene->dropCount_5900_ >= 8) break;
    }

    if (battleScene->dropCount_5900_ != 0 || battleScene->isTreasureMapDropped_6e24_ != 0) {
        for (int k = 0; k < 4; k++) {
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, k)) continue;
            struct Struct_ov023_021f454c* recipient = (struct Struct_ov023_021f454c*)GetPartyMemberBaseByIndex_0200ff1c(gameState, k);
            if (recipient == 0) continue;
            if (!((float)(unsigned int)func_02053dfc((struct Struct_02053dfc*)recipient) / turnCount < 0.5f)) {
                battleScene->dropRecipientMask_5901_ |= 1 << k;
            }
        }
    }
}
