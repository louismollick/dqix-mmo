#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
struct GameObject_02032e58;

struct Party_02048150;
struct BattleScene_ov000_02163a7c;
struct Struct_02010088;
struct Struct_02010604;
struct TextWindowManager_0205d6a0 { char unknown_0_[4]; };
struct Struct_ov023_021d9988;
struct StringList_02072a68_2 { char unknown_0_[4]; };
struct Struct_ov023_021eeaac_2 {
    int state_0_, loadTaskId_4_; char unknown_8_[9]; signed char levelEntriesMemberIndex_11_;
    unsigned char hasLevelUp_12_[4]; char unknown_16_[2]; int memberIndex_18_;
#if defined(jpn)
    char unknown_1c_[0x118-0x1c]; char memberRecords_118_[0x2498-0x118]; unsigned char memberRecordCount_2788_;
#else
    char unknown1_1c_[0x118-0x1c]; char memberRecords_118_[0x2788-0x118]; unsigned char memberRecordCount_2788_;
#endif

    char partyOrder_2789_[4]; unsigned char partyOrderCount_278d_;
};
struct Struct_ov023_021f03a0 { unsigned char unknown_0_, vocation_1_, level_2_, isDead_3_; int experience_4_; };
struct Struct_ov003_02162f40 { char unknown_0_[0x25]; unsigned char isLegacyMapBoss_25_; };
struct Struct_ov023_021f03a0_2 { char unknown_0_[0x11b]; unsigned char setupState_11b_; char unknown_11c_[2]; unsigned char memberRecordCount_11e_; char unknown_11f_; void* pMemberRecords_120_; };
struct Struct_ov023_021f0a5c_3 { char requestedLevelEntry_0_[0x54]; };
struct BattleScene_ov000_02160da0 {
    char unknown_0_[0x30]; SafeAllocator unknown_30_;
#if defined(jpn)
    char unknown_44_[0x218-0x30-sizeof(SafeAllocator)]; void* pBattle_29c_; Struct_ov003_02162f40* unknown_2a0_;
#else
    char unknown1_44_[0x29c-0x30-sizeof(SafeAllocator)]; void* pBattle_29c_; Struct_ov003_02162f40* unknown_2a0_;
#endif

#if defined(jpn)
    char unknown_220_[0xb94-0x220]; char unknown_c18_[4]; char unknown_b98_[0xe28-0xb98]; int step_eac_;
#else
    char unknown_2a4_[0xc18-0x2a4]; char unknown_c18_[4]; char unknown_c1c_[0xeac-0xc1c]; int step_eac_;
#endif

#if defined(jpn)
    char unknown_e2c_[0x371c-0xe2c]; char unknown_3760_[0x38a4-0x371c]; TextWindowManager_0205d6a0 windowManager_38e8_;
#else
    char unknown_eb0_[0x3760-0xeb0]; char unknown_3760_[0x38e8-0x3760]; TextWindowManager_0205d6a0 windowManager_38e8_;
#endif

#if defined(jpn)
    char unknown_38a8_[0x5778-0x38a8]; Struct_ov023_021f03a0_2* pResultPanel_5588_;
#else
    char unknown_38ec_[0x5588-0x38ec]; Struct_ov023_021f03a0_2* pResultPanel_5588_;
#endif

#if defined(jpn)
    char unknown_577c_[0x5948-0x577c]; int experienceGains_5758_[4]; int goldEarned_5768_; unsigned char isExperienceGiven_576c_;
#else
    char unknown_558c_[0x5758-0x558c]; int experienceGains_5758_[4]; int goldEarned_5768_; unsigned char isExperienceGiven_576c_;
#endif

#if defined(jpn)
    char unknown_595d_[3]; Struct_ov023_021f0a5c_3 levelEntries_5770_[4]; char unknown_5ab0_[0x5af4-0x5ab0]; StringList_02072a68_2 resultStringList_5904_;
#else
    char unknown_576d_[3]; Struct_ov023_021f0a5c_3 levelEntries_5770_[4]; char unknown_58c0_[0x5904-0x58c0]; StringList_02072a68_2 resultStringList_5904_;
#endif

};
struct Struct_02092e0c {
#if defined(jpn)
    char unknown_0_[0x10]; void* pTargetNoun_10_; char unknown_14_[0x868-0x14]; int isOpen_998_;
#else
    char unknown1_0_[0x10]; void* pTargetNoun_10_; char unknown1_14_[0x998-0x14]; int isOpen_998_;
#endif

#if defined(jpn)
    char unknown_86c_[0x17de - 0x86c]; unsigned char nextPageMarkerCounter_19ae_, isNextPageMarkerVisible_19af_;
#else
    char unknown_99c_[0x19ae - 0x99c]; unsigned char nextPageMarkerCounter_19ae_, isNextPageMarkerVisible_19af_;
#endif

#if defined(jpn)
    char unknown_17e0_[2]; unsigned char hasTextSound_19b2_; char unknown_17e3_[0x17fb-0x17e3]; unsigned char hasNextPageMarker_19ca_;
#else
    char unknown_19b0_[2]; unsigned char hasTextSound_19b2_; char unknown_19b3_[0x19ca-0x19b3]; unsigned char hasNextPageMarker_19ca_;
#endif

};
struct Struct_020391ac { char unknown_0_[0xc1]; unsigned char flagsAndIdlePose_c1_; unsigned char unknown_c2_0_ : 4; unsigned char unknown_c2_4_ : 1; unsigned char unknown_c2_5_ : 3; };
extern "C" Struct_ov023_021eeaac_2* _ZZ21inline_ov023_021f4c04vE1s;
extern "C" Struct_02092e0c* GetMessageWindow_020421a0();
extern "C" void* func_0202ae18();
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void func_ov023_021ed988(char*, int);
extern "C" void SetBattlingPartyMembersVisible_ov000_02163b90(BattleScene_ov000_02160da0*, int);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(BattleScene_ov000_02160da0*, int, int);
extern "C" void SetCombatantsOpaque_ov000_02163a7c(BattleScene_ov000_02163a7c*);
extern "C" void func_ov000_021639b4(BattleScene_ov000_02160da0*);
extern "C" void MoveAllCombatantsToCellPositions_ov000_02167dd8(unsigned char*);
extern "C" int CollectCombatantIndices_ov000_02153e40(void*, short*, int, int);
extern "C" void PlaceCombatantOnCell_02048cf0(GameObject*, int);
extern "C" void AimBattleCameraAtParty_ov000_0216e3c4(void*);
extern "C" unsigned char* GetCombatantSlots_ov000_02163524(void*);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" void ClearCombatantEffectSlot_020d7334(unsigned char*, int);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void ResumeAnimation_0203400c(GameObject_02032e58*);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*, int);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void*, int);
extern "C" void func_ov023_021d8a40(Struct_ov023_021f03a0_2*);
extern "C" void func_ov023_021d8cb4(void*, void*);
extern "C" void SetResultPanelPartyOrder_ov023_021d9988(Struct_ov023_021d9988*, void*, unsigned int);
extern "C" void ClearMessageParams_02046380(Struct_02092e0c*);
extern "C" void SetResultPanelExperienceGains_ov023_021d8ddc(Struct_ov023_021f03a0_2*, int*);
extern "C" int GetPartyOrderEntry_02011518(void*, unsigned int);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2*, int);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(Struct_02092e0c*, char*, int, int);
#endif
extern "C" Struct_ov023_021f03a0* FindBattleEndMemberRecord_ov023_021f0360(void*, int);
extern "C" int ReadLevelEntries_02082490(Struct_ov023_021f0a5c_3*, void*, unsigned int, unsigned char, int);
extern "C" int func_ov023_021f4438(BattleScene_ov000_02160da0*);
extern "C" int IsMessageDismissed_ov023_021f4fc8();
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2*);

