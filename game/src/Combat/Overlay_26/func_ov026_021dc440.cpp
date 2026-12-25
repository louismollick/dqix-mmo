#include <globaldefs.h>
#include <GameState/GameState.h>
#include "GameState/Field3b0.h"
#include <Filesystem/BackgroundLoader.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
void* LoadFileIntoMemory(const char* path, void* buffer, unsigned int* outLength);
#include <Filesystem/GPC.h>
#include <Memory/SafeAllocator.h>
#include <NitroSDK/Matrix.h>
#include <World/Object3D.h>
#include <std_library_functions.h>
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

#if defined(jpn)
struct BattleScene_ov000_02160da0 { char unknown_0_[0x7902]; signed char unknown_7712_; };
#else
struct BattleScene_ov000_02160da0 { char unknown_0_[0x7712]; signed char unknown_7712_; };
#endif

void ZeroInitGPCPointer(GPCFile**);
void ZeroDestroyGPCPointer(GPCFile**);
struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);
struct BoneCamera_0204a120;
extern "C" void InitBoneCamera_0204a120(struct BoneCamera_0204a120* camera);
struct BoneCamera_0204a3f0_2;
struct Struct_0204a3f0;
extern "C" void SetBoneCameraObject_0204a3f0(struct BoneCamera_0204a3f0_2* camera, struct Struct_0204a3f0* trackedObject);
extern "C" void SetBoneCameraEyeBone_0204a440(char* camera, const char* boneName);
extern "C" void SetBoneCameraTargetBone_0204a464(char* camera, const char* boneName);
extern "C" void SetCamera_020100c4(GameState*, int);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" int CountPartyMembersInBattle_020a35f8(unsigned char*);
extern "C" void FormatPartyMemberAnimationName_02072c9c(int, char*);
struct Struct_02040774_2;
extern "C" void SetObject3DPosition_020407b4(struct Struct_02040774_2*, int, int, int);
struct GameResources;
void SetBrightness(struct GameResources*, int, int);
void SetMainBrightness(struct GameResources*, int, int);
extern "C" {
void SetObjectsVisibleBySelector_ov000_021626a0(BattleScene_ov000_02160da0*, int, int);
void func_ov000_021637fc(BattleScene_ov000_02160da0*, int);
void MoveAllCombatantsToLineupPositions_ov000_02167e6c(BattleScene_ov000_02160da0*);
int func_02032370(int);
}

#if defined(jpn)
#define data_ov026_021de6e8 data_ov026_021ded04
#endif
extern const char gCharacterAnimationArchivePath_ov026_021dee5c[];
extern const char gPartyLineupCameraFileName_ov026_021dee77[];
extern const char gCameraEyeBoneName_ov026_021dee84[];
extern const char gCameraTargetBoneName_ov026_021dee88[];
#if defined(jpn)
struct Struct_ov026_021de6a0_3 { unsigned char unknown_0_[2]; unsigned char firstAnimationDigit_4_; unsigned char terminator_5_; };
#else
struct Struct_ov026_021de6a0_3 { unsigned char unknown_0_[4]; unsigned char firstAnimationDigit_4_; unsigned char terminator_5_; };
#endif
extern const Struct_ov026_021de6a0_3 data_ov026_021de6a0;
struct Struct_ov026_021de6e8 { int partySizeScales_0_[4]; };
struct Struct_ov026_021dc440 { signed char animationName_0_[2]; };
extern const Struct_ov026_021de6e8 data_ov026_021de6e8;
extern const char gPartyLineupPositionFileName_ov026_021dee8f[];
struct Struct_ov026_021d8ba0_3 {
    char unknown_0_[8][3];
    int loadTaskId_18_;
    const char* boneNames_1c_[8];
};
#if defined(jpn)
struct Struct_ov026_021dedac { const char* boneNames_1c_[8]; };
#define _ZZ23inline_ov026_021d8ba0_2vE1s data_ov026_021dedac
extern "C" Struct_ov026_021dedac _ZZ23inline_ov026_021d8ba0_2vE1s;
#else
extern "C" Struct_ov026_021d8ba0_3 _ZZ23inline_ov026_021d8ba0_2vE1s;
#endif
extern const char gCompanionStartAnimationPath_ov026_021dee9c[];
extern const char gCharacterStartAnimationFileNameFormat_ov026_021deeb5[];

