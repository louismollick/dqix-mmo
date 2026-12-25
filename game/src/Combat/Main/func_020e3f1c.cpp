#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

struct Struct_020e3f1c_5 {
#if defined(jpn)
    char unknown_0_[0x240c];
#else
    char unknown1_0_[0x23ec];
#endif
    ActiveGrottoClass grotto_23ec_;
};

struct Struct_020e3f1c_6 {
    unsigned char unknown_0_0_ : 2;
    unsigned char unknown_0_2_ : 6;
};

struct Struct_020e3f1c_7 {
#if defined(jpn)
    const char* unknown_0_;
    char unknown_4_[0x10 - 0x4];
#else
    char unknown1_0_[0x10];
#endif
    unsigned short unknown_10_;
};

struct Struct_020e3f1c_8 {
    char unknown_0_[0x44];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0xb2 - 0x50];
    short moveSpeed_b2_;
    char unknown_b4_[0xc1 - 0xb4];
    struct Struct_020e3f1c_6 unknown_c1_;
    char unknown_c2_[0x134 - 0xc2];
    char* pBaseStats_134_;
    char unknown_138_[0x17d - 0x138];
    unsigned char monsterFlags_17d_;
    char unknown_17e_[0x180 - 0x17e];
    struct Struct_020e3f1c_7* pMonsterData_180_;
};

struct Struct_020e3f1c {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_020e3f1c_2 {
    char unknown_0_[0x10];
    struct Struct_ov009_0218aa28 target_10_;
};

struct Struct_020e3f1c_3 {
#if defined(jpn)
    char unknown_0_[0x868];
    int isOpen_998_;
    int textSoundType_99c_;
    char unknown_870_[0x17e2 - 0x870];
#else
    char unknown1_0_[0x998];
    int isOpen_998_;
    int textSoundType_99c_;
    char unknown_9a0_[0x19b2 - 0x9a0];
#endif
    unsigned char hasTextSound_19b2_;
};

struct Struct_020e3f1c_4 {
    char unknown_0_[0x8];
    unsigned short monsterObjectIndex_8_;
    unsigned char step_a_;
    char unknown_b_;
    short loadTaskId_c_;
    unsigned char cameraMode_e_;
};

struct FieldMonster_02076a8c_2;
struct Struct_02010604;
struct Struct_02018300_3;
struct Struct_020338d4;
struct Camera_0202e6a8;
struct Camera_0202e5c0;
struct Struct_0202ea4c;
struct TimedMessageQueue_020d7aa0_2;
struct Struct_02046574_2;
struct Struct_0201099c_3;

extern "C" struct Struct_020e3f1c_3* GetMessageWindow_020421a0();
extern "C" struct Struct_020e3f1c_5* GetZone3D_02012fe4();
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void func_020e4524(char* arg0);
extern "C" void EndGrottoBossIntroTask_ov004_0216fa48(void* task);
extern "C" void UpdateFieldMonster_02076b58(struct FieldMonster_02076a8c_2* monster);
extern "C" void* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void SetMotion_02033b88(struct Struct_02010604* object, int motion);
extern "C" void UpdateFieldPartyMember_02037d88(GameObject* partyMember);
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void StopGesture_020531f0(GameObject* gameObject);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" int GetFollowLineIndex_02039874(void* object);
extern "C" void FacePositionInstantly_020338d4(struct Struct_020338d4* object, struct Struct_ov009_0218aa28* targetPosition);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);
extern "C" void FacePosition_020338b0(unsigned char* object, int targetPosition);
extern "C" void SetCameraYaw_0202e6a8(struct Camera_0202e6a8* camera, int yaw);
extern "C" int GetCameraDistance_0202e800(void* camera);
extern "C" void SetCameraEye_0202e5c0(struct Camera_0202e5c0* camera, int x, int y, int z);
extern "C" void ComputeCameraOrbit_0202ea4c(struct Struct_0202ea4c* camera);
extern "C" void UpdateCamera_0202e0a4(struct Struct_020e3f1c_2* camera);
extern "C" struct TimedMessageQueue_020d7aa0_2* GetTimedMessageQueue_020d7a50();
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);
extern "C" void SendPartyPositions_ov017_021c3e18(int isMoveInstant);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2);
#else
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2, int arg3);
#endif
extern "C" void CloseMessageWindow_02043124(void* window);