#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_02092e0c*,char*,int);
#endif
// USA: UpdateBattleEndExperiencePhase_ov023_021f03a0
extern "C" ARM int UpdateBattleEndExperiencePhase_ov023_021f03a0(BattleScene_ov000_02160da0* battleScene) {
    int i;
    char text[256];
#if defined(jpn)

#else
    char noun[12];
#endif

    char filename[40];
    short indices[12];
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021eeaac_2* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    Struct_02092e0c* messageWindow = GetMessageWindow_020421a0();
    func_0202ae18();
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    IsInParty_02086ef0((Party_02048150*)GetParty_02010828(gameState), phaseState->memberIndex_18_);
    if (phaseState->state_0_ == 0) {
        if (battleScene->isExperienceGiven_576c_) func_ov023_021ed988((char*)battleScene, 0);
        SetBattlingPartyMembersVisible_ov000_02163b90(battleScene, 1);
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
        SetCombatantsOpaque_ov000_02163a7c((BattleScene_ov000_02163a7c*)battleScene);
        func_ov000_021639b4(battleScene);
        ClearFlags04(gameResources, 0x400);
        MoveAllCombatantsToCellPositions_ov000_02167dd8((unsigned char*)battleScene);
        void* battle = battleScene->pBattle_29c_;
        int count;
        GameState* gameState = GameState::GetInstance();
        count = CollectCombatantIndices_ov000_02153e40(battle, indices, 12, 0);
        for (i = 0; i < count; i++) {
            GameObject* combatant = gameState->GetCombatantByIndex(indices[i]);
            if (combatant) PlaceCombatantOnCell_02048cf0(combatant, 0);
        }
        AimBattleCameraAtParty_ov000_0216e3c4(battleScene->unknown_c18_);
        unsigned char* combatantSlots = GetCombatantSlots_ov000_02163524(battleScene);
        GameState* visibilityGameState = GameState::GetInstance();
        for (int i = 0; i < 4; i++) {
            if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i)) {
                if (combatantSlots) ClearCombatantEffectSlot_020d7334(combatantSlots, i);
                GameObject* combatant = visibilityGameState->GetCombatantByIndex(i);
                if (combatant && !IsDead_02010088((Struct_02010088*)combatant)) {
                    ((Struct_020391ac*)combatant)->flagsAndIdlePose_c1_ &= ~0xf0;
                    SetMotion_02033b88((Struct_02010604*)combatant, 0);
                    combatant->obj3D_.SkipAnimationTransition();
                    ResumeAnimation_0203400c((GameObject_02032e58*)combatant);
                    combatant->obj3D_.MakeVisible();
                }
            }
        }
        for (int i = 0; i < 8; i++) {
            GameObject* enemy = GetEnemyByIndex_0200fea4(visibilityGameState, i + 0xc0);
            if (enemy && ((Struct_020391ac*)enemy)->unknown_c2_4_) enemy->obj3D_.MakeVisible();
        }
        CloseTextWindows_0205d6a0(&battleScene->windowManager_38e8_, 1);
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x40000);
        battleScene->unknown_30_.Reset();
        battleScene->pResultPanel_5588_ = (Struct_ov023_021f03a0_2*)battleScene->unknown_30_.Allocate(0x12c);
        func_ov023_021d8a40(battleScene->pResultPanel_5588_);
        func_ov023_021d8cb4(battleScene->pResultPanel_5588_, battleScene->unknown_3760_);
        Struct_ov023_021eeaac_2* recordPhaseState = _ZZ21inline_ov023_021f4c04vE1s;
        unsigned char memberRecordCount = recordPhaseState->memberRecordCount_2788_;
        Struct_ov023_021f03a0_2* resultPanel = battleScene->pResultPanel_5588_;
        resultPanel->pMemberRecords_120_ = recordPhaseState->memberRecords_118_;
        resultPanel->memberRecordCount_11e_ = memberRecordCount;
        SetResultPanelPartyOrder_ov023_021d9988((Struct_ov023_021d9988*)battleScene->pResultPanel_5588_, _ZZ21inline_ov023_021f4c04vE1s->partyOrder_2789_, _ZZ21inline_ov023_021f4c04vE1s->partyOrderCount_278d_);
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 1) {
        if (battleScene->pResultPanel_5588_->setupState_11b_ != 0xff) goto done;
#if defined(jpn)

#else
        ClearMessageParams_02046380(messageWindow);
#endif

        SetResultPanelExperienceGains_ov023_021d8ddc(battleScene->pResultPanel_5588_, battleScene->experienceGains_5758_);
        BaseCombatStats* baseStats = 0;
        if (battleScene->unknown_2a0_->isLegacyMapBoss_25_) {
            for (int i = 0; i < 4 && !baseStats; i++) {
                int partyMemberIndex = GetPartyOrderEntry_02011518(gameState, (unsigned char)i);
                if (battleScene->experienceGains_5758_[partyMemberIndex]) {
                    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
#if defined(jpn)

#else
#if defined(jpn)

#else
                    InitPartyMemberNoun_020e4bf4(noun, partyMemberIndex);
#endif

#endif

                    baseStats = partyMember->baseStats_;
                }
            }
        } else {
            for (int i = 0; i < 4; i++) {
                int partyMemberIndex = GetPartyOrderEntry_02011518(gameState, (unsigned char)i);
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
                if (partyMember && IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, partyMemberIndex) && !IsDead_02010088((Struct_02010088*)partyMember)) {
#if defined(jpn)

#else
#if defined(jpn)

#else
                    InitPartyMemberNoun_020e4bf4(noun, partyMemberIndex);
#endif

#endif

                    baseStats = partyMember->baseStats_;
                    break;
                }
            }
        }
        int earnerCount = 0;
        for (int i = 0; i < 4; i++) if (battleScene->experienceGains_5758_[i]) earnerCount++;
        if (!baseStats) {
            for (int i = 0; i < 4; i++) {
#if defined(jpn)
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (partyMember && IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i) && !GetCompanionByIndex_0200ff58(gameState, i))
                    baseStats = partyMember->baseStats_;
#else
                if (GetPartyMemberBaseByIndex_0200ff1c(gameState, i) && IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i) && !GetCompanionByIndex_0200ff58(gameState, i))
                    InitPartyMemberNoun_020e4bf4(noun, i);
