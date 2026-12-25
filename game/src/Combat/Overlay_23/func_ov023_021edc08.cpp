#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "Resource/MonsterDefinition.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov023_021edc08_5 { unsigned int unknown_0_, unknown_4_, unknown_8_; };
struct SkillTable_0200f3a4_8 { int unknown_0_, unknown_4_; };
struct MusicManager_02109bf4_4;
struct Struct_020d6f0c;
struct Struct_020d6d18_2;
struct BattleNumberPopups_0203a54c;
struct EventSyncEntry_020e385c;
struct Struct_ov003_02162f40 {
    char unknown_0_[8]; unsigned short fieldMonsterId_8_; char unknown_a_[2]; int scriptedBattleId_c_;
    char unknown_10_[0x25 - 0x10]; unsigned char isLegacyMapBoss_25_; char unknown_26_[0x678 - 0x26];
    Struct_0206f01c_2 monsterTable_678_;
};
struct Struct_ov023_021edc08_6 {
#if defined(jpn)
    char unknown_0_[0x21c]; Struct_ov003_02162f40* pBattleSetup_2a0_; char unknown_220_[0xb94 - 0x220];
    int battleCamera_c18_[1]; char unknown_b98_[0xe20 - 0xb98]; Struct_020d6f0c* pCombatantSlots_ea4_;
    char unknown_e24_[0x71ec - 0xe24]; char hitsBanner_6ffc_[1];
#else
    char unknown1_0_[0x2a0]; Struct_ov003_02162f40* pBattleSetup_2a0_; char unknown_2a4_[0xc18 - 0x2a4];
    int battleCamera_c18_[1]; char unknown_c1c_[0xea4 - 0xc1c]; Struct_020d6f0c* pCombatantSlots_ea4_;
    char unknown_ea8_[0x6ffc - 0xea8]; char hitsBanner_6ffc_[1];
#endif

};
struct Struct_ov023_021edc08 {
    int state_0_; int loadTaskIds_4_[3]; unsigned char isNothingGained_10_; unsigned char levelEntriesMemberIndex_11_;
    unsigned char hasLevelUp_12_[4]; char unknown_16_[2]; int memberIndex_18_; char learnedSpellIds_1c_[0x20];
    char unknown_3c_[0x6c - 0x3c]; int learnedSpellCounts_6c_; int learnedSpellIndex_70_; char unknown_74_[0xe2 - 0x74];
    unsigned char learnedSkillEntryCount_e2_; char unknown_e3_; signed char dropIndex_e4_; signed char nextPhase_e5_;
    char unknown_e6_[2]; SkillTable_0200f3a4_8 skillTable_e8_; int spellTable_f0_; int experienceAdjustTable_f4_[6];
#if defined(jpn)
    Struct_ov023_021edc08_5 monsterTable_10c_; char memberRecords_118_[0x2380]; unsigned char memberRecordCount_2788_; char unknown_2499_[7];
#else
    Struct_ov023_021edc08_5 monsterTable_10c_; char memberRecords_118_[0x2670]; unsigned char memberRecordCount_2788_; char unknown_2789_[7];
#endif

};
struct Struct_ov023_021edc08_2 { Struct_ov023_021edc08* pPhaseState_0_; int unknown_4_; int unknown_8_; };
struct Struct_02081870 {
#if defined(jpn)
    char unknown_0_[0x10]; void* pTargetNoun_10_; char unknown_14_[0x868 - 0x14]; int isOpen_998_;
#else
    char unknown1_0_[0x10]; void* pTargetNoun_10_; char unknown1_14_[0x998 - 0x14]; int isOpen_998_;
#endif

};
#if defined(jpn)
struct Struct_ov023_021edc08_3 { char unknown_0_[0x240c]; ActiveGrottoClass grotto_240c_; };
#else
struct Struct_ov023_021edc08_3 { char unknown_0_[0x23ec]; ActiveGrottoClass grotto_23ec_; };
#endif

