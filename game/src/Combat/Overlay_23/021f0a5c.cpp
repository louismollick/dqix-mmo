#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif


struct GameState {
    static GameState* GetInstance();
};
struct GameObject;
struct Party_02048150;
struct StringList_02072a68_2 { char unknown_0_[4]; };
struct Struct_ov023_021d9988;
struct Struct_ov023_021f03a0 { unsigned char unknown_0_, vocation_1_, level_2_, isDead_3_; unsigned int experience_4_; };
struct Struct_ov023_021f03a0_2 { char unknown_0_[0x11b]; unsigned char setupState_11b_; char unknown_11c_[2]; unsigned char memberRecordCount_11e_; char unknown_11f_; void* pMemberRecords_120_; };
struct Struct_ov023_021f0a5c_2 {
    unsigned int requiredExperience_0_;
    unsigned short level_4_0_ : 7;
    unsigned short skillPoints_4_7_ : 9;
    char unknown_6_[0x14 - 6];
};
struct Struct_ov023_021f0a5c_3 { Struct_ov023_021f0a5c_2 requestedLevelEntry_0_, reachedLevelEntry_14_, levelUpGains_28_, attributeSusceptibilities_3c_; int unknown_50_; };
struct Struct_ov000_0215d63c_2 {
    char unknown_0_[0x138]; unsigned int experience_138_[0xd];
    char unknown_16c_[0x16c - 0x16c]; unsigned short levels_16c_[0x1fc];
    unsigned short remainingSkillPoints_564_;
#if defined(jpn)
    char unknown_566_[0x8b8 - 0x566]; int vocation_950_;
#else
    char unknown1_566_[0x950 - 0x566]; int vocation_950_;
#endif
};
#if defined(jpn)
struct BattleScene_ov000_02160da0 {
    char unknown_0_[0x30]; SafeAllocator unknown_30_;
    char unknown_44_[0xe28 - 0x30 - sizeof(SafeAllocator)]; int step_eac_;
    char unknown_e2c_[0x371c - 0xe2c]; char unknown_3760_[0x5778 - 0x371c];
    Struct_ov023_021f03a0_2* pResultPanel_5588_;
    char unknown_577c_[0x5960 - 0x577c]; Struct_ov023_021f0a5c_3 levelEntries_5770_[4];
    char unknown_5ab0_[0x5af4 - 0x5ab0]; StringList_02072a68_2 resultStringList_5904_;
};
#else
struct BattleScene_ov000_02160da0 {
    char unknown_0_[0x30]; SafeAllocator unknown_30_;
    char unknown_44_[0xeac - 0x30 - sizeof(SafeAllocator)]; int step_eac_;
    char unknown_eb0_[0x3760 - 0xeb0]; char unknown_3760_[0x5588 - 0x3760];
    Struct_ov023_021f03a0_2* pResultPanel_5588_;
    char unknown_558c_[0x5770 - 0x558c]; Struct_ov023_021f0a5c_3 levelEntries_5770_[4];
    char unknown_58c0_[0x5904 - 0x58c0]; StringList_02072a68_2 resultStringList_5904_;
};
#endif
struct Struct_ov023_021f0a5c {
    int state_0_, loadTaskId_4_; char unknown_8_[0x18 - 8]; int memberIndex_18_;
    unsigned char learnedSpellIds_1c_[4][0x14];
    unsigned char learnedSpellCounts_6c_[4];
    char unknown_70_[0xe5 - 0x70]; signed char nextPhase_e5_;
    char unknown_e6_[0xf0 - 0xe6]; char spellTable_f0_[0x118 - 0xf0];
#if defined(jpn)
    char memberRecords_118_[0x2498 - 0x118]; unsigned char memberRecordCount_2788_;
#else
    char memberRecords_118_[0x2788 - 0x118]; unsigned char memberRecordCount_2788_;
#endif
    char partyOrder_2789_[4]; unsigned char partyOrderCount_278d_;
};
#if defined(jpn)
struct Struct_02092e0c {
    char unknown_0_[0x10]; void* pTargetNoun_10_; char unknown_14_[0x868 - 0x14]; int isOpen_868_;
    char unknown_86c_[0x17e2 - 0x86c]; unsigned char hasTextSound_17e2_;
    char unknown_17e3_[0x17fb - 0x17e3]; unsigned char hasNextPageMarker_19ca_;
};
#else
struct Struct_02092e0c {
    char unknown_0_[0x10]; void* pTargetNoun_10_; char unknown_14_[0x998 - 0x14]; int isOpen_998_;
    char unknown_99c_[0x19b2 - 0x99c]; unsigned char hasTextSound_19b2_;
    char unknown_19b3_[0x19ca - 0x19b3]; unsigned char hasNextPageMarker_19ca_;
};
#endif

