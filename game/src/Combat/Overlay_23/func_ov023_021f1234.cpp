#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include <GameState/GameState.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif



struct GameResources;
struct Party_02048150;
struct TextWindowManager_0205d6a0;
struct StringList_02072a68_2;
struct Struct_ov002_021682c0;
struct Struct_ov023_021eeaac_2;

struct Struct_ov023_021f1234_4 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif

    int isOpen_998_;
    char unknown_99c_[4];
    int messageState_9a0_;
#if defined(jpn)
    char unknown_874_[0x17df - 0x874];
#else
    char unknown_9a4_[0x19af - 0x9a4];
#endif

    unsigned char unknown_19af_;
#if defined(jpn)
    char unknown_17e0_[0x17e2 - 0x17e0];
#else
    char unknown_19b0_[0x19b2 - 0x19b0];
#endif

    unsigned char hasTextSound_19b2_;
};

struct Struct_ov023_021f1234_5 {
    char unknown_0_[0x18];
    void* pSpriteSet_18_;
    short spriteID_1c_;
#if defined(jpn)
    char unknown_1e_[0x5e4 - 0x1e];
#else
    char unknown1_1e_[0x65c - 0x1e];
#endif

    int cursorIndex_65c_;
};

struct Struct_ov023_021f1234 {
#if defined(jpn)
    char unknown_0_[0x53];
#else
    char unknown1_0_[0x67];
#endif

    unsigned char memberIndex_67_;
};

struct Struct_ov023_021f1234_2 {
    int state_0_;
    char unknown_4_[0x18 - 4];
    int memberIndex_18_;
    char unknown_1c_[0x74 - 0x1c];
    unsigned short learnedSkillEntryIds_74_[55];
    unsigned char learnedSkillEntryCount_e2_;
    unsigned char learnedSkillEntryIndex_e3_;
    char unknown_e4_[0xe8 - 0xe4];
    char skillTable_e8_[8];
};

struct Struct_ov023_021f1234_3 {
    char unknown_0_[0x30];
    SafeAllocator workAllocator_30_;
#if defined(jpn)
    char unknown_44_[0xe28 - 0x44];
#else
    char unknown1_44_[0xeac - 0x44];
#endif

    int step_eac_;
#if defined(jpn)
    char unknown_e2c_[0x371c - 0xe2c];
#else
    char unknown_eb0_[0x3760 - 0xeb0];
#endif

#if defined(jpn)
    char battleUI_3760_[0x52e4 - 0x371c];
#else
    char battleUI_3760_[0x5228 - 0x3760];
#endif

    SafeAllocator phaseAllocator_5228_;
#if defined(jpn)
    char unknown_52f8_[0x5768 - 0x52f8];
#else
    char unknown_523c_[0x5574 - 0x523c];
#endif

    Struct_ov023_021f1234_5* pAllocationWindows_5574_;
    Struct_ov023_021f1234* pSkillEntriesPanel_5578_;
#if defined(jpn)
    char unknown_5770_[0x5774 - 0x5770];
#else
    char unknown_557c_[0x5584 - 0x557c];
#endif

    unsigned char unknown_5584_;
    char unknown_5585_[3];
    void* pResultPanel_5588_;
#if defined(jpn)
    char unknown_577c_[0x5af4 - 0x577c];
#else
    char unknown_558c_[0x5904 - 0x558c];
#endif

    char resultStringList_5904_[4];
};

extern "C" Struct_ov023_021f1234_2* _ZZ21inline_ov023_021f4c04vE1s;
extern char gSoundEffectManager_02108760[];

extern "C" Struct_ov023_021f1234_4* GetMessageWindow_020421a0();
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" void CloseAndRedrawTextWindows_ov023_021d8b6c(void* panel);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void ResetMessageWindow_02043204(char* window);
void SetMainBrightness(GameResources* resources, int brightness, int duration);
int IsMainBrightnessTransitionActive(GameResources* resources);
extern "C" void ClearItemTable_020de868(void* itemTable);
extern "C" void CreateSkillEntriesPanelAllocators_ov013_02186e74(Struct_ov002_021682c0* panel, SafeAllocator* allocator);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);
extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2* phaseState);