struct Struct_ov023_021edc08_4 { short unknown_0_, unknown_2_; short alternateVersionIds_4_[3]; };
struct Struct_ov023_021fd870 { int effectIds_0_[6]; };
extern "C" Struct_ov023_021edc08_2 _ZZ21inline_ov023_021f4c04vE1s;
extern MusicManager_02109bf4_4 gMusicManager_02109bf4;
extern const Struct_ov023_021fd870 gBattleEndRemovedEffectIds_ov023_021fd870;
#if defined(jpn)
extern const char data_ov023_021fd45c[];
extern "C" void StartMessage_0204500c(Struct_02081870*, const char*, int);
#endif
extern "C" void* func_0202ae18();
extern "C" Struct_02081870* GetMessageWindow_020421a0();
extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void func_ov017_021c9ad4(unsigned short);
extern "C" void DespawnFieldMonster_ov017_021a23b0(GameResources*, int);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
extern "C" void ResetBattleCamera_ov000_0216d370(void*, int, int, int);
extern "C" void* GetEffectManager_02057924();
extern "C" void RemoveEffectResource_02057f00(void*, int);
extern "C" void DestroyCombatantSlotsAllocator_020d6f0c(Struct_020d6f0c*);
extern "C" void func_020d6d18(Struct_020d6d18_2*);
extern "C" void func_ov000_021823a4(char*);
extern "C" BattleNumberPopups_0203a54c* GetBattleNumberPopups_02039e70();
extern "C" void ReleaseBattleNumberPopupSprites_0203a54c(BattleNumberPopups_0203a54c*);
extern "C" void ClearSkillTable_0209a338(SkillTable_0200f3a4_8*);
extern "C" void ClearSpellTable_0209a804(int*);
extern "C" void func_ov023_021f52a0(void*);
extern "C" void ClearMonsterTable_0206efc4(void*);
extern "C" void PushSubOverlay_020a1ef0(int);
extern "C" void func_ov023_021f52f8(void*, void*);
extern "C" int IsLocalWirelessGuest_0202c540(void*);
extern "C" void ClearMessageParams_02046380(Struct_02081870*);
extern "C" Struct_ov023_021edc08_3* GetZone3D_02012fe4();
extern "C" void InitNoun_020e46c4(void*);
extern "C" void* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" Struct_ov023_021edc08_5 func_ov023_021ed804(Struct_ov023_021edc08_5, void*);
extern "C" void func_ov023_021edf38(void*, Struct_ov023_021edc08_5*);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(Struct_02081870*, const char*, int, int);
#endif
extern "C" void PlayJingle_0209c6d8(void*, int);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" EventSyncEntry_020e385c* GetEventSyncTable_020e3808();
extern "C" void RemoveEventSyncEntry_020e3994(EventSyncEntry_020e385c*, int, int);
extern "C" void AddEventSyncEntry_020e392c(EventSyncEntry_020e385c*, int, int);
extern "C" void AddEventSyncPlayer_020e39d4(EventSyncEntry_020e385c*, int, int, int);

