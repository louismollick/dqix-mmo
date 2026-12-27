#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#include "Combat/Main/BattleList.h"
#include "Util/Random.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"
#include "Resource/StringList.h"







struct Struct_ov026_021d8ba0_4;
struct BattleScene_ov000_02160da0;
struct Struct_ov000_02161e30;
struct Struct_ov000_0217e870_2;
struct Struct_ov026_021d8ba0_5;
struct Struct_ov023_021f4c04;
struct Struct_ov026_021d8ba0_6;
struct Struct_ov026_021d8ba0_7;
struct Struct_ov026_021d8ba0_8;
struct Struct_ov026_021d8ba0_9;
struct BattleSetup_020a36a8;
struct SkillTable_0200f3a4_8;
struct SkillTable_0209a470;
struct SpellTable_02086f24_6;
struct Struct_02013fb4;
struct Struct_0204671c;
struct Struct_020d6ec8;
struct BattleScene_ov000_02163a7c;
struct Struct_02010088;
struct Struct_ov026_021d8ba0_10;
struct Struct_0203c108_3;
struct Struct_02053dc0;
struct Struct_02010604;
struct TextureVRAMArea_02015ef4_5;
struct EventSyncEntry_020e385c;
struct Struct_02046574_2;
struct GlobalFlags_02012de8;
struct GlobalFlags_02038598_4;
struct LocalWireless_0202b2f0;
struct Struct_02053dd0;

struct Struct_ov026_021d8ba0 {
    unsigned char unknown_0_[4];
    signed char targetMemberIndex_4_;
    unsigned short itemId_6_;
    unsigned short actionId_8_;
};

struct Struct_ov026_021de6dc { int unknown_0_[3]; };
struct Struct_ov026_021d8ba0_2 { int x_0_, z_4_; };
struct Struct_020e6e88 { char unknown_0_[0x80]; };
struct Struct_ov026_021d8ba0_3 {
    char unknown_0_[8][3];
    int loadTaskId_18_;
    const char* unknown_1c_[8];
};

inline Struct_ov026_021d8ba0_3& inline_ov026_021d8ba0_2() {
    static Struct_ov026_021d8ba0_3 s = {
        {"f4", "f3", "f1", "f2", "b4", "b1", "b2", "b3"},
        -1,
        {s.unknown_0_[2], s.unknown_0_[3], s.unknown_0_[1], s.unknown_0_[0], s.unknown_0_[5], s.unknown_0_[6], s.unknown_0_[7], s.unknown_0_[4]},
    };
    return s;
}

struct Struct_ov000_0215440c_6 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char unknown_1_4_ : 2;
    unsigned char unknown_1_6_ : 2;
    unsigned char unknown_2_[4];
    unsigned char unknown_6_[8];
    unsigned char unknown_e_0_ : 4;
    unsigned char unknown_e_4_ : 4;
    unsigned char unknown_f_[9];
};

extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" Struct_ov026_021d8ba0_6* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4*, int);
extern "C" Struct_ov023_021f4c04* GetMessageWindow_020421a0();
extern "C" void* func_0202ae24();
extern "C" void* func_020d6c00();
extern "C" unsigned char* GetJoinLock_020e3580();
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" void SetBattleSceneState_ov000_02160d80(void*, int);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void*, int);
extern "C" void ClearBattleSceneFlags_ov000_02160fbc(void*, int);
extern "C" int func_ov000_02160fd4(void*, int);
extern "C" void func_ov000_0218173c(void*);
extern "C" int func_02012060(void*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsProtagonistBattleOwner_020a36a8(BattleSetup_020a36a8*);
extern "C" void func_ov000_0215e8e8(void*);
extern "C" void ClearSkillTable_0209a338(SkillTable_0200f3a4_8*);
extern "C" void BuildSkillTable_0209a470(SkillTable_0209a470*, SafeAllocator*, Struct_02013fb4*, int);
extern "C" void ClearSpellTable_0209a804(int*);
extern "C" void BuildSpellTable_0209a8b4(SpellTable_02086f24_6*, SafeAllocator*, Struct_02013fb4*, int);
extern "C" void UnloadExtraSoundSet_0205eb80(void*);
extern "C" int GetGlobalFlags_0204671c(Struct_0204671c*);
extern "C" void func_ov000_02180b3c(void*);
extern "C" Struct_ov026_021d8ba0_8* func_ov000_0216f208(void*);
extern "C" void func_ov000_0216118c(void*, int);
extern "C" void RestoreBattleZoneModelVisibility_ov000_02163710(void*, int);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char*);
extern "C" Struct_020d6ec8* GetCombatantSlots_ov000_02163524(void*);
extern "C" void func_020d6f44(Struct_020d6ec8*);
extern "C" void ShowCombatantStatusEffects_020d738c(void*);
extern "C" void SetCombatantsOpaque_ov000_02163a7c(BattleScene_ov000_02163a7c*);
extern "C" int GetCombatantCell_020493a4(unsigned char*);
extern "C" void SetCombatantCell_02049390(unsigned char*, unsigned char);
extern "C" void SetCombatantCellPosition_02049bd4(unsigned char*, int*);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void ClearBattleUISpriteText_ov000_02174dc0(void*);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" char* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int func_ov026_021dd3c4(Struct_ov026_021d8ba0_10*);
extern "C" void SetSpriteText_0203c108(Struct_0203c108_3*, char*);
extern "C" void SetListedEnemyCount_ov000_021744f4(int, void*);
extern "C" void func_ov000_02176054(void*);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" void* GetBattleCommand_02053dc0(Struct_02053dc0*);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void func_ov000_02181364(void*);
extern "C" void func_ov000_021816e8(void*, int);
extern "C" void func_ov000_02181694(void*, int);
extern "C" void func_ov000_0217f5d0(void*);
extern "C" void SendBattleCommandsRequest_ov017_021ca174(unsigned short);
extern "C" EventSyncEntry_020e385c* GetEventSyncTable_020e3808();
extern "C" int func_020e3ad0(EventSyncEntry_020e385c*, int, int);
extern "C" unsigned char* FindEventSyncEntry_020e385c(EventSyncEntry_020e385c*, int, int);
extern "C" void RemoveEventSyncEntry_020e3994(EventSyncEntry_020e385c*, int, int);
void SetBrightness(GameResources*, int, int);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" void RefreshChangedPartyMemberPanels_ov000_02174514(void*);
extern "C" void ClearRage_02088e64(unsigned char*);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" int func_02046708(GlobalFlags_02012de8*, unsigned int);
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" int func_020e37e8(unsigned char*);
extern "C" void func_020e3798(unsigned char*);
extern "C" void func_020e36f0(unsigned char*);
extern "C" int IsAnyPartyMemberCommandPending_ov000_0217fb98(void*);
extern "C" void func_ov000_02162c90(char*, int, int);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0*, int);
extern "C" int func_ov000_02168720(char*);
extern "C" void CollapsePartyMemberPanels_ov000_021813d4(void*);
extern "C" void LoadExtraSoundSet_0205eb54(void*, int, int);
extern "C" void PlayExtraSoundEffect_0205eb90(void*, int, int);
extern "C" void func_ov017_021cefe0(unsigned short, unsigned char, unsigned char);
extern "C" void func_ov017_021cf650(unsigned short, int, int);
extern "C" int AreAllOutgoingPacketsSent_0205e488(void*);
extern "C" void func_02053dd0(Struct_02053dd0*);
extern "C" void func_ov000_021637c8(void*);

