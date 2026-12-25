#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct BattleScene_ov000_02160da0;
struct BattleSetup_020a36a8;
struct Struct_ov026_021d8ba0_4;
struct Struct_02053da0;
struct Struct_02033fdc;
struct Struct_02039d84;
struct Struct_02010604;
struct Struct_02010088;
struct Struct_ov026_021d8ba0_10;

struct Struct_ov000_02161e30 {
    char unknown_0_[0x8e20];
    int turnCount_8e20_;
};

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x2];
    unsigned short battleZoneId_2_;
    char unknown_4_[0x4];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[0x2];
    int scriptedBattleId_c_;
    char unknown_10_[0x1a];
    signed char unknown_2a_;
    char unknown_2b_[0xa];
    unsigned char surpriseSide_35_;
};

struct Struct_ov026_021d8ba0_6 {
    char unknown_0_[0x10];
    unsigned char unknown_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[0xb];
    unsigned char unknown_24_0_ : 1;
    unsigned char unknown_24_1_ : 7;
    char unknown_25_[0x3];
    int statusFlags_28_;
};

struct Struct_ov026_021dce34_2 {
    unsigned short currentZoneID_0_;
    char unknown_2_[0x6];
    int unknown_8_;
};

struct Struct_ov026_021dce34_3 { char unknown_0_[0x70]; };
struct Struct_ov017_021ce704 { char unknown_0_[0xc]; };

struct Struct_ov000_021643d4_8 {
    Vector3i unknown_0_;
    short unknown_c_;
    short unknown_e_;
};

struct Struct_ov017_021cbc48 {
    unsigned short fieldMonsterId_0_;
    unsigned short battleZoneId_2_;
    int unknown_4_;
    unsigned char battleMemberMask_8_;
    signed char ownerObjectIndex_9_;
    unsigned char activeMemberMask_a_;
    unsigned char livingEnemyMask_b_;
    unsigned char surpriseSide_c_;
    short scriptedBattleId_e_;
};

struct Struct_ov026_021dce34 {
    unsigned char unknown_0_0_ : 2;
    unsigned char unknown_0_2_ : 6;
};

struct Struct_ov023_021f2a48_2 {
    char unknown_0_[0xbe];
    unsigned char motion_be_;
    char unknown_bf_[0x2];
    Struct_ov026_021dce34 unknown_c1_;
    unsigned char unknown_c2_0_ : 5;
    unsigned char isInBattle_c2_5_ : 1;
    unsigned char unknown_c2_6_ : 2;
    char unknown_c3_[0x6d];
    unsigned int* pStatus_130_;
#if defined(jpn)
    char unknown_134_[0x4c];
#else
    char unknown1_134_[0x58];
#endif
    unsigned int unknown_18c_;
};

extern "C" int IsProtagonistBattleOwner_020a36a8(BattleSetup_020a36a8*);
extern "C" int func_ov000_02160fd4(void*, int);
extern "C" void ClearBattleSceneFlags_ov000_02160fbc(void*, int);
extern "C" void AddPartyMemberToBattle_020a35cc(unsigned char*, unsigned char);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" Struct_ov026_021d8ba0_6* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4*, int);
extern "C" void SetBattleCommand_02053da0(char*, Struct_02053da0*);
extern "C" void func_0208936c(char*, char*, char*);
extern "C" void StopLadderAction_02039d84(Struct_02039d84*);
extern "C" void ResumeMovementUpdate_02033fdc(Struct_02033fdc*);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void ClearPitfallTime_0203409c(unsigned char*);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char*);
extern "C" void func_ov000_02168644(char*, int);
extern "C" void func_02039894(unsigned char*);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char*);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int func_ov026_021dd3c4(Struct_ov026_021d8ba0_10*);
extern "C" void func_ov017_021cbc48(Struct_ov017_021cbc48*);
extern "C" void SendBattleState_ov017_021cdf80(char*, unsigned char);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" void func_ov000_02181364(void*);
extern "C" void func_ov000_021816e8(void*, int);
extern "C" void func_ov000_02181694(void*, int);
extern "C" void func_ov000_0217f5d0(void*);