extern "C" {
void* func_0205ec34();
void func_ov023_021f1818(void* arg0, int arg1);
void CloseResultPanel_ov023_021d8af8(void* resultPanel);
void InitSkillPointAllocationWindows_ov013_02184360(Struct_ov023_021f1234_5* allocationWindows, void* battleUI);
void CreateSkillPointAllocationWindowsAllocators_ov013_02184cf0(Struct_ov023_021f1234_5* allocationWindows, SafeAllocator* allocator);
#if !defined(jpn)
void StartMessage_0204500c(Struct_ov023_021f1234_4* window, const char* text, int arg2, int arg3);
#endif
#if defined(jpn)
void StartMessage_0204500c(Struct_ov023_021f1234_4*,const char*,int);
#endif
int IsMessageDismissed_ov023_021f4fc8();
void InitSkillEntriesPanel_ov013_02186eec(Struct_ov023_021f1234* panel, int isSubScreen);
void SetSkillPointAllocationMember_ov013_02184b4c(Struct_ov023_021f1234_5* allocationWindows, void* member);
int LoadSkillEntriesPanel_ov013_021870f0(Struct_ov023_021f1234* panel);
unsigned char UpdateSkillPointAllocationWindows_ov013_021847c4(void* allocationWindows, int ticks);
void SetSkillEntriesPanelSkill_ov013_0218782c(Struct_ov023_021f1234* panel, int memberIndex, int skillRow);
void DestroySkillEntriesPanel_ov013_02186fa0(Struct_ov023_021f1234* panel);
void ApplySkillPointAllocation_ov013_02184c8c(Struct_ov023_021f1234_5* allocationWindows, void* member);
unsigned char LearnNewSkillEntries_0209a678(char* skillTable, void* partyMember, unsigned short* outLearnedSkillEntryIds);
void CalculatePartyMemberStats_02083e28(unsigned char* memberData, int outStats);
void func_ov017_021cc730(int arg0, int arg1, int arg2, int arg3);
void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int memberIndex);
void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
void QueueLearnedSkillEntriesPacket_ov017_021cd0d8(int memberIndex, unsigned short* learnedSkillEntryIds, int learnedSkillEntryCount);
}

// USA: UpdateBattleEndSkillPointAllocationPhase_ov023_021f1234
extern "C" ARM int UpdateBattleEndSkillPointAllocationPhase_ov023_021f1234(Struct_ov023_021f1234_3* battleScene)
{
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021f1234_2* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* flagManager = func_0205ec34();
    Struct_ov023_021f1234_4* messageWindow = GetMessageWindow_020421a0();
    int memberIndex = phaseState->memberIndex_18_;
    int isInParty = IsInParty_02086ef0((Party_02048150*)GetParty_02010828(gameState), memberIndex);
    if (battleScene->pAllocationWindows_5574_ == NULL)
    {
        if (battleScene->pResultPanel_5588_ != NULL)
        {
            func_ov023_021f1818(battleScene->battleUI_3760_, 1);
            CloseAndRedrawTextWindows_ov023_021d8b6c(battleScene->pResultPanel_5588_);
            CloseResultPanel_ov023_021d8af8(battleScene->pResultPanel_5588_);
            battleScene->pResultPanel_5588_ = NULL;
        }
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&battleScene->battleUI_3760_[0x188], 1);
        battleScene->workAllocator_30_.Reset();
#if defined(jpn)
        battleScene->pAllocationWindows_5574_ = (Struct_ov023_021f1234_5*)battleScene->workAllocator_30_.Allocate(0x654);
#else
        battleScene->pAllocationWindows_5574_ = (Struct_ov023_021f1234_5*)battleScene->workAllocator_30_.Allocate(0x6cc);
#endif
        InitSkillPointAllocationWindows_ov013_02184360(battleScene->pAllocationWindows_5574_, battleScene->battleUI_3760_);
        CreateSkillPointAllocationWindowsAllocators_ov013_02184cf0(battleScene->pAllocationWindows_5574_, &battleScene->workAllocator_30_);
        Struct_ov023_021f1234_5* allocationWindows = battleScene->pAllocationWindows_5574_;
        allocationWindows->pSpriteSet_18_ = &battleScene->battleUI_3760_[0x11c];
        allocationWindows->spriteID_1c_ = 0;
        battleScene->unknown_5584_ = 0;
    }
    else if (battleScene->pAllocationWindows_5574_ != NULL)
    {
        if (phaseState->state_0_ == 0)
        {
            if (!func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119c))
            {
                SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, 0x119c, 1);
                if (isInParty)
                {
#if defined(jpn)
                    StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x24), 1);
#else
                    StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x24), 1, 0xe3);