extern "C" {
int* func_0202ae18();
void func_ov026_021d8aac( BattleScene_ov000_02160da0*, int arg1, int arg2);
void func_ov000_02181608(void*);
void ResetBattleCommandWindows_ov000_0218048c(void*);
void UpdateAllCombatantStatusDisplays_ov000_02162cbc( BattleScene_ov000_02160da0*);
void SetObjectsVisibleBySelector_ov000_021626a0( BattleScene_ov000_02160da0*, int, int);
void ResetAllCombatantMovement_ov000_021629ec( BattleScene_ov000_02160da0*);
int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov000_02161e30*, short*, int, int);
int CollectAllEnemyCombatantIndices_ov000_0215ec1c(Struct_ov000_02161e30*, short*, int, int);
int CollectEnemyCombatantIndices_ov000_0215eb1c(Struct_ov000_02161e30*, short*, int, int);
Struct_ov026_021d8ba0_2 GetCellPosition_ov000_0216f74c(int* cell);
void CloseMessageWindow_02043124(Struct_ov023_021f4c04*);
void TurnEnemiesTowardCamera_ov026_021daec8(Struct_ov000_02161e30*, void*, int);
void func_ov000_02174614(void*, int);
void ExpandInflectionTags_020e4864(void*, char*, int, int, int, int);
void __clear(void*, int);
void func_02046608(Struct_ov023_021f4c04*, int, char*, char*, int, int, int);
void ClearPanelCommand_ov000_0217f518(Struct_ov026_021d8ba0_6*);
void GetPartyMemberCommand_ov000_02162c14( BattleScene_ov000_02160da0*, int, void*);
void RestartPartyCommandInput_ov000_0217fa60(void*);
void ExpandSelectedMemberPanel_ov000_02175258(void*);
void ResetToPartyCommandMenu_ov000_02174c14(void*);
void ShowIncapacitatedPanelStatusText_ov000_021814bc(void*);
void FillPartyMemberPanel_ov026_021dc8fc( BattleScene_ov000_02160da0*, Struct_ov000_02161e30*, Struct_ov000_0217e870_2*, void*, void*, void*, int);
void* memset(void*, int, unsigned int);
void func_ov000_0217fcc4(void*, int);
int IsLocalWirelessGuest_0202c540(int*);
void func_ov017_021c6814(unsigned short, unsigned short, Struct_ov026_021d8ba0*, unsigned char, int, int);
int func_ov026_021ddd84(GameResources*, BattleScene_ov000_02160da0*, Struct_ov000_02161e30*, Struct_ov000_0217e870_2*, void*, void*, int);
void SendPartyTacticsAndPositions_ov017_021c847c();
void GetBattleString_020dd0b0(int, void*);
void StartMessage_0204500c(Struct_ov023_021f4c04*, void*, int, int);
int func_ov026_021d8a40();
void AddPendingMembersToBattle_ov026_021dce34(int, BattleScene_ov000_02160da0*, Struct_ov000_02161e30*, Struct_ov000_0217e870_2*, void*, void*, void*, void*, void*, void*, void*, void*);
void StartBattleOpeningMessage_ov026_021dd8a8(Struct_ov000_02161e30*, Struct_ov000_0217e870_2*);
void func_ov000_0217fbf4(void*, int);
void ClearMessageParams_02046380(Struct_ov023_021f4c04*);
void InitEnemyNoun_020e4ce8(void*, char*, int);
void func_ov000_0216258c( BattleScene_ov000_02160da0*);
void func_ov026_021db3d8( BattleScene_ov000_02160da0*);
int IsNotLocalWirelessGuest_0202c508(int*);
void func_ov000_02175be4(void*);
void UpdateCoOpDeGraceIntro_ov026_021db5a4( BattleScene_ov000_02160da0*);
void EndCoOpDeGraceIntro_ov026_021dbba8( BattleScene_ov000_02160da0*);
void func_ov000_0217457c(void*, int);
unsigned char ResolveFleeAttempt_ov026_021dd3dc(Struct_ov000_02161e30*, Struct_ov000_0217e870_2*, void*);
void* GetBattleCamera_ov000_02160f14( BattleScene_ov000_02160da0*);
void SendCombatantCells_ov017_021c894c(unsigned short);
void SendCombatantCellPositions_ov017_021c8758(unsigned short);
void SendPartyGold_ov017_021c8654();
void* GetEffectManager_02057924();
void RemoveEffectResource_02057f00(void*, int);
void func_ov000_02168144( BattleScene_ov000_02160da0*);
void func_ov000_0215d588(Struct_ov000_02161e30*);
void QueueTurnProcessingLoad_ov000_02160da0( BattleScene_ov000_02160da0*);
void LoadPartyLineupScene_ov026_021dc440(SafeAllocator*, BattleScene_ov000_02160da0*, Struct_ov000_02161e30*, Struct_ov000_0217e870_2*, int);
int UpdatePartyLineupScene_ov026_021dc040(SafeAllocator*, BattleScene_ov000_02160da0*, Struct_ov000_02161e30*, Struct_ov000_0217e870_2*);
void func_ov000_02163894( BattleScene_ov000_02160da0*);
void UpdateDelayedStartAnimations_ov000_02163928( BattleScene_ov000_02160da0*);
}

extern char data_ov026_021dedbc[];
extern char data_ov026_021dedd4[];
extern char gSoundEffectManager_02108760;
extern Struct_ov026_021de6dc data_ov026_021de6dc;
extern Struct_020e6e88 data_ov026_021de6f8;
extern Struct_020e6e88 data_ov026_021de778;
extern char data_ov026_021dedec[];

#define POWCNT (*(volatile unsigned short*)0x04000304)

static inline int inline_ov017_021c9d2c(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

struct Struct_ov026_021d8ba0_6 {
    char unknown_0_[0x10];
    signed char unknown_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[3];
    signed char commandType_1c_;
};

struct Struct_ov026_021d8ba0_7 {
    char unknown_0_[0x14];
    char* unknown_14_;
};

struct Struct_ov026_021d8ba0_8 {
    char unknown_0_[0xc];
    int unknown_c_;
};

struct Struct_ov026_021d8ba0_9 {
    char unknown_0_[0xc];
    int scriptedBattleId_c_;
};

struct Struct_ov023_021f4c04 {
    char unknown_0_[0x20];
    char* unknown_20_;
    char unknown_24_[0x38];
    char* pTextBuffer_5c_;
    char unknown_60_[0x938];
    int unknown_998_;
    char unknown_99c_[0x1013];
    unsigned char unknown_19af_;
    char unknown_19b0_[0xa];
    unsigned char hasChoiceList_19ba_;
    char unknown_19bb_[0xf];
    unsigned char unknown_19ca_;
};

struct Struct_ov026_021d8ba0_5 {
    char unknown_0_[0xf78];
    unsigned char unknown_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x8];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[0x2];
    int scriptedBattleId_c_;
    char unknown_10_[0x15];
    unsigned char isLegacyMapBoss_25_;
    char unknown_26_[0x4];
    unsigned char unknown_2a_;
    char unknown_2b_[0x1];
    int unknown_2c_;
    int unknown_30_;
    unsigned char battleMemberMask_34_;
};

struct Struct_ov000_02161e30 {
    Random unknown_0_;
    char unknown_20_[0x8190];
    Struct_ov000_0215440c_6 unknown_81b0_[4];
    char unknown_8210_[0xc04];
    unsigned char unknown_8e14_;
    char unknown_8e15_[0x3];
    Struct_ov026_021d8ba0_9* pBattleSetup_8e18_;
    char unknown_8e1c_[0x4];
    int turnCount_8e20_;
    char unknown_8e24_[0x23];
    unsigned char pendingJoinCount_8e47_;
    char unknown_8e48_[0x1];
    unsigned char surpriseSide_8e49_;
};

struct BattleScene_ov000_02160da0 {
    char unknown_0_[0x30];
    char unknown_30_[0x11c];
    char unknown_14c_[0x150];
    Struct_ov000_02161e30* pBattle_29c_;
    Struct_ov000_0217e870_2* unknown_2a0_;
    char unknown_2a4_[0x974];
    char unknown_c18_[0x220];
    unsigned char unknown_e38_;
    unsigned char unknown_e39_;
    char unknown_e3a_[0x5e];
    char skillTable_e98_[0x8];
    char spellTable_ea0_[0x8];
    int state_ea8_;
    int step_eac_;
    char unknown_eb0_[0x4];
    unsigned char unknown_eb4_;
    unsigned char isOpeningMessagePending_eb5_;
    char unknown_eb6_[0x12];
    char unknown_ec8_[0x2898];
    char unknown_3760_[0xb8];
    Struct_0201099c_3 unknown_3818_;
    char unknown_3820_[0xbc];
    int selectedMemberIndex_38dc_;
    char unknown_38e0_[0x7d0];
    int turnCount_40b0_;
    unsigned char surpriseSide_40b4_;
    char unknown_40b5_[0x11b7];
    char unknown_526c_[0x150];
    char unknown_53bc_[0xc0];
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
    char unknown_5504_[0xd4];
    int actionIndex_55d8_;
    char unknown_55dc_[0x18];
    int flags_55f4_;
    char unknown_55f8_[0x130];
    char unknown_5728_[0x1a6];
    unsigned short aliveTurnCount_58ce_;
    char unknown_58d0_[0x40];
    char unknown_5910_[0x40];
    unsigned char fleeResult_5950_;
    char unknown_5951_[0x3];
    char unknown_5954_[0xac];
    char unknown_5a00_[0x23c];
    char unknown_5c3c_[0x1200];
    unsigned int unknown_6e3c_;
    unsigned int unknown_6e40_;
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
    Struct_0201099c_3* inline_ov026_021d8ba0() { return &unknown_3818_; }
};

// Each console checkpoints its own copy. A fresh command menu always restores control.
unsigned int suspendedHeroes;
// Ownership can outlast the skipped turn. Reset at InitBattleScene.
bool continuedLegacyBattle;
extern void* PartyBattleScene(int subOverlay);
extern "C" void* GetBattleJoinTable_0207d78c();
extern "C" unsigned char* FindBattleJoinRecord_0207d9bc(void*, unsigned short);