static inline SafeAllocator* inline_ov000_02166804(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

// USA: StartBattleEndSequence_ov023_021edc08
extern "C" ARM int StartBattleEndSequence_ov023_021edc08(Struct_ov023_021edc08_6* battleScene) {
#if defined(jpn)
    GameState* var0 = GameState::GetInstance();
#else
    GameState::GetInstance();
#endif

    GameResources* gameResources = GetGameResources();
    void* wireless = func_0202ae18();
    Struct_02081870* messageWindow = GetMessageWindow_020421a0();
    SetGlobalFlags_020466e4(func_020d6c00(), 0x20000);
    func_ov017_021c9ad4(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_);
    DespawnFieldMonster_ov017_021a23b0(gameResources, battleScene->pBattleSetup_2a0_->fieldMonsterId_8_);
    StopMusic_0209c678(&gMusicManager_02109bf4, 0);
    ResetBattleCamera_ov000_0216d370(battleScene->battleCamera_c18_, 0, 0, 1);
    void* effectManager = GetEffectManager_02057924();
    Struct_ov023_021fd870 removedEffectIds = gBattleEndRemovedEffectIds_ov023_021fd870;
    for (int* effectIdEntry = removedEffectIds.effectIds_0_; *effectIdEntry >= 0; ++effectIdEntry) RemoveEffectResource_02057f00(effectManager, *effectIdEntry);
    if (battleScene->pCombatantSlots_ea4_) {
        DestroyCombatantSlotsAllocator_020d6f0c(battleScene->pCombatantSlots_ea4_);
        func_020d6d18((Struct_020d6d18_2*)battleScene->pCombatantSlots_ea4_);
        battleScene->pCombatantSlots_ea4_ = 0;
    }
    func_ov000_021823a4(battleScene->hitsBanner_6ffc_);
    ReleaseBattleNumberPopupSprites_0203a54c(GetBattleNumberPopups_02039e70());
    SafeAllocator* const allocator = inline_ov000_02166804(gameResources, 5);
    allocator->Reset();
    Struct_ov023_021edc08* phaseState = (Struct_ov023_021edc08*)allocator->Allocate(sizeof(Struct_ov023_021edc08));
    _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_ = phaseState;
    phaseState->state_0_ = 0;
    phaseState->loadTaskIds_4_[0] = -1;
    phaseState->loadTaskIds_4_[1] = -1;
    phaseState->loadTaskIds_4_[2] = -1;
    phaseState->isNothingGained_10_ = 0;
    phaseState->memberIndex_18_ = -1;
    phaseState->learnedSpellIndex_70_ = 0;
    phaseState->learnedSkillEntryCount_e2_ = 0;
    phaseState->dropIndex_e4_ = -1;
    phaseState->levelEntriesMemberIndex_11_ = 0;
    for (int i = 0; i < 4; ++i) phaseState->hasLevelUp_12_[i] = 0;
    phaseState->nextPhase_e5_ = -1;
    memset(phaseState->learnedSpellIds_1c_, 0, sizeof(phaseState->learnedSpellIds_1c_));
    memset(&phaseState->learnedSpellCounts_6c_, 0, 4);
    memset(phaseState->memberRecords_118_, 0, sizeof(phaseState->memberRecords_118_));
    phaseState->memberRecordCount_2788_ = 0;
    ClearSkillTable_0209a338(&phaseState->skillTable_e8_);
    ClearSpellTable_0209a804(&phaseState->spellTable_f0_);
    func_ov023_021f52a0(phaseState->experienceAdjustTable_f4_);
    ClearMonsterTable_0206efc4(&phaseState->monsterTable_10c_);
    PushSubOverlay_020a1ef0(1);
    func_ov023_021f52f8(_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_->experienceAdjustTable_f4_, allocator);
    if (IsLocalWirelessGuest_0202c540(wireless) && battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_) {
#if defined(jpn)
        GameObject* var10 = var0->GetPartyMemberByIndex(0);
        DetailedTreasureMapData* var11 = GetZone3D_02012fe4()->grotto_240c_.GetDetailedData();
        char var12[128];
        sprintf(var12, data_ov023_021fd45c, *(const char**)((char*)var10 + 0x134), (char*)var11 + 0x5a);
        StartMessage_0204500c(messageWindow, var12, 1);
#else
        ClearMessageParams_02046380(messageWindow);
        Struct_ov023_021edc08_4* legacyMap = (Struct_ov023_021edc08_4*)&GetZone3D_02012fe4()->grotto_23ec_.GetDetailedData()->regular_;
        Struct_ov023_021edc08_5 noun;
        InitNoun_020e46c4(&noun);
        Struct_ov003_02162f40* battleSetup = battleScene->pBattleSetup_2a0_;
        for (int i = 0; i < 3; ++i) {
            void* monsterData = FindMonsterData_0206f4f0(&battleSetup->monsterTable_678_, legacyMap->alternateVersionIds_4_[i]);
            if (monsterData) {
                const Struct_ov023_021edc08_5& monsterNoun = func_ov023_021ed804(noun, monsterData);
                func_ov023_021edf38(&noun, const_cast<Struct_ov023_021edc08_5*>(&monsterNoun));
                messageWindow->pTargetNoun_10_ = &noun;
                break;
            }
        }
        char text[256];
        sprintf(text, GetGameString((eGameString)(200)));
        StartMessage_0204500c(messageWindow, text, 1, 0xe3);

#endif
        messageWindow->isOpen_998_ = 1;
        PlayJingle_0209c6d8(&gMusicManager_02109bf4, 0x36);
    }
    if (IsNotLocalWirelessGuest_0202c508(wireless) && battleScene->pBattleSetup_2a0_->scriptedBattleId_c_ == 19) {
        EventSyncEntry_020e385c* eventSyncTable = GetEventSyncTable_020e3808();
        RemoveEventSyncEntry_020e3994(eventSyncTable, 1, -1);
        AddEventSyncEntry_020e392c(eventSyncTable, 1, 0x71e8);
        AddEventSyncPlayer_020e39d4(eventSyncTable, 0, 1, 0x71e8);
    }
    return 1;
}