extern "C" Struct_ov023_021f0a5c* _ZZ21inline_ov023_021f4c04vE1s;
extern char gMusicManager_02109bf4[];

extern "C" Struct_02092e0c* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(Struct_02092e0c*);
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void* GetParty_02010828(GameState*);
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
struct Struct_ov023_021eeaac_2;
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2*);
extern "C" Struct_ov023_021f03a0* FindBattleEndMemberRecord_ov023_021f0360(void*, int);
extern "C" int ReadLevelEntries_02082490(Struct_ov023_021f0a5c_3*, void*, unsigned int, unsigned char, unsigned int);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*, int);
extern "C" Struct_ov000_0215d63c_2* func_02053c6c(unsigned char*);
extern "C" void SetLevelStats_02083cbc(Struct_ov000_0215d63c_2*, Struct_ov023_021f0a5c_2*, Struct_ov023_021f0a5c_2*);
extern "C" void CalculatePartyMemberStats_02083e28(Struct_ov000_0215d63c_2*, int);
extern "C" unsigned char LearnVocationSpellsAboveLevel_0209aa54(void*, GameObject*, unsigned char*, int);
struct Struct_ov023_021edf54;
extern "C" int func_ov023_021eea98(Struct_ov023_021edf54*);
extern "C" void CloseAndRedrawTextWindows_ov023_021d8b6c(void*);
extern "C" void CloseResultPanel_ov023_021d8af8(Struct_ov023_021f03a0_2*);
extern "C" void func_ov023_021d8a40(Struct_ov023_021f03a0_2*);
extern "C" void func_ov023_021d8cb4(void*, void*);
extern "C" void SetResultPanelPartyOrder_ov023_021d9988(Struct_ov023_021d9988*, void*, unsigned int);
extern "C" void func_ov023_021d8e4c(Struct_ov023_021f03a0_2*, int, Struct_ov023_021f0a5c_2*, Struct_ov023_021f0a5c_2*);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_02092e0c*, char*, int);
#else
extern "C" void StartMessage_0204500c(Struct_02092e0c*, char*, int, int);
#endif
extern "C" void PlayJingle_0209c6d8(void*, int);
extern "C" void func_ov017_021ce704(int);
extern "C" void func_ov017_021cc730(int, int, int, int);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" int IsMessageDismissed_ov023_021f4fc8();
extern "C" int func_ov023_021f5228(int);
extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" int IsJinglePlaying_0209ca2c(void*);

static inline int inline_ov023_021f0a5c(Struct_ov000_0215d63c_2* arg0) { return arg0->levels_16c_[arg0->vocation_950_]; }