static unsigned char* hostRecord(unsigned short id) {
    return FindBattleJoinRecord_0207d9bc(GetBattleJoinTable_0207d78c(), id);
}

// func_ov004_0216f990 numbers 13 legacy bosses in each of three forms.
// The setup flag separates them from unrelated scripted encounters.
static bool legacyBoss(const Struct_ov000_0217e870_2* setup) {
    return setup->isLegacyMapBoss_25_ && setup->scriptedBattleId_c_ >= 46
        && setup->scriptedBattleId_c_ < 46 + 3 * 13;
}

extern bool CanDeferSkillPoints(void* scene);
extern bool PartyRevivalMessage();
extern "C" int* _ZZ21inline_ov023_021f4c04vE1s;

static bool battleRecap(BattleScene_ov000_02160da0* scene, unsigned int slot, bool starting) {
    if (!scene) return slot && PartyRevivalMessage();
    if (scene->state_ea8_ != 9 && scene->state_ea8_ != 10) return false;
    auto* setup = scene->unknown_2a0_;
    if (slot >= 4 || !(setup->battleMemberMask_34_ & (1u << slot))) return false;
    int step = scene->step_eac_;
    if (!slot && (starting || step == 4)) {
        if (scene->state_ea8_ != 9 || !legacyBoss(setup) || !(setup->battleMemberMask_34_ & 14)) return false;
        if (step != 3 && step != 4) return false;
        if (!_ZZ21inline_ov023_021f4c04vE1s) return false;
        int phase = *_ZZ21inline_ov023_021f4c04vE1s;
        if (step == 3) return phase == 1; // Victory message, before the host dismisses it.
        // UpdateBattleEndLegacyMapBossPhase reads the host's answer in phase 6.
        // Only the confirmed Yes, level-up and final text wait for dismissal.
        return phase == 7 || phase == 9 || phase == 11;
    }
    if (setup->scriptedBattleId_c_ >= 0 && !legacyBoss(setup)) return false;
    if (scene->state_ea8_ == 10) return slot && step == 2; // Guest wipeout notice
    // Result, XP, level, learned skills and spells, gold, skill points
    // and drops. Never a quest or donation prompt.
    if (step == 8) return CanDeferSkillPoints(scene);
    return step == 3 || step == 6 || step == 7 || (step >= 9 && step <= 13);
}

// A player may disappear after submitting the winning command. The Visit
// checkpoints this flag separately from any action or ownership transfer.
extern "C" bool party_recap(bool advance) {
    unsigned int slot = GameState::GetInstance()->protagonistObjectIndex_;
    if (slot >= 4 || (suspendedHeroes & (1u << slot))) return false;
    auto* scene = (BattleScene_ov000_02160da0*)PartyBattleScene(1);
    if (!battleRecap(scene, slot, true)) return false;
    if (advance) {
        suspendedHeroes |= 1u << slot;
        if (!slot) {
            continuedLegacyBattle = true;
            // The answered prompt keeps this flag until the next message.
            // Let IsMessageDismissed advance without changing the saved choice.
            if (scene->step_eac_ == 4) GetMessageWindow_020421a0()->hasChoiceList_19ba_ = 0;
        }
    }
    return true;
}

bool SuspendedBattleRecap() {
    if (!suspendedHeroes) return false;
    unsigned int slot = GameState::GetInstance()->protagonistObjectIndex_;
    // A guest can leave an ordinary fight while the host reads the recap.
    // The legacy boss still needs both consoles to process map rewards.
    if (!slot && !continuedLegacyBattle) return false;
    if (slot >= 4 || !(suspendedHeroes & (1u << slot))) return false;
    return battleRecap((BattleScene_ov000_02160da0*)PartyBattleScene(1), slot, false);
}

extern "C" BattleScene_ov000_02160da0* BattleCommandScene() {
    auto* scene = (BattleScene_ov000_02160da0*)PartyBattleScene(3);
    if (!scene || suspendedHeroes || scene->state_ea8_ != 7 || scene->step_eac_ != 4 ||
        scene->pBattle_29c_->pendingJoinCount_8e47_) return nullptr;
    if (GetMessageWindow_020421a0()->unknown_998_ || scene->isOpeningMessagePending_eb5_ ||
        scene->unknown_7712_ || scene->unknown_7749_ || (scene->unknown_54d2_ & 0x200)) return 0;
    return scene;
}

// All consoles must agree on the turn, encounter, owner and missing commands.
// Stay out of story fights, parties with companions, joins, special menus and flight.
extern "C" unsigned long long party_pending(unsigned int players) {
    auto* scene = BattleCommandScene();
    if (!scene) return 0;
    auto* setup = scene->unknown_2a0_;
    auto* battle = scene->pBattle_29c_;
    if (setup->battleMemberMask_34_ != players) return 0;
    bool legacy = legacyBoss(setup) && (players & 1) && (players & 14);
    if (setup->scriptedBattleId_c_ >= 0 && !legacy) return 0;
    unsigned int pending = 0;
    for (int i = 0; i < 4; i++) {
        if (!(players & (1 << i))) continue;
        auto* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)scene->unknown_3760_, i);
        if (!panel || panel->commandType_1c_ == 6) return 0;
        if (!scene->isMemberInputDone_54f4_[i]) pending |= 1 << i;
    }
    unsigned int owner = setup->unknown_2a_;
    if (!pending || owner >= 4 || !(players & (1 << owner))) return 0;
    unsigned int id = setup->fieldMonsterId_8_;
    if (GameState::GetInstance()->protagonistObjectIndex_ == 0) {
        auto* record = hostRecord(id);
        if (!record || record[4] != owner) return 0;
    }
    return ((unsigned long long)(legacy ? setup->scriptedBattleId_c_ : 0) << 56) | ((unsigned long long)battle->turnCount_8e20_ << 24)
        | (id << 8) | (owner << 4) | pending;
}

// Called between frames after Party checked the entire group. The usual owner
// departure also removes the Hero and cancels everyone's submitted commands.
extern "C" void party_suspend(unsigned int pending, unsigned int owner) {
    auto* scene = (BattleScene_ov000_02160da0*)PartyBattleScene(3);
    auto* setup = scene->unknown_2a0_;
    suspendedHeroes = pending;
    if (legacyBoss(setup)) continuedLegacyBattle = true;
    func_ov000_0217fcc4(scene->unknown_3760_, -1); // lock input on this turn
    if (owner == setup->unknown_2a_) return;
    setup->unknown_2a_ = owner;
    scene->unknown_3760_[0x1b] = owner;
    if (GameState::GetInstance()->protagonistObjectIndex_ == 0)
        hostRecord(setup->fieldMonsterId_8_)[4] = owner;
}