// USA: LoadPartyLineupScene_ov026_021dc440
extern "C" ARM void LoadPartyLineupScene_ov026_021dc440(SafeAllocator* allocator, BattleScene_ov000_02160da0* battleScene, void* battle, unsigned char* battleSetup, const char* animationName) {
    GPCReadPair reader;
    unsigned int fileSize;
    char path[0x50];
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    int sequenceStep = battleScene->unknown_7712_;
    SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 1);
    SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x27, 0);
    MoveAllCombatantsToLineupPositions_ov000_02167e6c(battleScene);
    if (sequenceStep != 5) allocator->Reset();
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    GPCReadPair* pair = &reader;
    unsigned char* outputBuffer = g_fileScratchSpace;
    unsigned int outputCapacity = 0x30000;
    ZeroInitGPCPointer(&pair->pGPCFile);
    pair->ZeroInitializeMachine();
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&reader.pGPCFile, &reader.machine, gCharacterAnimationArchivePath_ov026_021dee5c, outputBuffer, &fileSize, outputCapacity, false, 0)) {
        outputBuffer += fileSize;
        outputCapacity -= fileSize;
        if (DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &fileSize, outputCapacity, gPartyLineupCameraFileName_ov026_021dee77)) {
            Object3D* cameraObject = (Object3D*)allocator->Allocate(0xac);
            if (cameraObject) {
                cameraObject->Initialize();
                ObjectArchiveLoadInfo loadInfo;
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                loadInfo.unk_8 = fileSize;
                loadInfo.unk_10 = 1;
                loadInfo.allocator = allocator;
                loadInfo.fileData = outputBuffer;
                cameraObject->LoadFromCHRArchive(&loadInfo);
                char* camera = (char*)allocator->Allocate(0x268);
                if (camera) {
                    InitBoneCamera_0204a120((BoneCamera_0204a120*)camera);
                    SetBoneCameraObject_0204a3f0((BoneCamera_0204a3f0_2*)camera, (Struct_0204a3f0*)cameraObject);
                    SetBoneCameraEyeBone_0204a440(camera, gCameraEyeBoneName_ov026_021dee84);
                    SetBoneCameraTargetBone_0204a464(camera, gCameraTargetBoneName_ov026_021dee88);
                    SetCamera_020100c4(gameState, (int)camera);
                    Struct_ov026_021dc440 randomAnimationName;
                    randomAnimationName.animationName_0_[0] = data_ov026_021de6a0.firstAnimationDigit_4_;
                    randomAnimationName.animationName_0_[1] = data_ov026_021de6a0.terminator_5_;
                    if (!animationName) {
                        randomAnimationName.animationName_0_[0] += func_02032370(3);
                        animationName = (const char*)randomAnimationName.animationName_0_;
                    }
                    cameraObject->MaybeSetRegularAnimation(animationName, 1);
                    Struct_ov026_021de6e8 partySizeScales = data_ov026_021de6e8;
                    int baseScale = 0x10a;
                    int partySizeScale = partySizeScales.partySizeScales_0_[CountPartyMembersInBattle_020a35f8(battleSetup) - 1];
                    int horizontalScale = FIX32_MULTIPLY(baseScale, partySizeScale);
                    cameraObject->SetScale(horizontalScale, baseScale, horizontalScale);
                    int partySizeScaleSquared = FIX32_MULTIPLY(partySizeScale, partySizeScale);
                    int partySizeScaleCubed = FIX32_MULTIPLY(partySizeScaleSquared, partySizeScale);
                    SetObject3DPosition_020407b4((Struct_02040774_2*)cameraObject, 0, 0xcc, -partySizeScaleCubed);
                }
            }
        }
        if (DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &fileSize, outputCapacity, gPartyLineupPositionFileName_ov026_021dee8f)) {
            Object3D* positionObject = (Object3D*)allocator->Allocate(0xac);
            if (positionObject) {
                positionObject->Initialize();
                ObjectArchiveLoadInfo loadInfo;
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                loadInfo.unk_8 = fileSize;
                loadInfo.unk_10 = 1;
                loadInfo.allocator = allocator;
                loadInfo.fileData = outputBuffer;
                positionObject->LoadFromCHRArchive(&loadInfo);
                SetObject3DPosition_020407b4((Struct_02040774_2*)positionObject, 0, 0xcc, 0);
                positionObject->SetScale(0x10a, 0x10a, 0x10a);
                Model3D* model = positionObject->pModel_;
                Object3D::TrackedBoneMatrix* trackedBones = (Object3D::TrackedBoneMatrix*)allocator->Allocate(0x1c0);
                if (trackedBones && model) {
                    for (int i = 0; i < 8; ++i) {
                        int boneIndex = model->GetBoneIndex(_ZZ23inline_ov026_021d8ba0_2vE1s.boneNames_1c_[i]);
                        trackedBones[i].boneIndex = boneIndex;
                        positionObject->TrackBone(&trackedBones[i]);
                    }
                }
                positionObject->EnableBoneTracking();
                SetGameObjectByIndex_0200fd38(gameState, 0xcf, (GameObject*)positionObject);
            }
        }
        for (int i = 0; i < 4; ++i) {
            if (IsPartyMemberInBattle_020a35e0(battleSetup, i)) {
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (partyMemberBase) {
                    char memberAnimationName[0x14];
                    FormatPartyMemberAnimationName_02072c9c(i, memberAnimationName);
#if defined(jpn)
                    enum { Enum_ov026_021dc440_452 = 0x1b8 };
#else
                    enum { Enum_ov026_021dc440_452 = 0x1c4 };
#endif
                    if (*(int*)((char*)partyMemberBase + Enum_ov026_021dc440_452)) {
                        sprintf(path, gCompanionStartAnimationPath_ov026_021dee9c);
                        LoadFileIntoMemory(path, g_fileScratchSpace, &fileSize);
                        outputBuffer = g_fileScratchSpace;
                    } else {
                        sprintf(path, gCharacterStartAnimationFileNameFormat_ov026_021deeb5, memberAnimationName);
                        DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &fileSize, outputCapacity, path);
                    }
                    if (fileSize) {
                        ObjectArchiveLoadInfo loadInfo;
                        ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                        loadInfo.unk_10 = 1;
                        loadInfo.packageID = 3;
                        loadInfo.unk_8 = fileSize;
                        loadInfo.allocator = allocator;
                        loadInfo.fileData = outputBuffer;
                        partyMemberBase->obj3D_.LoadFromCCHROrCMOTArchive(&loadInfo, 0);
                        func_ov000_021637fc(battleScene, i);
                    }
                }
            }
        }
        reader.Reset();
    }
    BackgroundLoader::RemoveLockGlobal();
    if (sequenceStep == 5) SetBrightness(gameResources, 0, 0xf);
    else SetMainBrightness(gameResources, 0, 0xf);
    reader.Reset();
    ZeroDestroyGPCPointer(&reader.pGPCFile);
}