// USA: UpdateBattleEndLevelUpPhase_ov023_021f0a5c
extern "C" ARM int UpdateBattleEndLevelUpPhase_ov023_021f0a5c(BattleScene_ov000_02160da0* battleScene) {
    char levelUpText[0x100];
    char attributesText[0x100];
    char filename[40];
    char levelUpNoun[12];
    char attributesNoun[12];
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021f0a5c* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    Struct_02092e0c* messageWindow = GetMessageWindow_020421a0();
#if !defined(jpn)
    ClearMessageParams_02046380(messageWindow);
#endif
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    char* addTag = FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x22);
    int isInParty = IsInParty_02086ef0((Party_02048150*)GetParty_02010828(gameState), phaseState->memberIndex_18_);
    if (phaseState->state_0_ == 0) {
        phaseState->memberIndex_18_++;
        if (phaseState->memberIndex_18_ >= 4) {
            ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
            return 0xb;
        }
        Struct_ov023_021f03a0* memberRecord = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, phaseState->memberIndex_18_);
        if (!memberRecord) return battleScene->step_eac_;
        sprintf(filename, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0), memberRecord->vocation_1_);
        phaseState->loadTaskId_4_ = loader->QueueLoadFile(filename, 0);
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 1) {
        if (!loader->GetTaskStatus(phaseState->loadTaskId_4_)) return battleScene->step_eac_;
        unsigned int fileSize;
        void* fileData;
        int loadedMemberIndex = phaseState->memberIndex_18_;
        loader->GetLoadedFileByID(phaseState->loadTaskId_4_, &fileData, &fileSize);
        loader->RemoveTask(phaseState->loadTaskId_4_);
        int hasLevelUp = 0;
        Struct_ov023_021f03a0* record = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, loadedMemberIndex);
        if (fileData && ReadLevelEntries_02082490(&battleScene->levelEntries_5770_[loadedMemberIndex], fileData, fileSize, record->level_2_, record->experience_4_)) {
            if (!record->isDead_3_) hasLevelUp = 1;
        }
        Struct_ov023_021f0a5c_2* levelUpGains = &battleScene->levelEntries_5770_[loadedMemberIndex].levelUpGains_28_;
        int previousLevel = record->level_2_;
        int newLevel = previousLevel + levelUpGains->level_4_0_;
        int isMemberSkipped = 0;
        if (hasLevelUp) {
            if (isInParty) {
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, loadedMemberIndex);
                if (partyMember) {
                    Struct_ov000_0215d63c_2* memberData = func_02053c6c((unsigned char*)partyMember);
                    memberData->levels_16c_[memberData->vocation_950_] = newLevel;
                    unsigned short skillPointRoom = 0xa28 - memberData->remainingSkillPoints_564_;
                    if (skillPointRoom < levelUpGains->skillPoints_4_7_) levelUpGains->skillPoints_4_7_ = skillPointRoom;
                    memberData->remainingSkillPoints_564_ += levelUpGains->skillPoints_4_7_;
                    SetLevelStats_02083cbc(memberData, &battleScene->levelEntries_5770_[loadedMemberIndex].reachedLevelEntry_14_, &battleScene->levelEntries_5770_[loadedMemberIndex].attributeSusceptibilities_3c_);
                    CalculatePartyMemberStats_02083e28(memberData, 0);
                    phaseState->learnedSpellCounts_6c_[loadedMemberIndex] = LearnVocationSpellsAboveLevel_0209aa54(phaseState->spellTable_f0_, partyMember, phaseState->learnedSpellIds_1c_[loadedMemberIndex], previousLevel);
                }
            }
        } else {
            phaseState->state_0_ = 0;
            isMemberSkipped = 1;
        }
        if (isInParty) {
            GameObject* experienceMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, loadedMemberIndex);
            if (experienceMember) {
                Struct_ov000_0215d63c_2* experienceMemberData = func_02053c6c((unsigned char*)experienceMember);
                if (inline_ov023_021f0a5c(experienceMemberData) >= 99) {
                    unsigned int cappedExperience = battleScene->levelEntries_5770_[loadedMemberIndex].requestedLevelEntry_0_.requiredExperience_0_;
                    if (hasLevelUp) cappedExperience = battleScene->levelEntries_5770_[loadedMemberIndex].reachedLevelEntry_14_.requiredExperience_0_;
                    if (cappedExperience != 0 && cappedExperience <= func_ov023_021eea98((Struct_ov023_021edf54*)experienceMember)) {
                        if (experienceMemberData) experienceMemberData->experience_138_[experienceMemberData->vocation_950_] = cappedExperience;
                        record->experience_4_ = cappedExperience;
                    }
                }
            }
        }
        if (isMemberSkipped) return battleScene->step_eac_;
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 2) {
        if (battleScene->pResultPanel_5588_) {
            CloseAndRedrawTextWindows_ov023_021d8b6c(battleScene->pResultPanel_5588_);
            CloseResultPanel_ov023_021d8af8(battleScene->pResultPanel_5588_);
            battleScene->pResultPanel_5588_ = 0;
            return battleScene->step_eac_;
        }
        battleScene->unknown_30_.Reset();
        if (!isInParty) {
            phaseState->state_0_ = 4;
        } else {
            battleScene->pResultPanel_5588_ = (Struct_ov023_021f03a0_2*)battleScene->unknown_30_.Allocate(0x12c);
            func_ov023_021d8a40(battleScene->pResultPanel_5588_);
            func_ov023_021d8cb4(battleScene->pResultPanel_5588_, battleScene->unknown_3760_);
            Struct_ov023_021f0a5c* recordPhaseState = _ZZ21inline_ov023_021f4c04vE1s;
            unsigned char memberRecordCount = recordPhaseState->memberRecordCount_2788_;
            Struct_ov023_021f03a0_2* resultPanel = battleScene->pResultPanel_5588_;
            resultPanel->pMemberRecords_120_ = recordPhaseState->memberRecords_118_;
            resultPanel->memberRecordCount_11e_ = memberRecordCount;
            SetResultPanelPartyOrder_ov023_021d9988((Struct_ov023_021d9988*)battleScene->pResultPanel_5588_, _ZZ21inline_ov023_021f4c04vE1s->partyOrder_2789_, _ZZ21inline_ov023_021f4c04vE1s->partyOrderCount_278d_);
            phaseState->state_0_++;
        }
    } else if (phaseState->state_0_ == 3) {
        if (battleScene->pResultPanel_5588_->setupState_11b_ == 0xff) phaseState->state_0_++;
    } else if (phaseState->state_0_ == 4) {
        int levelUpMemberIndex = phaseState->memberIndex_18_;
        Struct_ov023_021f0a5c_2* reachedLevelEntry;
        Struct_ov023_021f0a5c_2* displayedGains;
        Struct_ov023_021f0a5c_2* requestedLevelEntry;
        requestedLevelEntry = &battleScene->levelEntries_5770_[levelUpMemberIndex].requestedLevelEntry_0_;
        displayedGains = &battleScene->levelEntries_5770_[levelUpMemberIndex].levelUpGains_28_;
        if (battleScene->pResultPanel_5588_) func_ov023_021d8e4c(battleScene->pResultPanel_5588_, levelUpMemberIndex, requestedLevelEntry, displayedGains);
#if defined(jpn)
        Struct_ov023_021f03a0* var34 = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, levelUpMemberIndex);
        if (var34) {
            reachedLevelEntry = &battleScene->levelEntries_5770_[(unsigned int)levelUpMemberIndex].reachedLevelEntry_14_;
            char* var35 = (char*)(var34 + 1);
            if (reachedLevelEntry->level_4_0_ - requestedLevelEntry->level_4_0_ > 1) {
                sprintf(levelUpText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x16), var35, requestedLevelEntry->level_4_0_, reachedLevelEntry->level_4_0_, var35);
            } else {
                sprintf(levelUpText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0xa), var35, reachedLevelEntry->level_4_0_, var35);
            }
            strcat(levelUpText, addTag);
            StartMessage_0204500c(messageWindow, levelUpText, 1);
            messageWindow->hasTextSound_17e2_ = 0;
            messageWindow->isOpen_868_ = 1;
        }