extern AllocatorUnion gMainHeap_02114e20;
#if defined(jpn)
struct StringList_020727d8 {
    void* unknown_0_;
    void* unknown_4_;
};
struct StringList_02072a68_2;
#include "Filesystem/FileIO.h"
extern "C" int CompareStrings_020d3018(const char* left, const char* right);
extern "C" void ResetStringList_020727d8(struct StringList_020727d8* stringList);
extern "C" void LoadStringList_020728ac(void* stringList, void* allocator, void* scriptData, int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern const char data_020f2e30[];
extern const char data_020f2e3b[];
extern const char data_020f2e4d[];
#else
extern const char data_020f2cd4[];
extern const char data_020f2ce4[];
#endif

static inline int inline_02061c04_5(int arg0, int arg1) {
    return (int)(((long long)arg0 * arg1 + 0x800) >> 12);
}

// USA: UpdateGrottoBossIntro_020e3f1c
extern "C" ARM void UpdateGrottoBossIntro_020e3f1c(struct Struct_020e3f1c_4* task) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    GameState* gameState = GameState::GetInstance();
    struct Struct_020e3f1c_3* messageWindow = GetMessageWindow_020421a0();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    ActiveGrottoClass* grotto = &GetZone3D_02012fe4()->grotto_23ec_;
    struct Struct_020e3f1c_2* camera = (struct Struct_020e3f1c_2*)GetFollowCamera_020100f8((char*)gameState);
    struct Struct_020e3f1c_8* currentLeader = (struct Struct_020e3f1c_8*)gameState->GetUnknownGameObject();
    GameResources* resources = GetGameResources();

    if (IsLocalWirelessHostDisconnected_ov017_021959b4()) {
        func_020e4524((char*)task);
        return;
    }

    short stringId = -1;
    if (grotto != NULL) {
        DetailedTreasureMapData* treasureMap = grotto->GetDetailedData();
        if (treasureMap != NULL) {
            if (treasureMap->mapType_ == 1) {
                stringId = treasureMap->regular_.bossMonsterID_;
            } else if (treasureMap->mapType_ == 2) {
                stringId = treasureMap->legacy_.bossMonsterID_;
            }
        }
    }

    struct Struct_020e3f1c_8* monster = (struct Struct_020e3f1c_8*)gameState->GetMaybeFieldMonsterByIndex(task->monsterObjectIndex_8_);
    if (monster == NULL) {
        EndGrottoBossIntroTask_ov004_0216fa48(task);
        return;
    }
    UpdateFieldMonster_02076b58((struct FieldMonster_02076a8c_2*)monster);
    SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 2);

    int i;
    for (i = 0; i < 4; i++) {
        GameObject* object = gameState->GetPartyMemberByIndex(i);
        if (object != NULL) {
            object->obj3D_.EnableFlag(0x1000000);
            object->obj3D_.DisableFlag(0x1020);
            ((struct Struct_020e3f1c_8*)object)->unknown_c1_.unknown_0_0_ |= 2;
            if (((struct Struct_020e3f1c_8*)object)->moveSpeed_b2_ > 0) {
                SetMotion_02033b88((struct Struct_02010604*)object, 1);
            } else {
                SetMotion_02033b88((struct Struct_02010604*)object, 0);
            }
            UpdateFieldPartyMember_02037d88(object);
        }
    }

    if (task->step_a_ == 0) {
        if (currentLeader != NULL) {
            DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
            currentLeader->moveSpeed_b2_ = 0;
        }
        for (int i = 0; i < 4; i++) {
            GameObject* gameObject = gameState->GetPartyMemberByIndex(i);
            if (gameObject != NULL) {
                StopGesture_020531f0(gameObject);
            }
        }
        DisableCameraTurning_020a27b8((unsigned char*)camera);
        SetMainBrightness(resources, -16, 0x1e);
#if defined(jpn)
        if (CompareStrings_020d3018(monster->pMonsterData_180_->unknown_0_, data_020f2e30) == 0) {
#else
        if (monster->pMonsterData_180_->unknown_10_ == 0x133) {
#endif
            task->cameraMode_e_ = 2;
        } else if (monster->monsterFlags_17d_ & 4) {
            task->cameraMode_e_ = 1;
        }
        task->step_a_ = 1;
    } else if (task->step_a_ == 1) {
        if (IsMainBrightnessTransitionActive(resources)) {
            return;
        }
        struct Struct_ov009_0218aa28 position = monster->position_44_;
        struct Struct_020e3f1c* party = (struct Struct_020e3f1c*)GetParty_02010828(gameState);
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            struct Struct_020e3f1c_8* object = (struct Struct_020e3f1c_8*)gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]);
            if (object != NULL) {
                if (GetFollowLineIndex_02039874(object) > 0) {
                    ((GameObject*)object)->obj3D_.SetInheritedAlpha(0);
                }
                object->position_44_.unknown_0_ = position.unknown_0_;
                object->position_44_.unknown_4_ = position.unknown_4_;
                object->position_44_.unknown_8_ = position.unknown_8_ + 0x3000;
                FacePositionInstantly_020338d4((struct Struct_020338d4*)object, &monster->position_44_);
                ResetFollowTrail_02039d24((unsigned char*)object);
            }
        }
        FacePosition_020338b0((unsigned char*)monster, (int)&currentLeader->position_44_);
        SetCameraYaw_0202e6a8((struct Camera_0202e6a8*)camera, 0);
        int distance = GetCameraDistance_0202e800(camera);
        struct Struct_ov009_0218aa28 target = camera->target_10_;
        if (task->cameraMode_e_ == 1) {
            int zOffset = inline_02061c04_5(distance, 0xddb);
            int yOffset = inline_02061c04_5(distance, 0x599);
            SetCameraEye_0202e5c0((struct Camera_0202e5c0*)camera, target.unknown_0_, target.unknown_4_ + yOffset, target.unknown_8_ + zOffset);
            ComputeCameraOrbit_0202ea4c((struct Struct_0202ea4c*)camera);
        } else if (task->cameraMode_e_ == 2) {
            SetCameraEye_0202e5c0((struct Camera_0202e5c0*)camera, target.unknown_0_, target.unknown_4_ + 0x2000, target.unknown_8_ + 0xd800);
            ComputeCameraOrbit_0202ea4c((struct Struct_0202ea4c*)camera);
        }
        UpdateCamera_0202e0a4(camera);
        ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
        RequestFontLoad_02094b34(fontLoader, 0x74, 0x20e, 0, 0);
        SendPartyPositions_ov017_021c3e18(0);
        task->step_a_ = 2;
    } else if (task->step_a_ == 2) {
        SetMainBrightness(resources, 0, 0x3c);
        task->step_a_ = 3;
    } else if (task->step_a_ == 3) {
        if (IsMainBrightnessTransitionActive(resources)) {
            return;
        }
        if (!UpdateFontLoad_02094b4c(fontLoader)) {
            return;
        }
#if defined(jpn)
        task->loadTaskId_c_ = loader->QueueLoadFile(data_020f2e3b, NULL);
#else
        char innerFile[16];
        sprintf(innerFile, data_020f2cd4, stringId);
        task->loadTaskId_c_ = loader->QueueLoadFileInGP2(data_020f2ce4, innerFile, NULL);
#endif
        task->step_a_ = 4;
    } else if (task->step_a_ == 4) {
        if (!loader->GetTaskStatus(task->loadTaskId_c_)) {
            return;
        }
        if (loader->GetDetailedTaskStatus(task->loadTaskId_c_) != 2) {
            EndGrottoBossIntroTask_ov004_0216fa48(task);
            return;
        }
        void* fileData;
        unsigned int fileSize;
        loader->GetLoadedFileByID(task->loadTaskId_c_, &fileData, &fileSize);
        if (fileData == NULL) {
            EndGrottoBossIntroTask_ov004_0216fa48(task);
            return;
        }
#if defined(jpn)
        char var26[16];
        sprintf(var26, data_020f2e4d, stringId);
        const void* var27 = NULL;
        unsigned int var28 = 0;
        if (!GetFileInNarc(fileData, var26, &var27, &var28, 0)) {
            return;
        }
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x400);
        if (bufferStart == NULL) {
            EndGrottoBossIntroTask_ov004_0216fa48(task);
            return;
        }
        SafeAllocator allocator;
        allocator.CreateTypeA(bufferStart, 0x400);
        struct StringList_020727d8 var29;
        ResetStringList_020727d8(&var29);
        LoadStringList_020728ac(&var29, &allocator, (void*)var27, var28, 0, 0, 0);
        loader->RemoveTask(task->loadTaskId_c_);
        task->loadTaskId_c_ = -1;
        void* text = FindStringInList_02072a68((struct StringList_02072a68_2*)&var29, stringId);