#endif

                    messageWindow->hasTextSound_19b2_ = 0;
                    messageWindow->isOpen_998_ = 1;
                }
                phaseState->state_0_ = 100;
            }
            else
            {
                ResetMessageWindow_02043204((char*)messageWindow);
                SetMainBrightness(gameResources, -0x10, 0x10);
                phaseState->state_0_++;
            }
        }
        else if (phaseState->state_0_ == 100)
        {
            if (messageWindow->messageState_9a0_ == 3)
                messageWindow->unknown_19af_ = 0;
            if (IsMessageDismissed_ov023_021f4fc8())
            {
                ResetMessageWindow_02043204((char*)messageWindow);
                SetMainBrightness(gameResources, -0x10, 0x10);
                phaseState->state_0_ = 1;
            }
        }
        else if (phaseState->state_0_ == 1)
        {
            if (!IsMainBrightnessTransitionActive(gameResources))
            {
                phaseState->state_0_++;
                ResetMessageWindow_02043204((char*)messageWindow);
                ClearItemTable_020de868(&battleScene->battleUI_3760_[0xd0]);
                SafeAllocator* allocator = &battleScene->phaseAllocator_5228_;
                allocator->Reset();
#if defined(jpn)
                battleScene->pSkillEntriesPanel_5578_ = (Struct_ov023_021f1234*)allocator->Allocate(0x58);
#else
                battleScene->pSkillEntriesPanel_5578_ = (Struct_ov023_021f1234*)allocator->Allocate(0x6c);
#endif

                InitSkillEntriesPanel_ov013_02186eec(battleScene->pSkillEntriesPanel_5578_, 0);
                CreateSkillEntriesPanelAllocators_ov013_02186e74((Struct_ov002_021682c0*)battleScene->pSkillEntriesPanel_5578_, allocator);
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
                if (partyMember != NULL)
                {
                    SetSkillPointAllocationMember_ov013_02184b4c(battleScene->pAllocationWindows_5574_, partyMember);
                    battleScene->pSkillEntriesPanel_5578_->memberIndex_67_ = partyMember->obj3D_.unknown_4_;
                }
            }
        }
        else if (phaseState->state_0_ == 2)
        {
            if (LoadSkillEntriesPanel_ov013_021870f0(battleScene->pSkillEntriesPanel_5578_))
                phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 3)
        {
            SetMainBrightness(gameResources, 0, 0x10);
            phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 4)
        {
            if (!IsMainBrightnessTransitionActive(gameResources))
            {
                LoadSoundEffectSet_0205ea20(gSoundEffectManager_02108760, 100);
                phaseState->state_0_++;
            }
        }
        else if (phaseState->state_0_ == 5)
        {
            GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (UpdateSkillPointAllocationWindows_ov013_021847c4(battleScene->pAllocationWindows_5574_, gameState->GetTickCount()) == 6)
            {
                if (loader->GetNumQueuedTasks() > 0)
                    return battleScene->step_eac_;
                phaseState->state_0_++;
                return battleScene->step_eac_;
            }
            int skillRow = battleScene->pAllocationWindows_5574_->cursorIndex_65c_;
            if (partyMember != NULL)
                SetSkillEntriesPanelSkill_ov013_0218782c(battleScene->pSkillEntriesPanel_5578_, (signed char)partyMember->obj3D_.unknown_4_, (unsigned char)skillRow);
        }
        else if (phaseState->state_0_ == 6)
        {
            SetMainBrightness(gameResources, -0x10, 0);
            phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 7)
        {
            if (!IsMainBrightnessTransitionActive(gameResources))
                phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 8)
        {
            DestroySkillEntriesPanel_ov013_02186fa0(battleScene->pSkillEntriesPanel_5578_);
            battleScene->pSkillEntriesPanel_5578_ = NULL;
            phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 9)
        {
            SetMainBrightness(gameResources, 0, 0x10);
            phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 10)
        {
            if (!IsMainBrightnessTransitionActive(gameResources))
            {
                LoadSoundEffectSet_0205ea20(gSoundEffectManager_02108760, 0x65);
                GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
                if (partyMember != NULL)
                {
                    ApplySkillPointAllocation_ov013_02184c8c(battleScene->pAllocationWindows_5574_, partyMember);
                    phaseState->learnedSkillEntryCount_e2_ = LearnNewSkillEntries_0209a678(phaseState->skillTable_e8_, partyMember, phaseState->learnedSkillEntryIds_74_);
                    CalculatePartyMemberStats_02083e28(func_02053c6c((unsigned char*)partyMember), 0);
                }
                func_ov017_021cc730(memberIndex, 0, 0, 1);
                QueuePartyMemberSkillPointsPackets_ov017_021ccc34(memberIndex);
                QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 0, 0, 0);
                if (phaseState->learnedSkillEntryCount_e2_ != 0)
                {
                    battleScene->pAllocationWindows_5574_ = NULL;
                    ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
                    phaseState->learnedSkillEntryIndex_e3_ = 0;
                    QueueLearnedSkillEntriesPacket_ov017_021cd0d8(memberIndex, phaseState->learnedSkillEntryIds_74_, phaseState->learnedSkillEntryCount_e2_);
                    return 9;
                }
                phaseState->state_0_++;
            }
        }
        else if (phaseState->state_0_ == 11)
        {
            FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
            ClearLoadedFontSets_02094b40(fontLoader);
            RequestFontLoad_02094b34(fontLoader, 0x65, 500, 0, 0);
            phaseState->state_0_++;
        }
        else if (phaseState->state_0_ == 12)
        {
            if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()))
            {
                battleScene->pAllocationWindows_5574_ = NULL;
                ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
                return 7;
            }
        }
    }
    return battleScene->step_eac_;
}
