#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

struct Struct_ov017_021b2fac {
    char unknown_0_[1];
    unsigned char isFinished_1_;
    char unknown_2_[6];
    short memberIndex_8_;
    signed char step_a_;
    unsigned char loadFlags_b_;
    char unknown_c_[4];
    int loadTaskId_10_;
};

struct Struct_ov017_021b2fac_2 {
    char unknown_0_[0x56b];
    unsigned char npcCompanionKind_56b_0_ : 4;
    unsigned char : 4;
};

struct Struct_ov017_021b2fac_3 {
    char unknown_0_[0xcc];
    char modelTextureArena_cc_[1];
};

struct Struct_ov017_021b2fac_4 {
    char unknown_0_[4];
    short objectIndex_4_;
    char unknown_6_[0x9c - 6];
    unsigned short tintColor_9c_;
#if defined(jpn)
    char unknown_9e_[0x144 - 0x9e];
#else
    char unknown1_9e_[0x150 - 0x9e];
#endif
    struct Struct_ov017_021b2fac_2* pPartyMemberData_150_;
    struct Struct_ov017_021b2fac_3* pModelMemory_154_;
    char unknown_158_[0x1c4 - 0x158];
    unsigned char* pNPCCompanionRecord_1c4_;
};

extern "C" void func_ov017_021b33d8(void* arg0);
extern "C" int func_ov017_021b3444(struct Struct_ov017_021b2fac* arg0);
extern "C" int QueuePartyMemberModelFiles_ov017_021b38c8(struct Struct_ov017_021b2fac* task);
extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);
extern "C" int LoadPartyMemberEquipmentData_ov017_021b3560(struct Struct_ov017_021b2fac* task);
extern "C" void func_ov017_021b3678(struct Struct_ov017_021b2fac* arg0);
extern "C" int LoadPartyMemberItemBattleParams_ov017_021b3780(struct Struct_ov017_021b2fac* task);
extern "C" int ApplyLoadedPartyMemberModels_ov017_021b3e14(struct Struct_ov017_021b2fac* task);
extern "C" void TintPartyMemberPalettes_ov017_0218fcf8(int, int, int);
extern "C" void ClearNPCCompanionTable_020d3c08(char* companionTable);
struct Struct_020d3c28;
struct Struct_02013fb4;
extern "C" void func_020d3c84(Struct_020d3c28*, Struct_02013fb4*, int);
struct Struct_020d3d90;
extern "C" void* func_020d3d90(Struct_020d3d90*, int);
extern "C" void ApplyNPCCompanionRecord_ov017_02191508(int memberIndex, void* companionRecord);
struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(ObjectArchiveLoadInfo_0203d028_11*);
struct Struct_02010604;
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void SetFadeInOnMove_02039d48(unsigned char*);
extern "C" void RequestCombatantStatusLooks_ov017_02191fec(void* gameResources, int combatantIndex);

#if defined(jpn)
#define data_ov017_021d7a78 data_ov017_021d81c8
#define data_ov017_021d7a9c data_ov017_021d81dc
enum { Enum_ov017_021b2fac_184 = 0xa4, Enum_ov017_021b2fac_36 = 0x20, Enum_ov017_021b2fac_17 = 0xc };
#else
enum { Enum_ov017_021b2fac_184 = 0xb8, Enum_ov017_021b2fac_36 = 0x24, Enum_ov017_021b2fac_17 = 0x11 };
#endif
extern char data_ov017_021d7a78[];
extern char data_ov017_021d7a8c[];
extern char data_ov017_021d7a9c[];