extern "C" {
int* func_0202ae18();
int func_ov000_0215fad4(Struct_ov000_02161e30*);
int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov000_02161e30*, short*, int, int);
void AddPartyMemberPanel_ov000_02174738(void*, int);
void* memset(void*, int, unsigned int);
void SetCombatantBattleState_02049c88(void*, void*);
void FillPartyMemberPanel_ov026_021dc8fc(BattleScene_ov000_02160da0*, Struct_ov000_02161e30*, Struct_ov000_0217e870_2*, void*, void*, void*, int);
void StopGesture_020531f0(void*);
void func_ov000_02167fb0(void*, GameObject*);
int IsLocalWirelessGuest_0202c540(int*);
int SyncDayTimerWithHost_ov017_0219c774(int, int, int);
void AttachPartyMemberWeapon_ov017_021917f0(int, int);
void ArrangePartyLineup_ov000_021675a0(BattleScene_ov000_02160da0*);
void TurnEnemiesTowardCamera_ov026_021daec8(Struct_ov000_02161e30*, void*, int);
void PlacePartyInFormation_ov000_021676a8(BattleScene_ov000_02160da0*);
void PositionPartyMemberPanels_ov000_02174b14(void*);
void PositionPanelMenuWindows_ov000_0217a8f4(void*);
void SendPartyTacticsAndPositions_ov017_021c847c();
void func_ov000_0217fcc4(void*, int);
}