// USA: UpdateBattleCommandState_ov026_021d8ba0
extern "C" ARM void UpdateBattleCommandState_ov026_021d8ba0(BattleScene_ov000_02160da0* battleScene) {
    char groupName[0x80];
    Struct_020e6e88 taggedGroupName;
    char enemyName[0x80];
    Struct_020e6e88 taggedEnemyName;
    char noun[12];
    Struct_ov026_021d8ba0 initialCommand;
    Struct_ov026_021d8ba0 currentCommand;
    Struct_ov026_021d8ba0 partyCommand;
    Struct_ov026_021d8ba0 selectedCommand;
    Struct_ov026_021d8ba0 finalCommand;
    short allEnemyIndices[8];
    Struct_ov026_021d8ba0 command;
    Struct_ov026_021de6dc cellPosition;
    unsigned char shiftedCells[12];
    unsigned char cellCoordinates[12][2];
    unsigned char* combatants[12];
    short combatantIndices[12];
    GameState* gameState;
    GameResources* gameResources;
    Struct_ov000_02161e30* battle;
    Struct_ov026_021d8ba0_6* protagonistPanel;
    Struct_ov023_021f4c04* messageWindow;
    int* wireless;
    BackgroundLoader* backgroundLoader;
    void* packetQueue;
    void* globalFlags;
    unsigned char* var26;
    GameObject* partyMember;
    int ragingEnemyIndex;
    int k;
    unsigned char hasLowColumn;
    unsigned char hasHighColumn;
    unsigned char hasHighRow;
    unsigned char hasLowRow;
    int combatantCount;
    GameState* cellGameState;
    GameObject* enemy;
    unsigned char hasGroupName;
    int i;
    int groupNameCount;
    Struct_ov023_021f4c04* nameWindow;
    char* enemyNames;
    char* groupNames;
    GameState* enemyGameState;
    Struct_ov000_02161e30* memberBattle;
    Struct_ov000_0217e870_2* ownerBattleSetup;
    int* ownerWireless;
    void** queue;
    Struct_ov026_021d8ba0_7* monsterData;
    Struct_ov000_0215440c_6* groups;
    unsigned char var49;

    gameState = GameState::GetInstance();
    gameResources = GetGameResources();
    wireless = func_0202ae18();
    battle = battleScene->pBattle_29c_;
    protagonistPanel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleScene->unknown_3760_, GetProtagonistObjectIndex_020100a8(gameState));
    messageWindow = GetMessageWindow_020421a0();
    backgroundLoader = BackgroundLoader::GetInstance();
    packetQueue = func_0202ae24();
    globalFlags = func_020d6c00();
    queue = (void**)gameResources->unknown_ptr_array_36fc[2];
    var26 = GetJoinLock_020e3580();

    if (battle == 0 || protagonistPanel == 0) {
        return;
    }
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0 && battle->turnCount_8e20_ == 2) {
        SetBattleSceneState_ov000_02160d80(battleScene, 4);
        return;
    }
    {
        int var50 = battle->turnCount_8e20_;
        func_ov026_021d8aac(battleScene, var50, GetUnwinnableBattleKind_ov000_0215fc60((char*)battle));
    }
    if (gameResources->unknown_42e2_ != 0 && backgroundLoader->GetNumQueuedTasks() == 0) {
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
        return;
    }

    if (battleScene->step_eac_ == 0) {
        func_ov000_02181608(battleScene->unknown_3760_);
        func_ov000_0218173c(battleScene->unknown_3760_);
        battleScene->unknown_774a_ = 0;
        if (func_02012060(gameState) != 0) {
            Struct_ov000_0217e870_2* battleSetup = battleScene->unknown_2a0_;
            if (battleSetup->scriptedBattleId_c_ < 0 && battleSetup->unknown_2c_ == 0) {
                battleScene->step_eac_ = 6;
                goto state1;
            }
        }
        ((SafeAllocator*)(battleScene->unknown_30_))->Reset();
        inline_ov026_021d8ba0_2().loadTaskId_18_ = backgroundLoader->QueueLoadFile(data_ov026_021dedbc, 0);
        battleScene->step_eac_ = 1;
        if (IsLocalWirelessOn_0202b7d8(wireless) && IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_)) {
            func_ov000_0215e8e8(battleScene->pBattle_29c_);
        }
    }
