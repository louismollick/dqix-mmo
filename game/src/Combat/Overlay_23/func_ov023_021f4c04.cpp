#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define REGION_LAYOUT(jpnValue, usaValue) jpnValue
#else
#define REGION_LAYOUT(jpnValue, usaValue) usaValue
#endif

struct Struct_ov000_02161e30;
struct MusicManager_02109bf4_4;
struct GlobalFlags_02038598_4;
struct StringList_020727d8;
struct StringList_02072a68_2;
struct Party_02048150;

struct Struct_ov026_021d8ba0 {
    unsigned char unknown_0_[4];
    signed char targetMemberIndex_4_;
    unsigned short itemId_6_;
    unsigned short actionId_8_;
};

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x8];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[0x20];
    signed char unknown_2a_;
};

struct Struct_ov023_021f4c04 {
    char unknown_0_[0x30];
    unsigned char battleMemberCount_30_;
    unsigned char livingMemberCount_31_;
    char unknown_32_[REGION_LAYOUT(0x836, 0x966)];
    int unknown_998_;
};

struct Struct_ov023_021f4c04_2 {
    unsigned int statusFlags_0_;
};

struct Struct_ov023_021f4c04_3 {
    char unknown_0_[0x130];
    Struct_ov023_021f4c04_2* pStatus_130_;
};

struct BattleScene_ov000_02160da0 {
    char unknown_0_[0x30];
    char unknown_30_[REGION_LAYOUT(0x108, 0x11c)];
    char unknown_14c_[REGION_LAYOUT(0xe0, 0x150)];
    Struct_ov000_02161e30* pBattle_29c_;
    Struct_ov000_0217e870_2* unknown_2a0_;
    char unknown_2a4_[0x974];
    char unknown_c18_[0x220];
    unsigned char unknown_e38_;
    unsigned char unknown_e39_;
    char unknown_e3a_[0x5e];
    char skillTable_e98_[0x8];
    char spellTable_ea0_[0x8];
    char unknown_ea8_[0x4];
    int step_eac_;
    char unknown_eb0_[0x4];
    unsigned char unknown_eb4_;
    unsigned char isOpeningMessagePending_eb5_;
    char unknown_eb6_[0x12];
    char unknown_ec8_[REGION_LAYOUT(0x28d8, 0x2898)];
    char unknown_3760_[0xb8];
    char unknown_3818_[0xc4];
    int selectedMemberIndex_38dc_;
    char unknown_38e0_[0x7d0];
    int turnCount_40b0_;
    unsigned char surpriseSide_40b4_;
    char unknown_40b5_[REGION_LAYOUT(0x124f, 0x11b7)];
    char unknown_526c_[REGION_LAYOUT(0x1f0, 0x150)];
    char unknown_53bc_[REGION_LAYOUT(0x1c0, 0xc0)];
    int enemyGroupIndices_547c_[8];
    int enemyCombatantIndices_549c_[8];
    unsigned char aliveEnemyCount_54bc_;
    char unknown_54bd_[0x3];
    signed char unknown_54c0_[8];
    signed char unknown_54c8_;
    char unknown_54c9_[0x9];
    unsigned short unknown_54d2_;
    char unknown_54d4_[0x4];
    unsigned char isBattleUnwinnable_54d8_;
    char unknown_54d9_[0x7];
    unsigned char isCommandInputDone_54e0_;
    unsigned char unknown_54e1_;
    char unknown_54e2_[0x2];
    Struct_ov026_021d8ba0 sentCommand_54e4_;
    char unknown_54ee_[0x2];
    int sentMemberIndex_54f0_;
    int isMemberInputDone_54f4_[4];
    char unknown_5504_[REGION_LAYOUT(0xd0, 0xd4)];
    int actionIndex_55d8_;
    char unknown_55dc_[0x18];
    int flags_55f4_;
    char unknown_55f8_[0x130];
    char unknown_5728_[0x1a6];
    unsigned short aliveTurnCount_58ce_;
    char unknown_58d0_[0x34];
    char resultStringList_5904_[0xc];
    char unknown_5910_[0x40];
    unsigned char fleeResult_5950_;
    char unknown_5951_[0x3];
    char unknown_5954_[0xac];
    char unknown_5a00_[0x23c];
    char unknown_5c3c_[0x1200];
    int unknown_6e3c_;
    int unknown_6e40_;
    char unknown_6e44_[0x8cc];
    signed char unknown_7710_;
    unsigned char isExtraSoundSetLoaded_7711_;
    signed char unknown_7712_;
    char unknown_7713_[0x1];
    short loadTaskId_7714_;
    short unknown_7716_[4];
    short loadTaskId_771e_;
    short loadTaskId_7720_;
    short unknown_7722_;
    short effectObjectIndex_7724_;
    char unknown_7726_[0x9];
    unsigned char unknown_772f_;
    char unknown_7730_[0x4];
    int savedFlags_7734_;
    int unknown_7738_;
    char unknown_773c_[0xc];
    unsigned char hasBattleMemberLeft_7748_;
    unsigned char unknown_7749_;
    unsigned char unknown_774a_;
    char unknown_774b_[0x1];
    char unknown_774c_[0x14];
    char unknown_7760_[0x150];
};

