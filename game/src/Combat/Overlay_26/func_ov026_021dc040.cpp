#include <globaldefs.h>
#include <GameState/GameState.h>
#include "GameState/Field3b0.h"
#include <Graphics/Vector.h>
#include <Memory/SafeAllocator.h>
#include <std_library_functions.h>

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov000_02161e30;
struct Struct_ov000_0217e870_2;
struct Struct_0204a438;
struct Struct_02033834;
struct Struct_02010604;
struct Struct_02012050;
struct Struct_ov026_021daec8;
#if defined(jpn)
struct BattleScene_ov000_02160da0 { char unknown_0_[0x7902]; signed char unknown_7712_; };
#else
struct BattleScene_ov000_02160da0 { char unknown_0_[0x7712]; signed char unknown_7712_; };
#endif

struct Struct_ov026_021dc040 {
    char unknown_0_[0x3c];
    unsigned int unknown_3c_0_ : 30;
    unsigned int unknown_3f_6_ : 1;
    unsigned int unknown_3f_7_ : 1;
    unsigned short inline_ov026_021dc040() { return unknown_3f_6_; }
};
extern "C" Object3D* GetBoneCameraObject_0204a438(Struct_0204a438*);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void SetCamera_020100c4(GameState*, int);
extern "C" void func_ov000_0216118c(void*, int);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char*);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState*, int);
extern "C" void func_02012050(Struct_02012050*);
extern "C" {
int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov000_02161e30*, short*, int, int);
int GetBattleCamera_ov000_02160f14(BattleScene_ov000_02160da0*);
void TurnEnemiesTowardCamera_ov026_021daec8(Struct_ov000_02161e30*, Struct_ov026_021daec8*, int);
void SetObjectsVisibleBySelector_ov000_021626a0(BattleScene_ov000_02160da0*, int, int);
void __clear(void*, int);
}
struct Struct_ov026_021de6a0_2 { signed char rowLetters_0_[2]; };
extern const Struct_ov026_021de6a0_2 data_ov026_021de6a0;
extern const char gMemberPositionBoneNameFormat_ov026_021dee57[];

// USA: UpdatePartyLineupScene_ov026_021dc040
extern "C" ARM int UpdatePartyLineupScene_ov026_021dc040(SafeAllocator* allocator, BattleScene_ov000_02160da0* battleScene, Struct_ov000_02161e30* battle, Struct_ov000_0217e870_2* battleSetup) {
    GameState* gameState = GameState::GetInstance();
    Struct_0204a438* camera = (Struct_0204a438*)func_020100bc(gameState);
    if (!camera) return 1;
    Object3D* cameraObject = GetBoneCameraObject_0204a438(camera);
    if (!cameraObject) return 1;
    GameObject* positionObject = gameState->GetGameObjectByIndex(0xcf);
    if (!positionObject) return 1;
    positionObject->obj3D_.MaybeUpdateBonePositions();
    Model3D* model = positionObject->obj3D_.pModel_;
    if (model) {
        short partyIndices[4];
        int partyCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, partyIndices, 4, 0);
        if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle)) partyCount = 1;
        if (partyCount > 0) {
            Vector3fix averagePosition = {};
            int rowCounts[2] = {};
            for (int i = 0; i < partyCount; ++i) {
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, partyIndices[i])) {
                    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyIndices[i]);
                    if (partyMemberBase && partyMemberBase->obj3D_.pModel_) {
                        Struct_ov026_021dc040* baseStats = (Struct_ov026_021dc040*)partyMemberBase->baseStats_;
                        ++rowCounts[baseStats->inline_ov026_021dc040()];
                        Struct_ov026_021de6a0_2 rowLetters = data_ov026_021de6a0;
                        char boneName[6];
                        int rowIndex = ((Struct_ov026_021dc040*)partyMemberBase->baseStats_)->inline_ov026_021dc040();
                        sprintf(boneName, gMemberPositionBoneNameFormat_ov026_021dee57, rowLetters.rowLetters_0_[rowIndex], rowCounts[rowIndex]);
                        Object3D::TrackedBoneMatrix* trackedBone = positionObject->obj3D_.GetTrackedBoneMatrix(model->GetBoneIndex(boneName));
                        if (trackedBone) {
                            Vector3fix position;
                            position.x = trackedBone->matrix.translation.x;
                            position.y = trackedBone->matrix.translation.y;
                            position.z = trackedBone->matrix.translation.z;
                            Vector3fixMultiplyScalar(&position, 266, &position);
                            partyMemberBase->obj3D_.position_ = position;
                            SetFacingInstantly_02033874((Struct_02033834*)partyMemberBase, fix32_Atan2(trackedBone->matrix.rotation.rows[2].x, trackedBone->matrix.rotation.rows[2].z));
                            Vector3fix_Add(&averagePosition, &position, &averagePosition);
                        }
                    }
                }
            }
            Vector3fixMultiplyScalar(&averagePosition, (int)(4096.0f * (1.0f / (float)partyCount)), &averagePosition);
            int offsetX = -averagePosition.x;
            for (int i = 0; i < partyCount; ++i) {
                if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, partyIndices[i])) {
                    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyIndices[i]);
                    if (partyMemberBase) {
                        Vector3fix position = partyMemberBase->obj3D_.position_;
                        position.x += offsetX;
                        position.y = 204;
                        partyMemberBase->obj3D_.position_ = position;
                    }
                }
            }
        }
    }
    if (battleScene->unknown_7712_ == 0 && !cameraObject->HasAnimationStopped()) return 0;
    if (battleScene->unknown_7712_ != 6) {
        for (int i = 0; i < 4; ++i) {
            if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, i)) {
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (partyMemberBase) {
                    partyMemberBase->obj3D_.RemoveAnimationPackageByID(3);
                    SetMotion_02033b88((Struct_02010604*)partyMemberBase, 0);
                    SetFacingInstantly_02033874((Struct_02033834*)partyMemberBase, 0x3244);
                }
            }
        }
        SetCamera_020100c4(gameState, GetBattleCamera_ov000_02160f14(battleScene));
        func_ov000_0216118c(battleScene, 1);
        MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
        TurnEnemiesTowardCamera_ov026_021daec8(battle, (Struct_ov026_021daec8*)GetBattleCamera_ov000_02160f14(battleScene), 1);
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 0);
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x27, 1);
        allocator->Reset();
        ClearGameObjectByIndex_0200fd48(gameState, 0xcf);
        func_02012050((Struct_02012050*)gameState);
    }
    return 1;
}