#endif

            }
        }
#if defined(jpn)
        if (earnerCount > 1) sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x1a), baseStats);
        else sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x19), baseStats);
#else
        messageWindow->pTargetNoun_10_ = noun;
        int stringId = 0x19;
        if (earnerCount > 1) stringId = 0x1a;
        sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, stringId));
#endif

        strcat(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x22));
#if defined(jpn)
        StartMessage_0204500c(messageWindow, text, 1);
#else
        StartMessage_0204500c(messageWindow, text, 1, 0xe3);
#endif

        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 2) {
        Struct_ov023_021f03a0* record = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, phaseState->levelEntriesMemberIndex_11_);
        if (!record) {
            phaseState->levelEntriesMemberIndex_11_++;
            if (phaseState->levelEntriesMemberIndex_11_ >= 4) phaseState->state_0_ = 4;
            return battleScene->step_eac_;
        }
        sprintf(filename, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0), record->vocation_1_);
        phaseState->loadTaskId_4_ = loader->QueueLoadFile(filename, 0);
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 3) {
        if (!loader->GetTaskStatus(phaseState->loadTaskId_4_)) return battleScene->step_eac_;
        unsigned int fileSize;
        void* fileData;
        int partyMemberIndex = phaseState->levelEntriesMemberIndex_11_;
        loader->GetLoadedFileByID(phaseState->loadTaskId_4_, &fileData, &fileSize);
        loader->RemoveTask(phaseState->loadTaskId_4_);
        Struct_ov023_021f03a0* record = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, partyMemberIndex);
        if (fileData && ReadLevelEntries_02082490(&battleScene->levelEntries_5770_[partyMemberIndex], fileData, fileSize, record->level_2_, record->experience_4_)) {
            if (!record->isDead_3_) phaseState->hasLevelUp_12_[partyMemberIndex] = 1;
        }
        phaseState->levelEntriesMemberIndex_11_++;
        if (phaseState->levelEntriesMemberIndex_11_ < 4) {
            phaseState->state_0_ = 2;
            return battleScene->step_eac_;
        }
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 4) {
        int hasAnyLevelUp = 0;
        for (int i = 0; i < 4; i++) if (phaseState->hasLevelUp_12_[i]) { hasAnyLevelUp = 1; break; }
        int hasLoot = func_ov023_021f4438(battleScene);
        if (!hasAnyLevelUp && !hasLoot && !battleScene->goldEarned_5768_) {
            messageWindow->nextPageMarkerCounter_19ae_ = 0;
            messageWindow->hasNextPageMarker_19ca_ = 0;
            messageWindow->isNextPageMarkerVisible_19af_ = 0;
        }
        if (IsMessageDismissed_ov023_021f4fc8()) {
            ResetBattleEndPhaseState_ov023_021eefac(phaseState);
            return 7;
        }
    }
done:
    return battleScene->step_eac_;
}