// USA: AddPendingMembersToBattle_ov026_021dce34
extern "C" ARM void AddPendingMembersToBattle_ov026_021dce34(int arg0, BattleScene_ov000_02160da0* battleScene, Struct_ov000_02161e30* battle, Struct_ov000_0217e870_2* battleSetup,
                                        void* battleUI, Struct_ov026_021dce34_2* battleZone, Struct_ov026_021dce34_3* battleStates, Struct_ov017_021ce704* battleCommands,
                                        void* skillTable, void* spellTable, Struct_ov000_021643d4_8* fieldPositions, void* battleCamera) {
    Struct_ov017_021cbc48 joinPacket;
    short previousCombatantIndices[4];
    short combatantIndices[4];
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    int* wireless = func_0202ae18();
    if (!IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleSetup) && !func_ov000_02160fd4(battleScene, 0x80000000)) {
        return;
    }
    ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x80000000);
    int hasAddedMember = 0;
    int memberIndex = func_ov000_0215fad4(battle);
    CollectPartyCombatantIndices_ov000_0215e9fc(battle, previousCombatantIndices, 4, 0);
    while (memberIndex >= 0) {
        AddPartyMemberToBattle_020a35cc((unsigned char*)battleSetup, memberIndex);
        AddPartyMemberPanel_ov000_02174738(battleUI, memberIndex);
        Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleUI, memberIndex);
        if (panel) {
            GameObject* panelMember = gameState->GetPartyMemberByIndex(memberIndex);
            if (panelMember) {
                panel->statusFlags_28_ = *((Struct_ov023_021f2a48_2*)panelMember)->pStatus_130_;
            }
        }
        if (arg0 >= 0) {
            Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleUI, memberIndex);
            if (panel) {
                panel->unknown_10_[panel->windowStackTop_18_] = 100;
                panel->unknown_24_0_ = 0;
            }
        }
        unsigned short zoneId = battleZone->currentZoneID_0_;
        GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
        if (member) {
            member->obj3D_.MakeHidden();
            member->obj3D_.SetField06(zoneId);
            memset(&battleStates[memberIndex], 0, sizeof(Struct_ov026_021dce34_3));
            SetCombatantBattleState_02049c88(member, &battleStates[memberIndex]);
            SetBattleCommand_02053da0((char*)member, (Struct_02053da0*)&battleCommands[memberIndex]);
            func_0208936c((char*)member->currentStats_, (char*)((Struct_ov023_021f2a48_2*)member)->pStatus_130_, (char*)member->baseStats_);
            FillPartyMemberPanel_ov026_021dc8fc(battleScene, battle, battleSetup, battleUI, skillTable, spellTable, memberIndex);
            StopGesture_020531f0(member);
            StopLadderAction_02039d84((Struct_02039d84*)member);
            ((Struct_ov023_021f2a48_2*)member)->unknown_c1_.unknown_0_0_ |= 3;
            ((Struct_ov023_021f2a48_2*)member)->isInBattle_c2_5_ = 1;
            ResumeMovementUpdate_02033fdc((Struct_02033fdc*)member);
            SetMotion_02033b88((Struct_02010604*)member, 0);
            ClearPitfallTime_0203409c((unsigned char*)member);
            member->obj3D_.SetInheritedAlpha(0x1f);
            ClearFadeInOnMove_02039d58((unsigned char*)member);
            if (!(*((Struct_ov023_021f2a48_2*)member)->pStatus_130_ & 1)) {
                if (((Struct_ov023_021f2a48_2*)member)->unknown_18c_ & 1) {
                    ((Struct_ov023_021f2a48_2*)member)->unknown_18c_ &= ~1;
                }
            }
            if (*((Struct_ov023_021f2a48_2*)member)->pStatus_130_ & 1) {
                if (!(((Struct_ov023_021f2a48_2*)member)->unknown_18c_ & 1)) {
                    ((Struct_ov023_021f2a48_2*)member)->unknown_18c_ |= 1;
                }
            }
            fieldPositions[memberIndex].unknown_0_ = member->obj3D_.position_;
            fieldPositions[memberIndex].unknown_c_ = member->obj3D_.rotation_.y;
            hasAddedMember = 1;
            func_ov000_02168644((char*)battleScene, memberIndex);
            func_02039894((unsigned char*)member);
            func_ov000_02167fb0(battleScene, member);
            if (member->obj3D_.unknown_4_ == 0 && IsLocalWirelessGuest_0202c540(wireless)) {
                SyncDayTimerWithHost_ov017_0219c774(battleZone->unknown_8_, 0, 0);
            }
        }
        AttachPartyMemberWeapon_ov017_021917f0(memberIndex, 1);
        memberIndex = func_ov000_0215fad4(battle);
    }
    if (hasAddedMember) {
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x80000000);
        ArrangePartyLineup_ov000_021675a0(battleScene);
        MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
        TurnEnemiesTowardCamera_ov026_021daec8(battle, battleCamera, 0);
        if (battle->turnCount_8e20_ == 0) {
            PlacePartyInFormation_ov000_021676a8(battleScene);
        }
        PositionPartyMemberPanels_ov000_02174b14(battleUI);
        PositionPanelMenuWindows_ov000_0217a8f4(battleUI);
        if (IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleSetup)) {
            unsigned char activeMemberMask = 0;
            unsigned char livingEnemyMask = 0;
            int memberCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 4, 0);
            int i;
            for (i = 0; i < memberCount; i++) {
                GameObject* member = gameState->GetCombatantByIndex(combatantIndices[i]);
                if (member && ((Struct_ov023_021f2a48_2*)member)->motion_be_ != 4 && ((Struct_ov023_021f2a48_2*)member)->motion_be_ != 6) {
                    activeMemberMask |= 1 << i;
                }
            }
            for (i = 0; i < 8; i++) {
                GameObject* enemy = gameState->GetCombatantByIndex(i + 0xc0);
                if (enemy && enemy->obj3D_.IsVisible() && !IsDead_02010088((Struct_02010088*)enemy) &&
                    !func_ov026_021dd3c4((Struct_ov026_021d8ba0_10*)enemy)) {
                    livingEnemyMask |= 1 << i;
                }
            }
            joinPacket.fieldMonsterId_0_ = battleSetup->fieldMonsterId_8_;
            joinPacket.livingEnemyMask_b_ = livingEnemyMask;
            joinPacket.activeMemberMask_a_ = activeMemberMask;
            joinPacket.unknown_4_ = arg0;
            joinPacket.surpriseSide_c_ = battleSetup->surpriseSide_35_;
            joinPacket.scriptedBattleId_e_ = battleSetup->scriptedBattleId_c_;
            for (int j = 0; j < 4; j++) {
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, j)) {
                    joinPacket.battleMemberMask_8_ |= 1 << j;
                } else {
                    joinPacket.battleMemberMask_8_ &= ~(1 << j);
                }
            }
            joinPacket.ownerObjectIndex_9_ = battleSetup->unknown_2a_;
            joinPacket.battleZoneId_2_ = battleSetup->battleZoneId_2_;
            func_ov017_021cbc48(&joinPacket);
            SendBattleState_ov017_021cdf80((char*)battle, 1);
            SendPartyTacticsAndPositions_ov017_021c847c();
            if (battleSetup->surpriseSide_35_ == 2) {
                func_ov000_0217fcc4(battleUI, -1);
            }
        }
    }
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0) {
            func_ov000_02181364(battleUI);
            func_ov000_0217fcc4(battleUI, -1);
            func_ov000_021816e8(battleUI, -1);
            func_ov000_02181694(battleUI, 0);
        } else {
            for (int i = 1; i < 4; i++) {
                Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleUI, i);
                if (panel != 0) {
                    func_ov000_0217f5d0(panel);
                    panel->unknown_10_[panel->windowStackTop_18_] = 100;
                }
            }
        }
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