#else
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x500);
        if (bufferStart == NULL) {
            EndGrottoBossIntroTask_ov004_0216fa48(task);
            return;
        }
        SafeAllocator allocator;
        allocator.CreateTypeA(bufferStart, 0x500);
        StringList stringList;
        stringList.Reset();
        stringList.LoadFromMemory((SafeAllocator*)(&allocator), (const void*)(fileData), fileSize);
        loader->RemoveTask(task->loadTaskId_c_);
        task->loadTaskId_c_ = -1;
        void* text = (void*)((int)stringList.GetString(stringId));
#endif
        if (text == NULL) {
            allocator.Destroy();
            func_02012da4(&gMainHeap_02114e20, bufferStart);
            EndGrottoBossIntroTask_ov004_0216fa48(task);
            return;
        }
        messageWindow->hasTextSound_19b2_ = 1;
        messageWindow->textSoundType_99c_ = 1;
        SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, currentLeader->pBaseStats_134_);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, text, 0);
#else
        StartMessage_0204500c(messageWindow, text, 0, 0xe3);
#endif
        messageWindow->isOpen_998_ = 1;
        allocator.Destroy();
        func_02012da4(&gMainHeap_02114e20, bufferStart);
        task->step_a_ = 5;
    } else if (task->step_a_ == 5) {
        messageWindow->textSoundType_99c_ = 1;
        if (messageWindow->isOpen_998_ == 0) {
            messageWindow->textSoundType_99c_ = 0;
            CloseMessageWindow_02043124(messageWindow);
            EndGrottoBossIntroTask_ov004_0216fa48(task);
        }
    }
}