// USA: UpdatePartyMemberModelLoadTask_ov017_021b2fac
// JPN: func_ov017_021b36bc
extern "C" ARM void UpdatePartyMemberModelLoadTask_ov017_021b2fac(struct Struct_ov017_021b2fac* task) {
    struct Struct_ov017_021b2fac_3* loadedModelMemory;
    void* tintResources;
    void* companionRecord;
    BackgroundLoader* loader;
    Struct_ov017_021b2fac_4* reloadedMemberBase;
    struct Struct_ov017_021b2fac_3* clearedModelMemory;
    unsigned char* attachedRecord;
    GameState* gameState;
    void* resources;
    Struct_ov017_021b2fac_4* partyMemberBase;
    SafeAllocator* archiveAllocator;
    void* companionRecordCopy;
    struct Struct_ov017_021b2fac_3* chrModelMemory;
    int npcCompanionKind;
    void* tableFileData;
    unsigned int tableFileSize;
    char companionTable[Enum_ov017_021b2fac_184];
    char chrPath[0x50];
    void* chrFileData;
    unsigned int chrFileSize;
    ObjectArchiveLoadInfo loadInfo;
    gameState = GameState::GetInstance();
    loader = BackgroundLoader::GetInstance();
    resources = GetGameResources();
    partyMemberBase = (Struct_ov017_021b2fac_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_8_);
    if (partyMemberBase == 0) {
        func_ov017_021b33d8(task);
        task->isFinished_1_ = 1;
        return;
    }
    if (task->step_a_ == 0) {
        int isNPCCompanion;
        if (partyMemberBase->pPartyMemberData_150_ != 0) {
            isNPCCompanion = partyMemberBase->pPartyMemberData_150_->npcCompanionKind_56b_0_ != 0;
        } else {
            isNPCCompanion = 0;
        }
        if (isNPCCompanion != 0) {
            ((Object3D*)partyMemberBase)->Destroy();
            clearedModelMemory = partyMemberBase->pModelMemory_154_;
            ((SafeAllocator*)((char*)clearedModelMemory + 4))->Reset();
            ((SafeAllocator*)((char*)clearedModelMemory + 0x18))->Reset();
#if defined(jpn)
            task->loadTaskId_10_ = loader->QueueLoadFile(data_ov017_021d7a78, 0);
#else
            task->loadTaskId_10_ = loader->QueueLoadFileInGP2(data_ov017_021d7a78, data_ov017_021d7a8c, 0);
#endif
            task->step_a_ = 4;
        } else if (func_ov017_021b3444(task) != 0) {
            task->step_a_ = 1;
        } else if (QueuePartyMemberModelFiles_ov017_021b38c8(task) != 0) {
            CalculatePartyMemberStats_02083e28(partyMemberBase->pPartyMemberData_150_, 0);
            task->step_a_ = 3;
        } else {
            task->isFinished_1_ = 1;
            return;
        }
        ((Object3D*)partyMemberBase)->EnableFlag(0x200);
        return;
    }
    if (task->step_a_ == 1) {
        if (LoadPartyMemberEquipmentData_ov017_021b3560(task) != 0) {
            task->step_a_ = 2;
            func_ov017_021b3678(task);
        }
        return;
    }
    if (task->step_a_ == 2) {
        if (LoadPartyMemberItemBattleParams_ov017_021b3780(task) != 0) {
            QueuePartyMemberModelFiles_ov017_021b38c8(task);
            task->step_a_ = 3;
        }
        return;
    }
    if (task->step_a_ == 3) {
        if (ApplyLoadedPartyMemberModels_ov017_021b3e14(task) != 0) {
            reloadedMemberBase = (Struct_ov017_021b2fac_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_8_);
            if (reloadedMemberBase->tintColor_9c_ != 0) {
                tintResources = GetGameResources();
                TintPartyMemberPalettes_ov017_0218fcf8((int)tintResources, task->memberIndex_8_, reloadedMemberBase->tintColor_9c_);
            }
            ((Object3D*)reloadedMemberBase)->DisableFlag(0x200);
            if (task->loadFlags_b_ & 8) {
                ((Object3D*)reloadedMemberBase)->MakeHidden();
                task->loadFlags_b_ &= ~8;
            }
            task->memberIndex_8_ = -1;
            task->isFinished_1_ = 1;
        }
        return;
    }
    if (task->step_a_ == 4) {
        if (loader->GetTaskStatus(task->loadTaskId_10_) != 0) {
            if (loader->GetDetailedTaskStatus(task->loadTaskId_10_) == 2) {
                loader->GetLoadedFileByID(task->loadTaskId_10_, &tableFileData, &tableFileSize);
                if (tableFileData != 0) {
                    ClearNPCCompanionTable_020d3c08(companionTable);
                    func_020d3c84((Struct_020d3c28*)companionTable, (Struct_02013fb4*)tableFileData, tableFileSize);
                    npcCompanionKind = partyMemberBase->pPartyMemberData_150_ != 0 ? partyMemberBase->pPartyMemberData_150_->npcCompanionKind_56b_0_ : 0;
                    companionRecord = func_020d3d90((Struct_020d3d90*)companionTable, npcCompanionKind);
                    companionRecordCopy = ((SafeAllocator*)((char*)partyMemberBase->pModelMemory_154_ + 0x18))->Allocate(Enum_ov017_021b2fac_36);
                    if (companionRecordCopy != 0) {
                        memcpy(companionRecordCopy, companionRecord, Enum_ov017_021b2fac_36);
                        partyMemberBase->pNPCCompanionRecord_1c4_ = (unsigned char*)companionRecordCopy;
                        ApplyNPCCompanionRecord_ov017_02191508(task->memberIndex_8_, companionRecordCopy);
                    }
                }
            }
            loader->RemoveTask(task->loadTaskId_10_);
            task->loadTaskId_10_ = -1;
            attachedRecord = partyMemberBase->pNPCCompanionRecord_1c4_;
            chrModelMemory = partyMemberBase->pModelMemory_154_;
            if (attachedRecord != 0) {
                sprintf(chrPath, data_ov017_021d7a9c, attachedRecord[Enum_ov017_021b2fac_17]);
                task->loadTaskId_10_ = loader->QueueLoadFile(chrPath, (SafeAllocator*)((char*)chrModelMemory + 4));
            }
            task->step_a_ = 5;
        }
        return;
    }
    if (task->step_a_ == 5) {
        if (loader->GetTaskStatus(task->loadTaskId_10_) != 0) {
            loadedModelMemory = partyMemberBase->pModelMemory_154_;
            archiveAllocator = (SafeAllocator*)((char*)loadedModelMemory + 4);
            if (loader->GetDetailedTaskStatus(task->loadTaskId_10_) == 2) {
                loader->GetLoadedFileByID(task->loadTaskId_10_, &chrFileData, &chrFileSize);
                if (chrFileData != 0) {
                    ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                    loadInfo.fileData = chrFileData;
                    loadInfo.unk_8 = chrFileSize;
                    loadInfo.allocator = archiveAllocator;
                    ((TextureArena*)(loadedModelMemory->modelTextureArena_cc_))->Restore();
                    ((Object3D*)partyMemberBase)->LoadFromCCHROrCMOTArchive(&loadInfo, 0);
                    ((TextureArena*)(loadedModelMemory->modelTextureArena_cc_))->Save();
                }
            }
            ((Object3D*)partyMemberBase)->SetScale(0x10a, 0x10a, 0x10a);
            SetMotion_02033b88((Struct_02010604*)partyMemberBase, 0);
            ((Object3D*)partyMemberBase)->DisableFlag(0x200);
            ((Object3D*)partyMemberBase)->SetInheritedAlpha(0);
            SetFadeInOnMove_02039d48((unsigned char*)partyMemberBase);
            RequestCombatantStatusLooks_ov017_02191fec(resources, partyMemberBase->objectIndex_4_);
            loader->RemoveTask(task->loadTaskId_10_);
            task->loadTaskId_10_ = -1;
            task->memberIndex_8_ = -1;
            task->isFinished_1_ = 1;
        }
    }
}

#if defined(jpn)
#undef data_ov017_021d7a78
#undef data_ov017_021d7a9c
#endif