#else
        if (FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, levelUpMemberIndex)) {
            reachedLevelEntry = &battleScene->levelEntries_5770_[(unsigned int)levelUpMemberIndex].reachedLevelEntry_14_;
            if (reachedLevelEntry->level_4_0_ - requestedLevelEntry->level_4_0_ > 1) {
                sprintf(levelUpText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x16));
                SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, requestedLevelEntry->level_4_0_);
                SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, reachedLevelEntry->level_4_0_);
            } else {
                sprintf(levelUpText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0xa));
                SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, reachedLevelEntry->level_4_0_);
            }
            strcat(levelUpText, addTag);
            InitPartyMemberNoun_020e4bf4(levelUpNoun, levelUpMemberIndex);
            messageWindow->pTargetNoun_10_ = levelUpNoun;
            StartMessage_0204500c(messageWindow, levelUpText, 1, 0xe3);
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
        }
#endif
        if (isInParty) {
            PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x35);
            func_ov017_021ce704(levelUpMemberIndex);
            func_ov017_021cc730(levelUpMemberIndex, 0, 0, 1);
            QueuePartyMemberStatusPacket_ov017_021c9e00(levelUpMemberIndex, 0, 0, 0);
            phaseState->state_0_++;
        } else {
            phaseState->state_0_ += 2;
        }
    } else if (phaseState->state_0_ == 5) {
        if (IsMessageDismissed_ov023_021f4fc8()) {
#if defined(jpn)
            Struct_ov023_021f03a0* var36 = FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, phaseState->memberIndex_18_);
            if (var36) {
                sprintf(attributesText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x26), (char*)(var36 + 1));
                strcat(attributesText, addTag);
                StartMessage_0204500c(messageWindow, attributesText, 1);
                messageWindow->hasTextSound_17e2_ = 0;
                messageWindow->isOpen_868_ = 1;
            }