struct Struct_ov023_021ed9f8 {
    void* pPhaseState_0_;
    unsigned int unknown_4_;
    unsigned int initGuard_8_;
};

inline Struct_ov023_021ed9f8& inline_ov023_021f4c04() {
    static Struct_ov023_021ed9f8 s;
    return s;
}

extern MusicManager_02109bf4_4 gMusicManager_02109bf4;
extern const char data_ov023_021fe1d8[];
extern const char data_ov023_021fe1ee[];
#if defined(jpn)
extern const char data_ov023_021fd49e[];
extern "C" void func_02073864(void*, void*, const char*, int, int, int);
extern "C" void StartMessage_0204500c(void*, const char*, int);
#endif

extern "C" Struct_ov023_021f4c04* GetMessageWindow_020421a0();
extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_020d6c00();
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* func_0202ae18(void);
extern "C" void SetPartyWipedOut_0201075c(char* gameState, unsigned char isWipedOut);
extern "C" unsigned char IsPartyWipedOut_02010750(char* gameState);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void func_ov017_021d2400(void);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" void LoadStringList_020728ac(void* stringList, void* allocator, void* scriptData, int scriptSize, int idFilter, int idFilterCount,
                              int skippedStringCount);
extern "C" void func_ov023_021f50fc();
extern "C" int IsMapBossKeptAfterDefeat_ov000_02163c80(void* battleScene, int isBattleMembersOnly);
extern "C" GameObject* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);
extern "C" void func_ov017_021c9b20(int arg0, int arg1);
extern "C" int SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" void DespawnFieldMonster_ov017_021a23b0(void* gameResources, int fieldMonsterId);
extern "C" unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" void ResetBattleCamera_ov000_0216d370(void* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, const char* text, int arg2, int arg3);
#endif
extern "C" void PlayJingle_0209c6d8(void* manager, int jingleIndex);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" void func_ov017_021cbfb8(unsigned short arg0, unsigned char arg1);
extern "C" void StopJingle_0209c7fc(void* manager);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void SetBattleSceneState_ov000_02160d80(void* battleScene, int state);

