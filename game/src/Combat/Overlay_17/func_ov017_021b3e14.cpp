#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02072e34 {
    int unknown_0_[11];
};
extern "C" void func_02072e34(int arg0, struct Struct_02072e34* arg1);

struct TextureVRAMArea_0203d028;
extern "C" void ApplyPartyMemberPartColors_020730e0(int memberIndex, int partIndex);
extern "C" int GetBattle_ov017_021b8470(void* battleManager);
extern "C" unsigned char* func_ov017_021b8478(void* arg0);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);

struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);
struct Struct_02013fb4;
extern "C" void ParseBACTData_ov000_0216d1c4(int allocator, struct Struct_02013fb4* bactData, int bactSize, int* outFirstEntry);

struct Struct_02053cf8;
extern "C" void UsePartyMemberRenderConfigDiffuseColor_02053cf8(struct Struct_02053cf8* member);
struct Struct_02053e10;
extern "C" void func_02053e10(struct Struct_02053e10* arg0);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);
extern "C" void InvalidatePartyMapIcon_02026bc8(unsigned char* subScreenDisplay, int memberIndex);
struct Struct_02010604;
extern "C" int SetMotion_02033b88(struct Struct_02010604* object, int motion);
struct LocalWireless_0202b2f0;
extern "C" struct LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" int func_0202be08(struct LocalWireless_0202b2f0* arg0, int arg1);
struct PartyMember_02054000;
extern "C" void* GetEquippedWeaponItemData_02054000(struct PartyMember_02054000* gameObject);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int SetStatusFlags_020483f0(unsigned char* gameObject, unsigned short statusFlags);
extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);
void ApplyCombatantBuffs(int world, int id);
extern "C" void QueueBattleMemberStatusPackets_ov017_021c6bc8(void);
extern "C" void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int memberIndex, int vocation, int recalculateStats);
struct ItemData_02015ef4_4;
extern "C" unsigned short GetItemGraphicNumber_020de234(struct ItemData_02015ef4_4* item, int gender);

struct Struct_ov017_021d6b34 {
    int partIndices_0_[8];
};
#if defined(jpn)
#define data_ov017_021d6b34 data_ov017_021d6f2c
#define data_ov017_021d7add data_ov017_021d821f
#define data_ov017_021d7ae3 data_ov017_021d8225
#endif
extern struct Struct_ov017_021d6b34 data_ov017_021d6b34;
extern char data_ov017_021d7add[];
extern char data_ov017_021d7ae3[];

struct Struct_ov017_021b3e14 {
    char unknown_0_[8];
    short memberIndex_8_;
    short unknown_a_;
    int stagingMode_c_;
    int loadTaskIds_10_[14];
};

typedef unsigned char Type_ov017_021b3e14[11];

struct Struct_ov017_021b3e14_2 {
    char unknown_0_[0x274];
    char equippedItem_274_[0x49c - 0x274];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov017_021b3e14_3 {
    Object3D obj3D_0_;
    char unknown_ac_[0x130 - 0xac];
    int* pStatus_130_;
    BaseCombatStats* pBaseStats_134_;
    ModifiableCombatStats* pCurrentStats_138_;
    int* unknown_13c_;
#if defined(jpn)
    char unknown_140_[0x144 - 0x140];
#else
    char unknown1_140_[0x150 - 0x140];
#endif
    struct Struct_ov017_021b3e14_2* pPartyMemberData_150_;
    GameResources::Substruct_12C8* pModelMemory_154_;
#if defined(jpn)
    char unknown_14c_[0x180 - 0x14c];
#else
    char unknown_158_[0x18c - 0x158];
#endif
    int memberFlags_18c_;
};

#if defined(jpn)
#define POLYGON_ID_ROWS_021b3e14 0x41ac
#define EXT150_WORD_021b3e14 0x8b8
#else
#define POLYGON_ID_ROWS_021b3e14 0x445c
#define EXT150_WORD_021b3e14 0x950
#endif

struct Struct_ov017_021b3e14_4 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 18;
    unsigned int isCursed_a_2_ : 1;
    char unknown_b_[0x18 - 0xc];
    short itemId_18_;
};

static inline int inline_ov000_021682ec(struct Struct_ov017_021b3e14_3* arg0, int arg1) {
    return arg0->unknown_13c_ ? (*arg0->unknown_13c_ = arg1) : 0;
}