state1:
    if (battleScene->step_eac_ == 1) {
        void* scriptData;
        unsigned int scriptSize;
        if (!backgroundLoader->GetTaskStatus(inline_ov026_021d8ba0_2().loadTaskId_18_)) {
            return;
        }
        backgroundLoader->GetLoadedFileByID(inline_ov026_021d8ba0_2().loadTaskId_18_, &scriptData, &scriptSize);
        ClearSkillTable_0209a338((SkillTable_0200f3a4_8*)(battleScene->skillTable_e98_));
        BuildSkillTable_0209a470((SkillTable_0209a470*)(battleScene->skillTable_e98_), (SafeAllocator*)(battleScene->unknown_30_), (Struct_02013fb4*)scriptData, scriptSize);
        backgroundLoader->RemoveTask(inline_ov026_021d8ba0_2().loadTaskId_18_);
        inline_ov026_021d8ba0_2().loadTaskId_18_ = -1;
        inline_ov026_021d8ba0_2().loadTaskId_18_ = backgroundLoader->QueueLoadFile(data_ov026_021dedd4, 0);
        battleScene->step_eac_ = 2;
    }
    if (battleScene->step_eac_ == 2) {
        void* scriptData;
        unsigned int scriptSize;
        if (!backgroundLoader->GetTaskStatus(inline_ov026_021d8ba0_2().loadTaskId_18_)) {
            return;
        }
        backgroundLoader->GetLoadedFileByID(inline_ov026_021d8ba0_2().loadTaskId_18_, &scriptData, &scriptSize);
        ClearSpellTable_0209a804((int*)(battleScene->spellTable_ea0_));
        BuildSpellTable_0209a8b4((SpellTable_02086f24_6*)(battleScene->spellTable_ea0_), (SafeAllocator*)(battleScene->unknown_30_), (Struct_02013fb4*)scriptData, scriptSize);
        backgroundLoader->RemoveTask(inline_ov026_021d8ba0_2().loadTaskId_18_);
        inline_ov026_021d8ba0_2().loadTaskId_18_ = -1;
        battleScene->step_eac_ = 3;
    }
    if (battleScene->step_eac_ == 3) {
        int j;
        if (battleScene->isExtraSoundSetLoaded_7711_ != 0) {
            UnloadExtraSoundSet_0205eb80(&gSoundEffectManager_02108760);
            battleScene->isExtraSoundSetLoaded_7711_ = 0;
        }
        battleScene->savedFlags_7734_ = battleScene->flags_55f4_;
        battleScene->unknown_7710_ = 0;
        battleScene->unknown_7738_ = GetGlobalFlags_0204671c((Struct_0204671c*)func_020d6c00());
        battleScene->unknown_eb4_ = 0;
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x80000);
        ClearFlags00(gameResources, 0x10);
        ResetBattleCommandWindows_ov000_0218048c(battleScene->unknown_3760_);
        func_ov000_02180b3c(battleScene->unknown_3760_);
        battleScene->isCommandInputDone_54e0_ = 0;
        battleScene->unknown_54e1_ = 0;
        battleScene->unknown_7712_ = 0;
        battleScene->loadTaskId_7714_ = battleScene->loadTaskId_771e_ = battleScene->loadTaskId_7720_ = -1;
        battleScene->unknown_7722_ = battleScene->effectObjectIndex_7724_ = -1;
        {
            int i;
            for (i = 0; i < 4; i++) {
                battleScene->unknown_7716_[i] = -1;
            }
        }
        var49 = 1;
        battleScene->unknown_772f_ = 1;
        battleScene->turnCount_40b0_ = battle->turnCount_8e20_;
        battleScene->surpriseSide_40b4_ = battle->surpriseSide_8e49_;
        if (battleScene->unknown_e38_ == 2) {
            var49 = 0;
        }
        ClearFlags00(gameResources, 0x800);
        if (func_ov000_0216f208(battleScene->unknown_c18_)->unknown_c_ <= 0) {
            battleScene->unknown_e39_ = 1;
            ClearFlags04(gameResources, 0x400);
            func_ov000_0216118c(battleScene, 1);
        }
        RestoreBattleZoneModelVisibility_ov000_02163710(battleScene, 1);
        MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
        {
            Struct_020d6ec8* combatantSlots = GetCombatantSlots_ov000_02163524(battleScene);
            func_020d6f44(combatantSlots);
            ShowCombatantStatusEffects_020d738c(combatantSlots);
        }
        if (battle->turnCount_8e20_ > 0) {
            UpdateAllCombatantStatusDisplays_ov000_02162cbc(battleScene);
        }
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 0);
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x27, 1);
        SetCombatantsOpaque_ov000_02163a7c((BattleScene_ov000_02163a7c*)battleScene);
        ResetAllCombatantMovement_ov000_021629ec(battleScene);
        {
            int i;
            int rowShift, columnShift;
            int j;
            unsigned char* shiftedCell;
            unsigned char* coordinates;
            short* combatantIndex;
            unsigned char** combatantEntry;

            cellGameState = GameState::GetInstance();
            combatantCount = 0;
            combatantCount = combatantCount + CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 12, combatantCount);
            combatantCount = combatantCount + CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, &combatantIndices[combatantCount], 12 - combatantCount, 0);
            hasLowRow = 0;
            hasHighRow = 0;
            hasHighColumn = hasLowRow;
            hasLowColumn = hasLowRow;
            k = hasLowRow;
            combatantEntry = combatants;
            coordinates = cellCoordinates[0];
            combatantIndex = combatantIndices;
            for (; k < combatantCount; coordinates += 2, combatantEntry++, combatantIndex++, k++) {
                *combatantEntry = (unsigned char*)cellGameState->GetCombatantByIndex(*combatantIndex);
                if (*combatantEntry != 0) {
                    int cell = GetCombatantCell_020493a4(*combatantEntry);
                    coordinates[0] = cell % 9;
                    coordinates[1] = cell / 9;
                    if (coordinates[0] < 3) hasLowColumn = 1;
                    if (coordinates[0] > 5) hasHighColumn = 1;
                    if (coordinates[1] < 3) hasLowRow = 1;
                    if (coordinates[1] > 5) hasHighRow = 1;
                }
            }
            columnShift = 0;
            rowShift = columnShift;
            if (hasHighColumn != 0 && hasLowColumn == 0) columnShift = -1;
            if (hasHighColumn == 0 && hasLowColumn != 0) columnShift = 1;
            if (hasLowRow == 0 && hasHighRow != 0) rowShift = -2;
            if (hasLowRow != 0 && hasHighRow == 0) rowShift = 2;
            if (columnShift != 0 || rowShift != 0) {
                shiftedCell = shiftedCells;
                coordinates = cellCoordinates[0];
                for (i = 0; i < combatantCount; coordinates += 2, shiftedCell++, i++) {
                    *shiftedCell = (coordinates[0] + columnShift) + (coordinates[1] + rowShift) * 9;
                    if (*shiftedCell >= 81) goto shifted;
                }
                shiftedCell = shiftedCells;
                combatantEntry = combatants;
                for (j = 0; j < combatantCount; combatantEntry++, shiftedCell++, j++) {
                    if (*combatantEntry != 0) {
                        int cell;
                        SetCombatantCell_02049390(*combatantEntry, *shiftedCell);
                        cell = *shiftedCell;
                        const Struct_ov026_021d8ba0_2& returnedPosition = GetCellPosition_ov000_0216f74c(&cell);
                        Struct_ov026_021d8ba0_2 position = returnedPosition;
                        cellPosition = data_ov026_021de6dc;
                        cellPosition.unknown_0_[0] = position.x_0_;
                        cellPosition.unknown_0_[2] = position.z_4_;
                        SetCombatantCellPosition_02049bd4(*combatantEntry, cellPosition.unknown_0_);
                    }
                }
            }
        }
    shifted:
        ResetMessageWindow_02043204((char*)messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        TurnEnemiesTowardCamera_ov026_021daec8(battleScene->pBattle_29c_, battleScene->unknown_c18_, var49);
        {
            Struct_ov000_02161e30* groupBattle = battleScene->pBattle_29c_;
            int j;
            int listedEnemyCount;
            enemyGameState = GameState::GetInstance();
            groupNames = battleScene->unknown_526c_;
            enemyNames = battleScene->unknown_53bc_;
            groups = groupBattle->unknown_81b0_;
            nameWindow = GetMessageWindow_020421a0();
            listedEnemyCount = 0;
            func_ov000_02174614(battleScene->unknown_3760_, -1);
            ClearBattleUISpriteText_ov000_02174dc0(battleScene->unknown_3760_);
            groupNameCount = 0;
            for (i = 0; i < groups->unknown_1_4_; i++) {
                hasGroupName = 0;
                for (j = 0; j < groups[i].unknown_e_0_; j++) {
                    enemy = GetEnemyByIndex_0200fea4(enemyGameState, groups[i].unknown_6_[j] + 0xc0);
                    if (enemy == 0 || IsDead_02010088((Struct_02010088*)enemy) || func_ov026_021dd3c4((Struct_ov026_021d8ba0_10*)enemy)) {
                        continue;
                    }
                    monsterData = *(Struct_ov026_021d8ba0_7**)((char*)enemy + 0x144);
                    if (monsterData == 0) {
                        continue;
                    }
                    {
                        taggedEnemyName = data_ov026_021de6f8;
                        ExpandInflectionTags_020e4864((char*)enemy + 0x14c, taggedEnemyName.unknown_0_ + 5, 1, 0, 0, 0);
                        __clear(enemyName, sizeof(enemyName));
                        func_02046608(nameWindow, 0xa, taggedEnemyName.unknown_0_, enemyName, 0x100, 0, 0);
                        SetSpriteText_0203c108((Struct_0203c108_3*)(enemyNames + listedEnemyCount * 0x18), enemyName);
                    }
                    battleScene->enemyGroupIndices_547c_[listedEnemyCount] = *((unsigned char*)enemy + 0x17c);
                    battleScene->enemyCombatantIndices_549c_[listedEnemyCount] = groups[i].unknown_6_[j] + 0xc0;
                    if (hasGroupName == 0) {
                        hasGroupName = 1;
                        taggedGroupName = data_ov026_021de778;
                        ExpandInflectionTags_020e4864(monsterData->unknown_14_, taggedGroupName.unknown_0_ + 5, 1, 0, 0, 0);
                        __clear(groupName, sizeof(groupName));
                        func_02046608(nameWindow, 0xa, taggedGroupName.unknown_0_, groupName, 0x100, 0, 0);
                        SetSpriteText_0203c108((Struct_0203c108_3*)(groupNames + groupNameCount * 0x18), groupName);
                        groupNameCount++;
                    }
                    listedEnemyCount++;
                }
            }
            SetListedEnemyCount_ov000_021744f4((int)battleScene->unknown_3760_, (void*)listedEnemyCount);
            groups = battle->unknown_81b0_;
            battleScene->aliveEnemyCount_54bc_ = groups->unknown_1_0_;
        }
        suspendedHeroes = 0;
        battleScene->fleeResult_5950_ = 0;
        ((Object3D*)(battleScene->unknown_5954_))->MakeHidden();
        ((Object3D*)(battleScene->unknown_5a00_))->MakeHidden();
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x20000);
        for (j = 0; j < 4; j++) {
            Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleScene->unknown_3760_, j);
            if (panel != 0) {
                ClearPanelCommand_ov000_0217f518(panel);
            }
        }
        GetPartyMemberCommand_ov000_02162c14(battleScene, GetProtagonistObjectIndex_020100a8(gameState), &battleScene->sentCommand_54e4_);
        RestartPartyCommandInput_ov000_0217fa60(battleScene->unknown_3760_);
        func_ov000_02176054(battleScene->unknown_3760_);
        ExpandSelectedMemberPanel_ov000_02175258(battleScene->unknown_3760_);
        ResetToPartyCommandMenu_ov000_02174c14(battleScene->unknown_3760_);
        ShowIncapacitatedPanelStatusText_ov000_021814bc(battleScene->unknown_3760_);
        battleScene->unknown_54d2_ &= ~0x600;
        if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
            battleScene->isBattleUnwinnable_54d8_ = 1;
        }
        {
            Struct_ov000_0217e870_2* battleSetup;
            int i;
            memberBattle = battleScene->pBattle_29c_;
            battleSetup = battleScene->unknown_2a0_;
            for (i = 0; i < 4; i++) {
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, i)) {
                    FillPartyMemberPanel_ov026_021dc8fc(battleScene, memberBattle, battleSetup, battleScene->unknown_3760_, battleScene->skillTable_e98_, battleScene->spellTable_ea0_, i);
                }
            }
        }
        for (j = 0; j < 4; j++) {
            void* battleCommand;
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, j)) continue;
            partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, j);
            if (partyMember == 0) continue;
            battleCommand = GetBattleCommand_02053dc0((Struct_02053dc0*)partyMember);
            if (battleCommand != 0) {
                memset(battleCommand, 0, 6);
            }
            battleScene->sentMemberIndex_54f0_ = battleScene->selectedMemberIndex_38dc_;
            if (IsDead_02010088((Struct_02010088*)partyMember)) continue;
            SetMotion_02033b88((Struct_02010604*)partyMember, 0);
        }
        if (battle->turnCount_8e20_ == 0 && battleScene->pBattle_29c_->surpriseSide_8e49_ == 2) {
            func_ov000_02181364(battleScene->unknown_3760_);
            func_ov000_0217fcc4(battleScene->unknown_3760_, -1);
            battleScene->unknown_772f_ = 0;
        }
        if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
            if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                func_ov000_02181364(battleScene->unknown_3760_);
                func_ov000_0217fcc4(battleScene->unknown_3760_, -1);
                func_ov000_021816e8(battleScene->unknown_3760_, -1);
                func_ov000_02181694(battleScene->unknown_3760_, 0);
                battleScene->unknown_772f_ = 0;
            } else {
                for (j = 1; j < 4; j++) {
                    Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleScene->unknown_3760_, j);
                    if (panel != 0) {
                        func_ov000_0217f5d0(panel);
                        panel->unknown_10_[panel->windowStackTop_18_] = 100;
                    }
                }
            }
        }
        if (IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_)) {
            SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x40000000);
        }
        if (((SafeAllocator*)battleScene->unknown_774c_)->GetSignedAllocator() == 0) {
            ((SafeAllocator*)battleScene->unknown_774c_)->CreateTypeA(((SafeAllocator*)(battleScene->unknown_30_))->Allocate(0x16000), 0x16000);
            ((TextureArena*)((TextureVRAMArea_02015ef4_5*)(battleScene->unknown_14c_)))->CreateDescendant((TextureArena*)((TextureVRAMArea_02015ef4_5*)(battleScene->unknown_7760_)));
        }
        battleScene->step_eac_ = 0xe;
        {
            Struct_ov026_021d8ba0_5* party = (Struct_ov026_021d8ba0_5*)GetParty_02010828(gameState);
            unsigned char i;
            for (i = 0; i < party->memberCount_f7c_; i++) {
                if (battleScene->unknown_774a_ != 0) {
                    Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleScene->unknown_3760_, i);
                    if (panel != 0) {
                        ClearPanelCommand_ov000_0217f518(panel);
                    }
                }
                GetPartyMemberCommand_ov000_02162c14(battleScene, party->unknown_f78_[i], &initialCommand);
                func_ov017_021c6814(battleScene->unknown_2a0_->fieldMonsterId_8_, party->unknown_f78_[i], &initialCommand, 0, -1, 0);
            }
        }
    }
    if (battleScene->step_eac_ == 0xe) {
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 1) != 0) {
            return;
        }
        if (func_ov000_02160fd4(battleScene, 0x40000000) != 0) {
            if (battleScene->unknown_774a_ != 0) {
                int i;
                for (i = 0; i < 4; i++) {
                    Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleScene->unknown_3760_, i);
                    if (panel != 0) {
                        ClearPanelCommand_ov000_0217f518(panel);
                    }
                }
                battleScene->unknown_774a_ = 0;
            }
            SendBattleCommandsRequest_ov017_021ca174(battleScene->unknown_2a0_->fieldMonsterId_8_);
            battleScene->step_eac_ = 0x11;
            SendPartyTacticsAndPositions_ov017_021c847c();
        }
    }
    if (battleScene->step_eac_ == 0x11) {
        int var85;
        EventSyncEntry_020e385c* eventSyncTable;
        var85 = battle->pBattleSetup_8e18_->scriptedBattleId_c_ >= 0 ? 1 : 0;
        messageWindow->unknown_19af_ = 0;
        messageWindow->unknown_19ca_ = 0;
        eventSyncTable = GetEventSyncTable_020e3808();
        if (!var85 || (func_020e3ad0(eventSyncTable, 1, -1) && var85)) {
            unsigned char* syncEntry = FindEventSyncEntry_020e385c(eventSyncTable, 1, -1);
            int isProtagonistInEntry = 0;
            int isEntryInBattle;
            if (syncEntry != 0 && (syncEntry[5] & (1 << GetProtagonistObjectIndex_020100a8(gameState)))) {
                isProtagonistInEntry = 1;
            }
            isEntryInBattle = 0;
            if (syncEntry != 0 && (syncEntry[5] & battleScene->unknown_2a0_->battleMemberMask_34_) == syncEntry[5]) {
                isEntryInBattle = 1;
            }
            if (isEntryInBattle || !isProtagonistInEntry || !syncEntry) {
                ResetMessageWindow_02043204((char*)messageWindow);
                battleScene->step_eac_ = 4;
                RemoveEventSyncEntry_020e3994(eventSyncTable, 1, -1);
                return;
            }
        }
        if (((POWCNT & 0x8000) >> 15) == 1 && (IsBrightnessOutsideValidRange((GameResources*)gameResources, false) || IsBrightnessOutsideValidRange((GameResources*)gameResources, true)) && battleScene->unknown_7712_ == 0) {
            SetBrightness(gameResources, 0, 0xf);
            if (messageWindow->unknown_998_ == 0) {
                void* textBuffer = GetMessageWindow_020421a0()->pTextBuffer_5c_;
                memset(textBuffer, 0, 0x960);
                GetBattleString_020dd0b0(0, textBuffer);
                StartMessage_0204500c(messageWindow, textBuffer, 0, 0xe3);
                messageWindow->unknown_998_ = 1;
            }
        }
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 1) != 0) {
            return;
        }
        if (func_ov026_021d8a40() && IsQueueEmpty_02046b08(queue) && IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, battleScene->unknown_2a0_->unknown_2a_)) {
            AddPendingMembersToBattle_ov026_021dce34(-1, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, battleScene->unknown_ec8_, battleScene->unknown_5c3c_, battleScene->unknown_5728_, battleScene->skillTable_e98_, battleScene->spellTable_ea0_, battleScene->unknown_5910_, battleScene->unknown_c18_);
        }
    }
    if (battleScene->step_eac_ == 4) {
        int isRageCleared;
        int i;
        if (((POWCNT & 0x8000) >> 15) == 1 && (IsBrightnessOutsideValidRange((GameResources*)gameResources, false) || IsBrightnessOutsideValidRange((GameResources*)gameResources, true)) && battleScene->unknown_7712_ == 0) {
            SetBrightness(gameResources, 0, 0xf);
            StartBattleOpeningMessage_ov026_021dd8a8(battle, battleScene->unknown_2a0_);
            battleScene->isOpeningMessagePending_eb5_ = 0;
        } else if (battleScene->isOpeningMessagePending_eb5_ != 0) {
            StartBattleOpeningMessage_ov026_021dd8a8(battle, battleScene->unknown_2a0_);
            battleScene->isOpeningMessagePending_eb5_ = 0;
        }
        if (battleScene->unknown_772f_ & (messageWindow->unknown_998_ == 0)) {
            func_ov000_0217fbf4(battleScene->unknown_3760_, -1);
            battleScene->unknown_772f_ = 0;
        }
        RefreshChangedPartyMemberPanels_ov000_02174514(battleScene->unknown_3760_);
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 1) != 0) {
            return;
        }
        {
            GameState* rageGameState;
            int i;
            int enemyCount;
            short indices[8];
            ragingEnemyIndex = -1;
            memset(indices, ragingEnemyIndex, sizeof(indices));
            enemyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, indices, 8, 0);
            rageGameState = GameState::GetInstance();
            for (i = 0; i < enemyCount; i++) {
                GameObject* searchedEnemy = GetEnemyByIndex_0200fea4(rageGameState, indices[i]);
                if (searchedEnemy != 0) {
                    ModifiableCombatStats* currentStats = searchedEnemy->currentStats_;
                    if ((*(int*)&currentStats->unk1[4] & 0x1000) && GetPartyMemberBaseByIndex_0200ff1c(rageGameState, *(short*)&currentStats->unk1[0x1a]) == 0) {
                        ragingEnemyIndex = indices[i];
                        ClearRage_02088e64((unsigned char*)searchedEnemy->currentStats_);
                        isRageCleared = 1;
                        goto checked;
                    }
                }
            }
            isRageCleared = 0;
        }
    checked:
        if (isRageCleared) {
            Struct_ov023_021f4c04* rageWindow = GetMessageWindow_020421a0();
            Struct_0201099c_3* stringList = battleScene->inline_ov026_021d8ba0();
            GameObject* ragingEnemy = GetEnemyByIndex_0200fea4(gameState, ragingEnemyIndex);
            void* rageMessage = ((void*)((StringList*)(stringList))->GetString(0x28));
            if (rageMessage != 0 && ragingEnemy != 0) {
                ClearMessageParams_02046380(rageWindow);
                SetMessageString_02046574((Struct_02046574_2*)rageWindow, 0, (char*)ragingEnemy + 0x14c);
                InitEnemyNoun_020e4ce8(noun, (char*)ragingEnemy, 1);
                rageWindow->unknown_20_ = noun;
                StartMessage_0204500c(rageWindow, rageMessage, 0, 0xe3);
                rageWindow->unknown_998_ = 1;
                battleScene->step_eac_ = 0xf;
                return;
            }
        }
        if (func_ov026_021d8a40() && IsQueueEmpty_02046b08(queue) && IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, battleScene->unknown_2a0_->unknown_2a_)) {
            AddPendingMembersToBattle_ov026_021dce34(-1, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, battleScene->unknown_ec8_, battleScene->unknown_5c3c_, battleScene->unknown_5728_, battleScene->skillTable_e98_, battleScene->spellTable_ea0_, battleScene->unknown_5910_, battleScene->unknown_c18_);
        }
        if (battle->pendingJoinCount_8e47_ == 0) {
            if (func_02046708((GlobalFlags_02012de8*)globalFlags, 0x200) == 0) {
                int var103 = battle->turnCount_8e20_;
                int surpriseSide = battle->surpriseSide_8e49_;
                int var105 = 1;
                if (var103 == 0 && surpriseSide == 2) {
                    var105 = 0;
                }
                if (var105) {
                    SetGlobalFlags_020466e4((unsigned int*)globalFlags, 0x200);
                }
            }
            if (IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_) && func_020e37e8(var26)) {
                func_020e3798(var26);
            }
        }
        func_ov000_0216258c(battleScene);
        {
            int protagonistIndex = (signed char)GetProtagonistObjectIndex_020100a8(gameState);
            int isCommandInputDone = 0;
            int hasInputDoneChanged = isCommandInputDone;
            int var109 = isCommandInputDone;
            if (IsLocalWirelessOn_0202b7d8(wireless) && battle->turnCount_8e20_ == 0 && battleScene->pBattle_29c_->surpriseSide_8e49_ == 2) {
                if (messageWindow->unknown_998_ != 0) {
                    var109 = 1;
                }
            }
            if (var109 == 0) {
                if (battleScene->isMemberInputDone_54f4_[protagonistIndex] != (IsAnyPartyMemberCommandPending_ov000_0217fb98(battleScene->unknown_3760_) == 0)) {
                    hasInputDoneChanged = 1;
                }
                func_ov000_02162c90((char*)battleScene, protagonistIndex, IsAnyPartyMemberCommandPending_ov000_0217fb98(battleScene->unknown_3760_) == 0);
            }
            func_ov026_021db3d8(battleScene);
            if (IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_)) {
                ownerBattleSetup = battleScene->unknown_2a0_;
                isCommandInputDone = 1;
                ownerWireless = func_0202ae18();
                if (IsLocalWirelessOn_0202b7d8(ownerWireless)) {
                    for (i = 0; i < 4; i++) {
                        if (IsPartyMemberInBattle_020a35e0((unsigned char*)ownerBattleSetup, i) && IsLocalWirelessPlayerJoined_0202c1c0((LocalWireless_0202b2f0*)ownerWireless, i)) {
                            if (suspendedHeroes & (1 << i)) continue;
                            isCommandInputDone = (isCommandInputDone & battleScene->isMemberInputDone_54f4_[i]) ? 1 : 0;
                        }
                    }
                } else if (battleScene->isMemberInputDone_54f4_[0] == 0) {
                    isCommandInputDone = 0;
                }
            } else if (battleScene->fleeResult_5950_ != 0) {
                isCommandInputDone = 1;
            }
            if (isCommandInputDone) {
                func_ov000_0217fcc4(battleScene->unknown_3760_, -1);
            }
            if (func_ov000_02168720((char*)battleScene) > 0 || messageWindow->unknown_998_ != 0) {
                isCommandInputDone = 0;
            }
            if (isCommandInputDone && IsLocalWirelessOn_0202b7d8(wireless) && IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_)) {
                if (func_ov026_021d8a40() == 0) {
                    isCommandInputDone = 0;
                }
            }
            if (IsLocalWirelessOn_0202b7d8(wireless)) {
                int sentMemberIndex = battleScene->sentMemberIndex_54f0_;
                int isPartyMemberIndex = 0;
                int selectedMemberIndex;
                if (sentMemberIndex >= 0) {
                    isPartyMemberIndex = sentMemberIndex <= 3;
                }
                if (isPartyMemberIndex) {
                    int hasCommandChanged;
                    GetPartyMemberCommand_ov000_02162c14(battleScene, sentMemberIndex, &currentCommand);
                    hasCommandChanged = !(currentCommand.unknown_0_[0] == battleScene->sentCommand_54e4_.unknown_0_[0] && currentCommand.unknown_0_[1] == battleScene->sentCommand_54e4_.unknown_0_[1] && currentCommand.unknown_0_[2] == battleScene->sentCommand_54e4_.unknown_0_[2] &&
                                currentCommand.unknown_0_[3] == battleScene->sentCommand_54e4_.unknown_0_[3] && currentCommand.itemId_6_ == battleScene->sentCommand_54e4_.itemId_6_ && currentCommand.actionId_8_ == battleScene->sentCommand_54e4_.actionId_8_ && currentCommand.targetMemberIndex_4_ == battleScene->sentCommand_54e4_.targetMemberIndex_4_);
                    if (hasCommandChanged || hasInputDoneChanged) {
                        func_ov017_021c6814(battleScene->unknown_2a0_->fieldMonsterId_8_, battleScene->sentMemberIndex_54f0_, &currentCommand, battleScene->isMemberInputDone_54f4_[protagonistIndex], -1, 0);
                        battleScene->sentCommand_54e4_.unknown_0_[0] = currentCommand.unknown_0_[0];
                        battleScene->sentCommand_54e4_.unknown_0_[1] = currentCommand.unknown_0_[1];
                        battleScene->sentCommand_54e4_.unknown_0_[2] = currentCommand.unknown_0_[2];
                        battleScene->sentCommand_54e4_.unknown_0_[3] = currentCommand.unknown_0_[3];
                        battleScene->sentCommand_54e4_.targetMemberIndex_4_ = currentCommand.targetMemberIndex_4_;
                        battleScene->sentCommand_54e4_.itemId_6_ = currentCommand.itemId_6_;
                        battleScene->sentCommand_54e4_.actionId_8_ = currentCommand.actionId_8_;
                        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && ((currentCommand.unknown_0_[0] == 100 && currentCommand.unknown_0_[1] == 6) || currentCommand.unknown_0_[0] == 0xd)) {
                            Struct_ov026_021d8ba0_5* party = (Struct_ov026_021d8ba0_5*)GetParty_02010828(gameState);
                            int i;
                            for (i = 0; i < party->memberCount_f7c_; i++) {
                                if (battleScene->sentMemberIndex_54f0_ == i) continue;
                                GetPartyMemberCommand_ov000_02162c14(battleScene, party->unknown_f78_[i], &partyCommand);
                                func_ov017_021c6814(battleScene->unknown_2a0_->fieldMonsterId_8_, party->unknown_f78_[i], &partyCommand, battleScene->isMemberInputDone_54f4_[protagonistIndex], -1, 0);
                            }
                        }
                    }
                }
                selectedMemberIndex = battleScene->selectedMemberIndex_38dc_;
                if (battleScene->sentMemberIndex_54f0_ != selectedMemberIndex) {
                    battleScene->sentMemberIndex_54f0_ = selectedMemberIndex;
                    if (inline_ov017_021c9d2c(selectedMemberIndex)) {
                        GetPartyMemberCommand_ov000_02162c14(battleScene, selectedMemberIndex, &selectedCommand);
                        func_ov017_021c6814(battleScene->unknown_2a0_->fieldMonsterId_8_, selectedMemberIndex, &selectedCommand, battleScene->isMemberInputDone_54f4_[protagonistIndex], -1, 0);
                    }
                }
            }
            if (isCommandInputDone && (battleScene->unknown_54d2_ & 0x200)) {
                if (battleScene->unknown_54c0_[battleScene->unknown_54c8_] == 100) {
                    func_ov000_02175be4(battleScene->unknown_3760_);
                    battleScene->unknown_54d2_ &= ~0x200;
                    battleScene->unknown_54d2_ |= 0x400;
                    battleScene->unknown_eb4_ = 0;
                }
                battleScene->unknown_774a_ = 1;
                isCommandInputDone = 0;
            }
            UpdateCoOpDeGraceIntro_ov026_021db5a4(battleScene);
            if ((battleScene->unknown_54d2_ & 0x200) || battleScene->unknown_7712_ > 0) {
                isCommandInputDone = 0;
            }
            if (battleScene->unknown_7749_ != 0 && battleScene->unknown_7712_ == 0) {
                EndCoOpDeGraceIntro_ov026_021dbba8(battleScene);
                func_ov000_0216118c(battleScene, 0);
            }
            battleScene->isCommandInputDone_54e0_ = isCommandInputDone ? 1 : 0;
            if (isCommandInputDone) {
                CollapsePartyMemberPanels_ov000_021813d4(battleScene->unknown_3760_);
                func_ov000_0217fcc4(battleScene->unknown_3760_, -1);
                func_ov000_0217457c(battleScene->unknown_3760_, -1);
                if (battleScene->unknown_7712_ == -1) {
                    battleScene->unknown_7710_ = 60;
                    UnloadExtraSoundSet_0205eb80(&gSoundEffectManager_02108760);
                    battleScene->isExtraSoundSetLoaded_7711_ = 0;
                    LoadExtraSoundSet_0205eb54(&gSoundEffectManager_02108760, 0x1b3, 0x1b3);
                    PlayExtraSoundEffect_0205eb90(&gSoundEffectManager_02108760, 0, 0);
                    battleScene->isExtraSoundSetLoaded_7711_ = 1;
                }
                {
                    Object3D* effectObject;
                    int i;
                    for (i = 0; i < 4; i++) {
                        effectObject = (Object3D*)gameState->GetGameObjectByIndex(battleScene->unknown_7716_[i]);
                        if (effectObject != 0) {
                            effectObject->StopCurrentAnimation();
                            effectObject->MaybeSetRegularAnimation(data_ov026_021dedec, 1);
                        }
                    }
                }
                ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x40000000);
                if (!IsLocalWirelessOn_0202b7d8(wireless)) {
                    Random* random;
                    battleScene->fleeResult_5950_ = ResolveFleeAttempt_ov026_021dd3dc(battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_);
                    random = &battleScene->pBattle_29c_->unknown_0_;
                    battleScene->unknown_6e3c_ = GetRandomStateHi(random);
                    battleScene->unknown_6e40_ = GetRandomStateLo(random);
                    battleScene->step_eac_ = 5;
                } else {
                    int isPartyDead;
                    int i;
                    if (battleScene->unknown_7749_ == 0) {
                        MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
                    }
                    TurnEnemiesTowardCamera_ov026_021daec8(battle, GetBattleCamera_ov000_02160f14(battleScene), 0);
                    if (IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_)) {
                        battleScene->fleeResult_5950_ = ResolveFleeAttempt_ov026_021dd3dc(battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_);
                        func_ov017_021cefe0(battleScene->unknown_2a0_->fieldMonsterId_8_, battleScene->fleeResult_5950_, battleScene->hasBattleMemberLeft_7748_);
                        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x800000);
                    }
                    if (func_02046708((GlobalFlags_02012de8*)globalFlags, 0x200)) {
                        func_020e36f0(var26);
                    }
                    battleScene->step_eac_ = 0x12;
                    SendCombatantCells_ov017_021c894c(battleScene->unknown_2a0_->fieldMonsterId_8_);
                    SendCombatantCellPositions_ov017_021c8758(battleScene->unknown_2a0_->fieldMonsterId_8_);
                    SendPartyGold_ov017_021c8654();
                    SendPartyTacticsAndPositions_ov017_021c847c();
                    isPartyDead = 1;
                    for (i = 0; i < 4; i++) {
                        GameObject* combatant;
                        if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i) && (combatant = gameState->GetCombatantByIndex(i)) != 0) {
                            if (IsDead_02010088((Struct_02010088*)combatant) == 0) {
                                isPartyDead = 0;
                            }
                        }
                    }
                    if (isPartyDead) {
                        battle->unknown_8e14_ = 2;
                        SetBattleSceneState_ov000_02160d80(battleScene, 0xa);
                    }
                }
            }
        }
    } else if (battleScene->step_eac_ == 0x12) {
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 0) != 0) {
            return;
        }
        if (func_020e37e8(var26) != 0 || func_02046708((GlobalFlags_02012de8*)globalFlags, 0x200) == 0) {
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x200);
            if (IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleScene->unknown_2a0_)) {
                battleScene->step_eac_ = 8;
            } else {
                battleScene->step_eac_ = 0xa;
            }
        }
    } else if (battleScene->step_eac_ == 8) {
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 0) != 0) {
            return;
        }
        if (AreAllOutgoingPacketsSent_0205e488(packetQueue)) {
            int i;
            for (i = 0; i < 4; i++) {
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i)) {
                    GetCompanionByIndex_0200ff58(gameState, i);
                    GetPartyMemberCommand_ov000_02162c14(battleScene, i, &finalCommand);
                    func_ov017_021c6814(battleScene->unknown_2a0_->fieldMonsterId_8_, i, &finalCommand, 1, -1, 1);
                }
            }
            battleScene->step_eac_ = 9;
        }
    } else if (battleScene->step_eac_ == 9) {
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 0) != 0) {
            return;
        }
        if (AreAllOutgoingPacketsSent_0205e488(packetQueue)) {
            Random* random = &battleScene->pBattle_29c_->unknown_0_;
            battleScene->unknown_6e3c_ = GetRandomStateHi(random);
            battleScene->unknown_6e40_ = GetRandomStateLo(random);
            func_ov017_021cf650(battleScene->unknown_2a0_->fieldMonsterId_8_, battleScene->unknown_6e3c_, battleScene->unknown_6e40_);
            battleScene->step_eac_ = 0xb;
        }
    } else if (battleScene->step_eac_ >= 0xb && battleScene->step_eac_ <= 0xd) {
        if (battleScene->step_eac_ == 0xd) {
            battleScene->step_eac_ = 5;
        } else {
            battleScene->step_eac_ = battleScene->step_eac_ + 1;
        }
    } else if (battleScene->step_eac_ == 0xa) {
        if (func_ov026_021ddd84(gameResources, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, battleScene->unknown_3760_, &battleScene->hasBattleMemberLeft_7748_, 0) != 0) {
            return;
        }
        if (func_ov000_02160fd4(battleScene, 0x20000)) {
            battleScene->step_eac_ = 5;
        }
    } else if (battleScene->step_eac_ == 5) {
        int i;
        if (IsLocalWirelessOn_0202b7d8(wireless) && wireless[0xfc0 / 4] != 0) {
            return;
        }
        if (battleScene->isExtraSoundSetLoaded_7711_ != 0 && battleScene->unknown_7710_ != 0) {
            return;
        }
        if (battleScene->hasBattleMemberLeft_7748_ != 0) {
            int allEnemyCount = CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, allEnemyIndices, 8, 0);
            int i;
            for (i = 0; i < allEnemyCount; i++) {
                GameObject* healedEnemy = GetEnemyByIndex_0200fea4(gameState, allEnemyIndices[i]);
                if (healedEnemy != 0) {
                    ModifiableCombatStats* currentStats = healedEnemy->currentStats_;
                    currentStats->primaryStats.currHP = currentStats->primaryStats.maxHP;
                }
            }
            battleScene->hasBattleMemberLeft_7748_ = 0;
        }
        if (battleScene->unknown_7712_ == -1) {
            for (i = 0; i < 4; i++) {
                if (gameState->GetGameObjectByIndex(battleScene->unknown_7716_[i]) != 0) {
                    return;
                }
            }
            EndCoOpDeGraceIntro_ov026_021dbba8(battleScene);
        }
        ((SafeAllocator*)battleScene->unknown_774c_)->Destroy();
        battleScene->unknown_7749_ = 0;
        RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x13);
        if (IsQueueEmpty_02046b08((void**)gameResources->unknown_ptr_array_36fc[1]) == 0) {
            return;
        }
        SetFlags00(gameResources, 0x10);
        memset(battleScene->isMemberInputDone_54f4_, 0, 0x10);
        battleScene->unknown_2a0_->unknown_30_ = 0;
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x4000000);
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x8000000);
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x10000000);
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x20000000);
        {
            Object3D* memberObject;
            int i;
            for (i = 0; i < 4; i++) {
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i)) {
                    GetPartyMemberCommand_ov000_02162c14(battleScene, i, &command);
                    memberObject = (Object3D*)gameState->GetGameObjectByIndex(i);
                    if (memberObject != 0) {
                        memberObject->DisableFlag(0x1000);
                    }
                }
            }
        }
        {
            Struct_ov000_0217e870_2* battleSetup = battleScene->unknown_2a0_;
            int j;
            Struct_ov026_021d8ba0_5* party;
            gameState = GameState::GetInstance();
            for (i = 0; i < 4; i++) {
                GameObject* battleMember;
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, i) && (battleMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, i)) != 0) {
                    func_02053dd0((Struct_02053dd0*)battleMember);
                }
            }
            party = (Struct_ov026_021d8ba0_5*)GetParty_02010828(gameState);
            if (party != 0) {
                for (j = 0; j < party->memberCount_f7c_; j++) {
                    GameObject* orderMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, party->unknown_f78_[j]);
                    if (orderMember != 0 && IsDead_02010088((Struct_02010088*)orderMember) == 0) {
                        battleScene->aliveTurnCount_58ce_++;
                        break;
                    }
                }
            }
        }
        func_ov000_02168144(battleScene);
        ClearSkillTable_0209a338((SkillTable_0200f3a4_8*)(battleScene->skillTable_e98_));
        ((SafeAllocator*)(battleScene->unknown_30_))->Reset();
        battleScene->actionIndex_55d8_ = 0;
        func_ov000_0215d588(battle);
        if (IsLocalWirelessOn_0202b7d8(wireless) && func_020e37e8(var26)) {
            func_020e3798(var26);
        }
        if (battleScene->fleeResult_5950_ == 1) {
            QueueTurnProcessingLoad_ov000_02160da0(battleScene);
        } else {
            SetBattleSceneState_ov000_02160d80(battleScene, 0xb);
        }
    } else if (battleScene->step_eac_ == 6) {
        if (backgroundLoader->GetNumQueuedTasks() > 0) {
            return;
        }
        func_ov000_021637c8(battleScene);
        LoadPartyLineupScene_ov026_021dc440((SafeAllocator*)(battleScene->unknown_30_), battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, 0);
        UpdatePartyLineupScene_ov026_021dc040((SafeAllocator*)(battleScene->unknown_30_), battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_);
        func_ov000_02163894(battleScene);
        battleScene->step_eac_ = 7;
    } else if (battleScene->step_eac_ == 7) {
        UpdateDelayedStartAnimations_ov000_02163928(battleScene);
        if (UpdatePartyLineupScene_ov026_021dc040((SafeAllocator*)(battleScene->unknown_30_), battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_) != 0) {
            battleScene->step_eac_ = 0;
        }
    }
    if (battleScene->step_eac_ == 0xf && GetMessageWindow_020421a0()->unknown_998_ == 0) {
        battleScene->step_eac_ = 4;
    }
}