#else
            int attributesMemberIndex = phaseState->memberIndex_18_;
            if (FindBattleEndMemberRecord_ov023_021f0360(_ZZ21inline_ov023_021f4c04vE1s, attributesMemberIndex)) {
                sprintf(attributesText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x26));
                strcat(attributesText, addTag);
                InitPartyMemberNoun_020e4bf4(attributesNoun, attributesMemberIndex);
                messageWindow->pTargetNoun_10_ = attributesNoun;
                StartMessage_0204500c(messageWindow, attributesText, 1, 0xe3);
                messageWindow->hasTextSound_19b2_ = 0;
                messageWindow->isOpen_998_ = 1;
            }
#endif
            phaseState->state_0_++;
        }
    } else if (phaseState->state_0_ == 6) {
        if (isInParty) {
            int nextPhaseMemberIndex = phaseState->memberIndex_18_;
            Struct_ov023_021f0a5c_2* skillPointGains = &battleScene->levelEntries_5770_[nextPhaseMemberIndex].levelUpGains_28_;
            unsigned short remainingSkillPoints = 0;
            GameObject* skillPointMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, nextPhaseMemberIndex);
            if (skillPointMember) {
                Struct_ov000_0215d63c_2* skillPointMemberData = func_02053c6c((unsigned char*)skillPointMember);
                if (skillPointMemberData) remainingSkillPoints = skillPointMemberData->remainingSkillPoints_564_;
            }
            GetParty_02010828(gameState);
            if (phaseState->learnedSpellCounts_6c_[nextPhaseMemberIndex]) {
                phaseState->nextPhase_e5_ = 10;
            } else if (skillPointGains->skillPoints_4_7_) {
                phaseState->nextPhase_e5_ = 12;
            } else if (remainingSkillPoints && func_ov023_021f5228(nextPhaseMemberIndex)) {
                phaseState->nextPhase_e5_ = 8;
                void* flagManager = func_0205ec34();
                if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119c)) messageWindow->hasNextPageMarker_19ca_ = 0;
            }
        }
        phaseState->state_0_++;
    } else if (phaseState->state_0_ == 7) {
        if (IsJinglePlaying_0209ca2c(gMusicManager_02109bf4)) return battleScene->step_eac_;
        if (IsMessageDismissed_ov023_021f4fc8()) {
            signed char nextPhase = phaseState->nextPhase_e5_;
            ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
            if (nextPhase >= 0) return nextPhase;
        }
        return battleScene->step_eac_;
    }
    return battleScene->step_eac_;
}