// USA: ApplyLoadedPartyMemberModels_ov017_021b3e14
extern "C" ARM int ApplyLoadedPartyMemberModels_ov017_021b3e14(struct Struct_ov017_021b3e14* task) {
    GameResources* gameResources;
    int isAllLoaded;
    GameObject* part;
    int battle;
    GameObject* boneSharingPart;
    GameResources::Substruct_12C8* modelMemory;
    Model3D* model;
    int i;

    GameState* gameState = GameState::GetInstance();
    gameResources = GetGameResources();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    struct Struct_ov017_021b3e14_3* member = (struct Struct_ov017_021b3e14_3*)gameState->GetPartyMemberByIndex(task->memberIndex_8_);
    modelMemory = member->pModelMemory_154_;
    struct Struct_02072e34 partObjectIndices;
    func_02072e34(task->memberIndex_8_, &partObjectIndices);

    isAllLoaded = 1;
    for (i = 0; i < 11; i++) {
        if (task->loadTaskIds_10_[i] < 0) {
            continue;
        }
        if (loader->GetTaskStatus(task->loadTaskIds_10_[i]) == 0) {
            isAllLoaded = 0;
            continue;
        }
        if (loader->GetDetailedTaskStatus(task->loadTaskIds_10_[i]) != 2) {
            loader->RemoveTask(task->loadTaskIds_10_[i]);
            task->loadTaskIds_10_[i] = -1;
            continue;
        }
        part = gameState->GetGameObjectByIndex(partObjectIndices.unknown_0_[i]);
        if (part == NULL) {
            loader->RemoveTask(task->loadTaskIds_10_[i]);
            task->loadTaskIds_10_[i] = -1;
            continue;
        }
        void* modelFile;
        unsigned int modelLength;
        loader->GetLoadedFileByID(task->loadTaskIds_10_[i], &modelFile, &modelLength);
        SafeAllocator* alloc = &modelMemory->allocator_array_4[i];
        char* textureArena = modelMemory->unknown_cc_ + i * 0x70;
        ((TextureArena*)((struct TextureVRAMArea_0203d028*)textureArena))->Reset();
        ((TextureArena*)(textureArena))->Restore();
        part->obj3D_.SetModelFromFile(alloc, modelFile, modelLength, (Model3D::TextureStagingMode)task->stagingMode_c_);
        ((TextureArena*)(textureArena))->Save();
        model = part->obj3D_.pModel_;
        if (i == 0) {
            model->CreateBoneMatrixAndMaterialArrays(alloc, 7);
            model->StoreBoneMatrixAndMaterialArrayPointers();
        } else if (!(i == 1 || i == 6 || i == 5 || i == 4)) {
            model->CreateBoneMatrixAndMaterialArrays(alloc, 5);
            model->StoreBoneMatrixAndMaterialArrayPointers();
        }
        if (i == 9) {
            part->obj3D_.position_.x = 0x1000;
            part->obj3D_.position_.y = 0;
            part->obj3D_.position_.z = 0;
        }
        if (i == 0 || i == 1 || i == 5 || i == 4 || i == 2 || i == 6 || i == 7) {
            ApplyPartyMemberPartColors_020730e0(task->memberIndex_8_, i);
        }
        loader->RemoveTask(task->loadTaskIds_10_[i]);
        task->loadTaskIds_10_[i] = -1;
    }

    int isPartySlot = 0;
    if (task->memberIndex_8_ >= 0 && task->memberIndex_8_ <= 3) {
        isPartySlot = 1;
    }
    if (isPartySlot) {
        struct Struct_ov017_021d6b34 polygonIdParts = data_ov017_021d6b34;
        for (int j = 0; (i = polygonIdParts.partIndices_0_[j]) > -1; j++) {
            GameObject* part = gameState->GetGameObjectByIndex(partObjectIndices.unknown_0_[i]);
            if (part != NULL && part->obj3D_.pModel_ != NULL && part->obj3D_.pModel_->rawInternalModel_ != NULL) {
                (*(Type_ov017_021b3e14*)((unsigned char*)gameResources + task->memberIndex_8_ * 11 + POLYGON_ID_ROWS_021b3e14))[i] =
                    Nitro3D_GetModelMaterialPolygonID((Nitro3DModel*)(part->obj3D_.pModel_->rawInternalModel_), 0);
            }
        }
    }

    int isPartyMemberInBattle = 0;
    void* battleManager = gameResources->unknown_ptr_3718;
    battle = GetBattle_ov017_021b8470(battleManager);
    unsigned char* battleSetup = func_ov017_021b8478(battleManager);
    if (((unsigned char*)battleManager)[2] != 0 && battleSetup != NULL) {
        if (IsPartyMemberInBattle_020a35e0(battleSetup, task->memberIndex_8_)) {
            isPartyMemberInBattle = 1;
        }
    }

    GameObject* memberObject = gameState->GetGameObjectByIndex(partObjectIndices.unknown_0_[0]);
    boneSharingPart = gameState->GetGameObjectByIndex(partObjectIndices.unknown_0_[1]);
    for (int i = 0; i < 3; i++) {
        int taskIndex = i + 11;
        if (task->loadTaskIds_10_[taskIndex] < 0) {
            continue;
        }
        if (loader->GetTaskStatus(task->loadTaskIds_10_[taskIndex]) == 0) {
            isAllLoaded = 0;
            continue;
        }
        if (loader->GetDetailedTaskStatus(task->loadTaskIds_10_[taskIndex]) != 2) {
            loader->RemoveTask(task->loadTaskIds_10_[taskIndex]);
            task->loadTaskIds_10_[taskIndex] = -1;
            continue;
        }
        void* fileData;
        unsigned int fileSize;
        loader->GetLoadedFileByID(task->loadTaskIds_10_[taskIndex], &fileData, &fileSize);
        if (fileData == NULL || fileSize == 0) {
            loader->RemoveTask(task->loadTaskIds_10_[taskIndex]);
            task->loadTaskIds_10_[taskIndex] = -1;
            continue;
        }
        switch (taskIndex) {
        case 11: {
            ObjectArchiveLoadInfo loadInfo;
            ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
            loadInfo.allocator = &modelMemory->allocator_52c;
            loadInfo.fileData = fileData;
            loadInfo.unk_8 = fileSize;
            memberObject->obj3D_.LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
            break;
        }
        case 13: {
            ObjectArchiveLoadInfo loadInfo;
            ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
            loadInfo.allocator = &modelMemory->allocator_540;
            loadInfo.fileData = fileData;
            loadInfo.packageID = 1;
            loadInfo.unk_10 = 1;
            loadInfo.unk_8 = fileSize;
            memberObject->obj3D_.LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
            if (isPartyMemberInBattle) {
                const void* bactFile;
                unsigned int bactSize;
                if (FindFilesInNarcBySubstring(fileData, data_ov017_021d7add, &bactFile, &bactSize, 1)) {
                    int bactParseResult;
                    ParseBACTData_ov000_0216d1c4((int)&modelMemory->allocator_540, (struct Struct_02013fb4*)bactFile, bactSize, &bactParseResult);
                    inline_ov000_021682ec(member, bactParseResult);
                }
            }
            break;
        }
        }
        loader->RemoveTask(task->loadTaskIds_10_[taskIndex]);
        task->loadTaskIds_10_[taskIndex] = -1;
    }

    if (isAllLoaded) {
        GameResources* gameResources = GetGameResources();
        UsePartyMemberRenderConfigDiffuseColor_02053cf8((struct Struct_02053cf8*)member);
        func_02053e10((struct Struct_02053e10*)member);
        int isHeld = 0;
        if (isPartyMemberInBattle) {
            isHeld = 1;
        }
        AttachPartyMemberWeapon_ov017_021917f0(task->memberIndex_8_, isHeld);
        InvalidatePartyMapIcon_02026bc8((unsigned char*)gameResources->unknown_ptr_36d0, task->memberIndex_8_);

        GameObject* texturedPart = gameState->GetGameObjectByIndex(partObjectIndices.unknown_0_[3]);
        GameObject* textureSourcePart = gameState->GetGameObjectByIndex(partObjectIndices.unknown_0_[4]);
        if (texturedPart != NULL && textureSourcePart != NULL && texturedPart->obj3D_.pModel_ != NULL && textureSourcePart->obj3D_.pModel_ != NULL) {
            texturedPart->obj3D_.pModel_->ApplyTexturesFromModel(textureSourcePart->obj3D_.pModel_);
        }
        SetMotion_02033b88((struct Struct_02010604*)member, 0);
        member->obj3D_0_.EnableFlag(4);

        if (battle == 0) {
            struct LocalWireless_0202b2f0* localWireless = func_0202ae18();
            int objectIndex = member->obj3D_0_.unknown_4_;
            GameObject* companion = GetCompanionByIndex_0200ff58(gameState, objectIndex);
            if (companion != NULL) {
                objectIndex = GetLeaderObjectIndex_020546a8(companion);
            }
            int var40 = func_0202be08(localWireless, objectIndex);
            if (*member->pStatus_130_ & 1) {
                if (var40 == 0) {
                    member->memberFlags_18c_ |= 1;
                }
            }
        }

        if (isPartyMemberInBattle) {
            memberObject->obj3D_.MakeHidden();
            ((unsigned char*)member)[0xc2] |= 0x20;
            if (*(int*)((char*)member->pCurrentStats_138_ + 0x14) & 1) {
                SetMotion_02033b88((struct Struct_02010604*)member, 4);
            } else {
                member->obj3D_0_.MaybeSetRegularAnimation(data_ov017_021d7ae3, 0);
            }
            if (battle != 0) {
                struct Struct_ov017_021b3e14_3* member = (struct Struct_ov017_021b3e14_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_8_);
                if (member != NULL) {
                    struct Struct_ov017_021b3e14_4* weaponItemData = (struct Struct_ov017_021b3e14_4*)GetEquippedWeaponItemData_02054000((struct PartyMember_02054000*)member);
                    if (weaponItemData != NULL && weaponItemData->itemId_18_ > 0 && weaponItemData->isCursed_a_2_) {
                        int* memberData = (int*)func_02053c6c((unsigned char*)member);
                        if (memberData != NULL) {
                            SetStatusFlags_020483f0((unsigned char*)member, 4);
                            memberData[0xa8 / 4] |= 4;
                        }
                    }
                    CalculatePartyMemberStats_02083e28(member->pPartyMemberData_150_, 0);
                    ModifiableCombatStats* currentStats = member->pCurrentStats_138_;
                    unsigned short maxMP = member->pBaseStats_134_->primaryStats.maxMP;
                    currentStats->primaryStats.maxMP = maxMP;
                    if (maxMP < currentStats->primaryStats.currMP) {
                        currentStats->primaryStats.currMP = maxMP;
                    }
                }
                ApplyCombatantBuffs(battle, task->memberIndex_8_);
                QueueBattleMemberStatusPackets_ov017_021c6bc8();
                QueuePartyMemberSeedBonusesPacket_ov017_021cf078(task->memberIndex_8_, (unsigned char)*(int*)((char*)member->pPartyMemberData_150_ + EXT150_WORD_021b3e14), 1);
            }
        } else {
            member->obj3D_0_.MakeVisible();
        }

        Model3D* memberModel = NULL;
        Model3D* boneSharingModel = NULL;
        if (memberObject != NULL) {
            memberModel = memberObject->obj3D_.pModel_;
        }
        if (boneSharingPart != NULL) {
            boneSharingModel = boneSharingPart->obj3D_.pModel_;
        }
        if (memberModel != NULL && boneSharingModel != NULL) {
            boneSharingModel->SetBoneMatrixRenderData(memberModel->GetBoneMatrixRenderData());
            boneSharingModel->CreateBoneMatrixAndMaterialArrays(NULL, 0);
        }

        {
            int memberIndex = task->memberIndex_8_;
            GameState* gameState = GameState::GetInstance();
            GameObject* member = gameState->GetGameObjectByIndex(memberIndex);
            Model3D* memberModel;
            if (member != NULL && (memberModel = member->obj3D_.pModel_) != NULL) {
                memberModel->RemoveTextures();
                GameObject* memberTextureSource = gameState->GetGameObjectByIndex(memberIndex * 12 + 0x17);
                if (memberTextureSource != NULL && memberTextureSource->obj3D_.unknown_2_ >= 0 && memberTextureSource->obj3D_.pModel_ != NULL) {
                    memberModel->ApplyTexturesFromModel(memberTextureSource->obj3D_.pModel_);
                }
                memberModel->ApplyTexturesFromModel(memberModel);
            }
        }
        {
            short memberIndex = task->memberIndex_8_;
            GameState* gameState = GameState::GetInstance();
            GameObject* boneSharingPart = gameState->GetGameObjectByIndex(memberIndex * 12 + 0x13);
            Model3D* boneSharingModel;
            if (boneSharingPart != NULL && (boneSharingModel = boneSharingPart->obj3D_.pModel_) != NULL) {
                boneSharingModel->RemoveTextures();
                GameObject* partTextureSource = gameState->GetGameObjectByIndex(memberIndex * 12 + 0x19);
                if (partTextureSource != NULL && partTextureSource->obj3D_.unknown_2_ >= 0 && partTextureSource->obj3D_.pModel_ != NULL) {
                    boneSharingModel->ApplyTexturesFromModel(partTextureSource->obj3D_.pModel_);
                }
                boneSharingModel->ApplyTexturesFromModel(boneSharingModel);
            }
        }

        GameObject* conditionalPart = gameState->GetGameObjectByIndex(task->memberIndex_8_ * 12 + 0x14);
        if (conditionalPart != NULL) {
            conditionalPart->obj3D_.MakeVisible();
            struct Struct_ov017_021b3e14_2* memberData = member->pPartyMemberData_150_;
            struct ItemData_02015ef4_4* item = (struct ItemData_02015ef4_4*)memberData->equippedItem_274_;
            if (item != NULL) {
                if (GetItemGraphicNumber_020de234(item, memberData->gender_49c_0_) / 100 == 5) {
                    conditionalPart->obj3D_.MakeHidden();
                }
            }
        }
    }
    return isAllLoaded;
}