// USA: UpdatePartyWipeout_ov023_021f4c04
extern "C" ARM void UpdatePartyWipeout_ov023_021f4c04(BattleScene_ov000_02160da0* battleScene) {
    char textBuffer[REGION_LAYOUT(0x50, 0xb4)];
#if !defined(jpn)
    unsigned int fileSize;
    unsigned char partyOrder[4];
#endif

    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021f4c04* messageWindow = GetMessageWindow_020421a0();
    int gameResources = GetResources_0200fb8c((int*)gameState);
    GetZone3D_02012fe4();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    GlobalFlags_02038598_4* globalFlags = (GlobalFlags_02038598_4*)func_020d6c00();
    void* party = GetParty_02010828(gameState);
    void* wireless = func_0202ae18();

    inline_ov023_021f4c04().unknown_4_ += gameState->GetEffectiveDeltaTime();
    int step = battleScene->step_eac_;

    if (step == 0) {
        SetPartyWipedOut_0201075c((char*)gameState, 1);
        for (int i = 0; i < 4; i++) {
            GameObject* member = gameState->GetPartyMemberByIndex(i);
            if (member == NULL) continue;
            if (((Struct_ov023_021f4c04_3*)member)->pStatus_130_->statusFlags_0_ & 1) continue;
            if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i)) continue;
            SetPartyWipedOut_0201075c((char*)gameState, 0);
        }
        if (IsPartyWipedOut_02010750((char*)gameState) != 0 && IsLocalWirelessOn_0202b7d8((int*)wireless) != 0) {
            func_ov017_021d2400();
        }
        StopMusic_0209c678(&gMusicManager_02109bf4, 0x1e);
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x800000);
        ClearGlobalFlags_020466f4(globalFlags, 0x40000);
        inline_ov023_021f4c04().unknown_4_ = 0;
        battleScene->step_eac_ = 1;
    } else if (step == 1) {
        if (inline_ov023_021f4c04().unknown_4_ < 1000) return;
        if (backgroundLoader->GetNumQueuedTasks() > 0) return;
        ((SafeAllocator*)battleScene->unknown_30_)->Reset();
        ResetStringList_020727d8((StringList_020727d8*)battleScene->resultStringList_5904_);
#if defined(jpn)
        func_02073864(battleScene->resultStringList_5904_, battleScene->unknown_30_, data_ov023_021fd49e, 0, 0, 0);
#else
        BackgroundLoader::AddLockGlobal();
        fileSize = 0;
        void* scriptData = ExtractFileFromGP2((const char*)(data_ov023_021fe1d8), (const char*)(data_ov023_021fe1ee), (unsigned int*)(&fileSize));
        if (scriptData != NULL) {
            LoadStringList_020728ac(battleScene->resultStringList_5904_, battleScene->unknown_30_, scriptData, fileSize, 0, 0, 0);
        }
        BackgroundLoader::RemoveLockGlobal();
#endif
        func_ov023_021f50fc();
        int fieldMonsterId = battleScene->unknown_2a0_->fieldMonsterId_8_;
        if (IsMapBossKeptAfterDefeat_ov000_02163c80(battleScene, 1)) {
            GameObject* fieldMonster = FindFieldMonsterById_ov017_021a278c((void*)gameResources, fieldMonsterId);
            if (fieldMonster != NULL) {
                func_ov017_021c9b20((unsigned short)fieldMonsterId, 1);
                SetFieldMonsterState_02076ccc(fieldMonster, 1);
                *(unsigned char*)((char*)fieldMonster + 0x17d) &= ~0x80;
            }
        } else {
            func_ov017_021c9b20((unsigned short)fieldMonsterId, 0);
            DespawnFieldMonster_ov017_021a23b0((void*)gameResources, fieldMonsterId);
        }
#if !defined(jpn)
        unsigned char partyMemberCount = GetPartyOrder_020114ec((char*)gameState, partyOrder);
        unsigned char battleMemberCount = 0;
        unsigned char livingMemberCount = 0;
        for (int i = 0; i < partyMemberCount; i++) {
            GameObject* member = gameState->GetCombatantByIndex(partyOrder[i]);
            if (member == NULL) continue;
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, partyOrder[i])) continue;
            battleMemberCount++;
            if ((((Struct_ov023_021f4c04_3*)member)->pStatus_130_->statusFlags_0_ & 1) == 0) livingMemberCount++;
        }
        messageWindow->battleMemberCount_30_ = battleMemberCount;
        messageWindow->livingMemberCount_31_ = livingMemberCount;
#endif
        ResetBattleCamera_ov000_0216d370(battleScene->unknown_c18_, 0, 0, 1);
#if defined(jpn)
        int var21 = *(int*)((char*)gameState->GetProtagonist() + 0x134);
        sprintf(textBuffer, (const char*)FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x14), var21);
        StartMessage_0204500c(messageWindow, textBuffer, 1);
#else
        gameState->GetProtagonist();
        sprintf(textBuffer, (const char*)FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x14));
        StartMessage_0204500c(messageWindow, textBuffer, 1, 0xe3);
#endif
        messageWindow->unknown_998_ = 1;
        PlayJingle_0209c6d8(&gMusicManager_02109bf4, 0x3a);
        battleScene->step_eac_ = 2;
    } else if (step == 2) {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4() == 0 && *(unsigned char*)((char*)gameState + REGION_LAYOUT(0x54c8, 0x5728)) == 0) {
            if (messageWindow->unknown_998_ != 0) return;
        }
        if (IsInParty_02086ef0((Party_02048150*)party, battleScene->unknown_2a0_->unknown_2a_)) {
            func_ov017_021cbfb8(battleScene->unknown_2a0_->fieldMonsterId_8_, 1);
        }
        *(unsigned char*)((char*)gameState + REGION_LAYOUT(0x54c8, 0x5728)) = 0;
        StopJingle_0209c7fc(&gMusicManager_02109bf4);
        ResetMessageWindow_02043204((char*)messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        SetBattleSceneState_ov000_02160d80(battleScene, 4);
    }
}
