#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
struct Struct_ov023_021edf54;

struct Struct_ov023_021f00fc {
    char unknown_0_[8];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[0x2a - 0xa];
    signed char ownerObjectIndex_2a_;
};

struct Struct_ov023_021f00fc_2 {
    char unknown_0_[4];
    unsigned int experience_4_;
};

struct Struct_ov023_021f00fc_3 {
    char unknown_0_[0x10];
    unsigned char isNothingGained_10_;
};

struct Struct_ov023_021f00fc_4 {
#if defined(jpn)
    char unknown_0_[0x21c];
#else
    char unknown1_0_[0x2a0];
#endif
    Struct_ov023_021f00fc* pBattleSetup_2a0_;
    char unknown_2a4_[0xeac - 0x2a4];
    int step_eac_;
#if defined(jpn)
    char unknown_e2c_[0x5948 - 0xe2c];
#else
    char unknown_eb0_[0x5758 - 0xeb0];
#endif
    int experienceGains_5758_[4];
    int goldEarned_5768_;
    unsigned char isExperienceGiven_576c_;
    char unknown_576d_[0x58d0 - 0x576d];
    char drops_58d0_[0x5900 - 0x58d0];
    unsigned char dropCount_5900_;
    signed char dropRecipientMask_5901_;
    char unknown_5902_[0x6e24 - 0x5902];
    int isTreasureMapDropped_6e24_;
    unsigned short treasureMapItemId_6e28_;
};

extern "C" Struct_ov023_021f00fc_3* _ZZ21inline_ov023_021f4c04vE1s;

extern "C" void GetMessageWindow_020421a0();
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int GetObjectZeroAndCompanionIndices_02010038(GameState* gameState, unsigned char* outMemberObjectIndices);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" Struct_ov023_021f00fc_2* FindBattleEndMemberRecord_ov023_021f0360(void* phaseState, int partyMemberIndex);
extern "C" unsigned int func_ov023_021eea98(Struct_ov023_021edf54* arg0);
extern "C" void func_ov017_021cd4c8(unsigned short, unsigned short, signed char);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" int func_ov000_02160fd4(void* arg0, int arg1);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
void* func_0202ae18();
void QueueBattleExperiencePacket_ov017_021cd590(unsigned short fieldMonsterId, int* experienceGains, unsigned char isExperienceGiven, int arg3);
void QueueBattleDropPackets_ov017_021cd35c(unsigned short fieldMonsterId, void* drops, unsigned char dropCount, signed char dropRecipientMask);
int func_ov023_021f5150(Struct_ov023_021f00fc_4* arg0, Struct_ov023_021f00fc* arg1, int* arg2, int* arg3, int arg4);
}

// USA: UpdateBattleEndLegacyMapBossRewardsPhase_ov023_021f00fc
extern "C" ARM int UpdateBattleEndLegacyMapBossRewardsPhase_ov023_021f00fc(Struct_ov023_021f00fc_4* battleScene)
{
    GameState* gameState = GameState::GetInstance();
    GetMessageWindow_020421a0();
    void* wireless = func_0202ae18();
    GameResources* gameResources = GetGameResources();
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_ == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless))
    {
        unsigned char giverFlags[4];
        __clear(giverFlags, sizeof(giverFlags));
        if (battleScene->isExperienceGiven_576c_ != 0)
        {
            unsigned char ownMemberIndices[4];
            int ownMemberCount = GetObjectZeroAndCompanionIndices_02010038(gameState, ownMemberIndices);
            for (int i = 0; i < ownMemberCount; i++)
                giverFlags[ownMemberIndices[i]] = 1;
        }
        for (int i = 0; i < 4; i++)
        {
            if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i) && giverFlags[i] != 0)
            {
                Struct_ov023_021f00fc_2* memberRecord = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, i);
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (memberRecord != NULL)
                    memberRecord->experience_4_ = func_ov023_021eea98((Struct_ov023_021edf54*)partyMember);
                battleScene->experienceGains_5758_[i] = 0;
            }
        }
        QueueBattleExperiencePacket_ov017_021cd590(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->experienceGains_5758_, battleScene->isExperienceGiven_576c_, 0);
        QueueBattleDropPackets_ov017_021cd35c(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->drops_58d0_, battleScene->dropCount_5900_, battleScene->dropRecipientMask_5901_);
        if (battleScene->isTreasureMapDropped_6e24_ != 0)
            func_ov017_021cd4c8(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_, battleScene->treasureMapItemId_6e28_, battleScene->dropRecipientMask_5901_);
    }
    else
    {
        if (gameResources->unknown_42e2_ != 0)
            SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
        if (!func_ov000_02160fd4(battleScene, 0x4000))
            return battleScene->step_eac_;
        if (!func_ov000_02160fd4(battleScene, 0x8000))
            return battleScene->step_eac_;
    }
    _ZZ21inline_ov023_021f4c04vE1s->isNothingGained_10_ =func_ov023_021f5150(battleScene, battleScene->pBattleSetup_2a0_, battleScene->experienceGains_5758_, &battleScene->goldEarned_5768_, battleScene->isExperienceGiven_576c_) ? 1 : 0;
    int experienceSum = 0;
    for (int i = 0; i < 4; i++)
    {
        if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i))
            experienceSum += battleScene->experienceGains_5758_[i];
    }
    if (experienceSum > 0)
        return 6;
    return 0xb;
}
