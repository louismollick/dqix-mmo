#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
void Nitro3D_SetModelPolygonID(Nitro3DModel* model, int id);

struct Struct_ov001_021539d8_7 {
    char unknown_0_[0x70];
};

struct Struct_ov001_021539d8_8 {
    int unknown_0_;
    void* fileData_4_;
    unsigned int fileSize_8_;
    SafeAllocator* allocator_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int packageID_1c_;
};

struct Struct_ov001_021539d8_9 {
    unsigned int animationType_0_0_ : 1;
};

struct Struct_ov001_021539d8_10 {
    char unknown_0_[0x54];
    Nitro3DModel* rawInternalModel_54_;
};

struct Struct_ov001_021539d8_11 {
    unsigned short unknown_0_;
    char unknown_2_[6];
    struct Struct_ov001_021539d8_10* pModel_8_;
    struct Struct_ov001_021539d8_9* loadedAnimationPackageList_c_;
    char unknown_10_[0x34];
    int positionX_44_;
    int positionY_48_;
    int positionZ_4c_;
    char unknown_50_[0x84];
    unsigned char unknown_d4_0_ : 1;
    char unknown_d5_[0x5b];
    unsigned int* pStatus_130_;
};

struct Struct_ov001_021539d8_12 {
    int pSpriteCache_0_;
    char unknown_4_[0x4c];
    unsigned int unknown_50_;
};

struct Struct_ov001_021539d8 {
    unsigned int flags_0_;
    int unknown_4_;
    void* unknown_8_;
    void* unknown_c_;
    int unknown_10_;
    struct Struct_ov001_021539d8_12* pSprite_14_;
    struct Struct_ov001_021539d8_11* pModelObject_18_;
    int unknown_1c_;
};

struct Struct_ov001_021539d8_2 {
    char unknown_0_[2];
    unsigned char npcType_2_;
#if defined(jpn)
    char unknown_3_[0xd];
#else
    char unknown1_3_;
#endif
    char resourceName_4_[0x10];
};

struct Struct_ov001_021539d8_3 {
    unsigned char actorType_0_0_ : 4;
    unsigned char unknown_0_4_ : 4;
    unsigned char actorIndex_1_;
    short index_2_;
    unsigned char unknown_4_;
    char unknown_5_[3];
    union {
        int npcId_8_;
        char filename_8_[0x24];
    };
    int loadTaskId_2c_;
    unsigned char unknown_30_;
    unsigned char unknown_31_;
    char unknown_32_[2];
    struct Struct_ov001_021539d8_3* pNext_34_;
};

struct Struct_ov001_021539d8_4 {
    unsigned char actorIndex_0_;
    char unknown_1_[0x23];
    int loadTaskId_24_;
    struct Struct_ov001_021539d8_4* pNext_28_;
    unsigned char unknown_2c_;
};

struct Struct_ov001_021539d8_5 {
    char unknown_0_[0x98];
    unsigned int hideFlags_98_;
};

struct Struct_ov001_021539d8_6 {
    char unknown_0_[0x50];
    unsigned short unknown_50_;
#if defined(jpn)
    char unknown_52_[0x7a];
#else
    char unknown1_52_[0x7e];
#endif
    struct Struct_ov001_021539d8_3* pActorEntries_d0_;
    struct Struct_ov001_021539d8_4* pAnimationFiles_d4_;
    char unknown_d8_[0x1c];
    int fileLoadTaskId_f4_;
    unsigned int unknown_f8_0_ : 27;
};

#if defined(jpn)
#define data_ov001_02164bc5 data_ov001_02166165
#define PAIR_TABLES_021539d8 0x27c
#else
#define PAIR_TABLES_021539d8 0x2cc
#endif
extern char gEnemyPathMarker_ov001_02164bb0[];
extern char gSubCharacterPathMarker_ov001_02164bb6[];
extern char gSPRExtension_ov001_02164bc0[];
extern char data_ov001_02164bc5[];
extern char gStringFormat_ov001_02164bc8[];
extern char gCCHRExtension_ov001_02164bcb[];

extern "C" {
struct Struct_ov001_021539d8_5* GetNPCManager_0203cf4c(void);

void* func_0202ae18(void);
int IsNotLocalWirelessGuest_0202c508(void* wireless);
unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
int GetProtagonistObjectIndex_020100a8(GameState* gameState);
void BindEventActor_ov001_0215ab54(int objectType, int objectIndex, int actorIndex);
struct Struct_ov001_021539d8* FindNPCById_0203df78(void* npcManager, int id);
int FindNPCIndexById_0203dfdc(void* npcManager, int id);
void SetGameObjectByIndex_0200fd38(GameState* gameState, int index, struct Struct_ov001_021539d8_11* object);
SafeAllocator* GetEventAllocator_ov001_0215aab8(void);
void _ZN8Object3D10InitializeEv(struct Struct_ov001_021539d8_11* arg0);
void _ZN8Object3D11MakeVisibleEv(struct Struct_ov001_021539d8_11* arg0);
void _ZN8Object3D10MakeHiddenEv(struct Struct_ov001_021539d8_11* arg0);
void _ZN8Object3D10EnableFlagEi(struct Struct_ov001_021539d8_11* arg0, int arg1);
void _ZN8Object3D18LoadFromCHRArchiveEP21ObjectArchiveLoadInfo(struct Struct_ov001_021539d8_11* arg0, struct Struct_ov001_021539d8_8* arg1);
void _ZN8Object3D25LoadFromCCHROrCMOTArchiveEP21ObjectArchiveLoadInfoPFiPN4BCFG15AnimationRecordEE(struct Struct_ov001_021539d8_11* arg0, struct Struct_ov001_021539d8_8* arg1, void* arg2);
void _ZN8Object3D8SetScaleEiii(struct Struct_ov001_021539d8_11* arg0, int arg1, int arg2, int arg3);
void _ZN8Object3D21MaybeSetBCFGAnimationEii(struct Struct_ov001_021539d8_11* arg0, int arg1, int arg2);
void _ZN8Object3D16SetModelFromFileEP13SafeAllocatorPvjN7Model3D18TextureStagingModeE(struct Struct_ov001_021539d8_11* arg0, SafeAllocator* arg1, void* arg2, unsigned int arg3, int arg4);
void GetZone3D_02012fe4(void);
void InitNPC_020404c0(struct Struct_ov001_021539d8* npc);
void InitNPCPlacement_0206bf2c(void* placement);
void InitNPCSprite_0203c794(struct Struct_ov001_021539d8_12* sprite);
char* strstr(const char* arg0, const char* arg1);
void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
int sprintf(char* arg0, const char* arg1, ...);
void SetNPCPlacement_02040530(struct Struct_ov001_021539d8* npc, void* placement);
void SetNPCData_02040520(struct Struct_ov001_021539d8* npc, struct Struct_ov001_021539d8_2* npcData);
void LoadNPCSprite_0203f02c(struct Struct_ov001_021539d8_12* sprite, char* spriteFileName, SafeAllocator* allocator, struct Struct_ov001_021539d8_7* textureArena, void* fileData, unsigned int fileSize);
void SetNPCSpriteAnimation_0203f138(struct Struct_ov001_021539d8_12* sprite, int animationIndex);
void SetNPCScale_020408c8(struct Struct_ov001_021539d8* npc, int x, int y, int z);
int FindFreeNPCSlot_0203e03c(void* npcManager);
void SetNPCByIndex_0203dd10(void* npcManager, int index, struct Struct_ov001_021539d8* npc);
int _Z26FindFilesInNarcBySubstringPKvPKcPS0_Pjj(void* arg0, const char* arg1, void** arg2, unsigned int* arg3, unsigned int arg4);
void __clear(unsigned char* arg0, int arg1);
}

extern "C" int GetNPCSpriteCache_0203d004(void* npcManager);

static inline void inline_ov001_021539d8(struct Struct_ov001_021539d8* arg0, char* arg1, SafeAllocator* arg2,
                                        struct Struct_ov001_021539d8_7* arg3, void* arg4, unsigned int arg5) {
    if (arg0->pSprite_14_ != 0) {
        LoadNPCSprite_0203f02c(arg0->pSprite_14_, arg1, arg2, arg3, arg4, arg5);
    }
}

static inline void inline_ov001_021539d8_2(struct Struct_ov001_021539d8* arg0, int arg1) {
    if (arg0->pSprite_14_ != 0) {
        SetNPCSpriteAnimation_0203f138(arg0->pSprite_14_, arg1);
    }
}

// USA: SetupEventActors_ov001_021539d8
extern "C" ARM void SetupEventActors_ov001_021539d8(struct Struct_ov001_021539d8_6* eventTask) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    struct Struct_ov001_021539d8_5* npcManager = GetNPCManager_0203cf4c();
    char* resources = (char*)GetGameResources();
    void* wireless = func_0202ae18();
    struct Struct_ov001_021539d8_3* actorEntry;
    struct Struct_ov001_021539d8_4* animationFile;
    bool isTextureArenaReset;
    LightingManager* lightingManager;
    unsigned int i;
    unsigned char* gpuCommands;
    unsigned char secondOpcode;
    unsigned char thirdOpcode;
    unsigned char fourthOpcode;
    SafeAllocator* allocator;
    void* placement;
    unsigned char nameLength;
    Nitro3DMesh* mesh;
    Nitro3DModel* model;
    struct Struct_ov001_021539d8* npc;
    struct Struct_ov001_021539d8_2* npcData;
    struct Struct_ov001_021539d8_7* textureArena;

    for (actorEntry = eventTask->pActorEntries_d0_; actorEntry != 0; actorEntry = actorEntry->pNext_34_) {
        if (actorEntry->actorType_0_0_ == 1) {
            if (IsNotLocalWirelessGuest_0202c508(wireless) == 0 || !(eventTask->unknown_f8_0_ & 0x10)) {
                int ownPartyLeaderObjectIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
                if (ownPartyLeaderObjectIndex != 0) {
                    struct Struct_ov001_021539d8_3* leaderEntry;
                    for (leaderEntry = eventTask->pActorEntries_d0_; leaderEntry != 0; leaderEntry = leaderEntry->pNext_34_) {
                        if (leaderEntry->actorType_0_0_ >= 0xb && leaderEntry->actorType_0_0_ <= 0xd && leaderEntry->index_2_ == ownPartyLeaderObjectIndex) {
                            leaderEntry->index_2_ = 0;
                            leaderEntry->unknown_0_4_ = 0;
                            break;
                        }
                    }
                }
            }
            break;
        }
    }

    isTextureArenaReset = false;
    actorEntry = eventTask->pActorEntries_d0_;
    while (actorEntry != 0) {

        if (actorEntry->unknown_31_ != 0) {
            actorEntry = actorEntry->pNext_34_;
            continue;
        }

        textureArena = &((struct Struct_ov001_021539d8_7*)(resources + PAIR_TABLES_021539d8))[27];
        if (actorEntry->unknown_30_ == 1) {
            textureArena = &((struct Struct_ov001_021539d8_7*)(resources + PAIR_TABLES_021539d8))[7];
            if (!isTextureArenaReset) {
                if ((eventTask->unknown_50_ & 4) || (eventTask->unknown_50_ & 1)) {
                    ((TextureArena*)(textureArena))->Reset();
                    isTextureArenaReset = true;
                }
            }
        }

        switch (actorEntry->actorType_0_0_) {
        case 0: {
            struct Struct_ov001_021539d8_11* member = (struct Struct_ov001_021539d8_11*)gameState->GetPartyMemberByIndex(0);
            if (member == 0) {
                break;
            }
            if ((eventTask->unknown_f8_0_ & 0x10) || !(*member->pStatus_130_ & 1)) {
                BindEventActor_ov001_0215ab54(4, 0, actorEntry->actorIndex_1_);
            } else if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
                BindEventActor_ov001_0215ab54(5, GetOwnPartyLeaderObjectIndex_020100b0(gameState), actorEntry->actorIndex_1_);
            } else {
                int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
                int i;
                for (i = 3; i > 0; i--) {
                    if (protagonistIndex != i) {
                        member = (struct Struct_ov001_021539d8_11*)gameState->GetPartyMemberByIndex(i);
                        if (member != 0 && (member->unknown_0_ & 0x1000) && !(*member->pStatus_130_ & 1)) {
                            BindEventActor_ov001_0215ab54(5, i, actorEntry->actorIndex_1_);
                            break;
                        }
                    }
                }
                if (i == 0) {
                    break;
                }
            }
            _ZN8Object3D11MakeVisibleEv(member);
            break;
        }
        case 1:
            BindEventActor_ov001_0215ab54(5, GetOwnPartyLeaderObjectIndex_020100b0(gameState), actorEntry->actorIndex_1_);
            break;
        case 9:
        case 11:
        case 12:
        case 13:
            BindEventActor_ov001_0215ab54(5, actorEntry->index_2_, actorEntry->actorIndex_1_);
            break;
        case 10:
            BindEventActor_ov001_0215ab54(1, actorEntry->index_2_, actorEntry->actorIndex_1_);
            break;
        case 4: {
            struct Struct_ov001_021539d8* modelNPC = FindNPCById_0203df78(npcManager, actorEntry->npcId_8_);
            if (modelNPC != 0 && modelNPC->pModelObject_18_ != 0) {
                modelNPC->pModelObject_18_->unknown_d4_0_ = 1;
                SetGameObjectByIndex_0200fd38(gameState, actorEntry->index_2_, modelNPC->pModelObject_18_);
                modelNPC->flags_0_ |= 0x10000;
                BindEventActor_ov001_0215ab54(6, FindNPCIndexById_0203dfdc(npcManager, actorEntry->npcId_8_), actorEntry->actorIndex_1_);
            }
            break;
        }
        case 2: {
            char buffer[0x50];
            struct Struct_ov001_021539d8_8 loadInfo;
            void* fileData;
            unsigned int fileSize;
            int isCCHROrCMOTArchive;
            SafeAllocator* archiveAllocator;

            if (loader->GetDetailedTaskStatus(actorEntry->loadTaskId_2c_) != 2) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            isCCHROrCMOTArchive = 0;
            if (loader->GetTaskFilename(actorEntry->loadTaskId_2c_, buffer)) {
                if (strstr(buffer, gEnemyPathMarker_ov001_02164bb0) != 0 || strstr(buffer, gSubCharacterPathMarker_ov001_02164bb6) != 0) {
                    isCCHROrCMOTArchive = 1;
                }
            }
            archiveAllocator = GetEventAllocator_ov001_0215aab8();
            loader->GetLoadedFileByID(actorEntry->loadTaskId_2c_, &fileData, &fileSize);
            struct Struct_ov001_021539d8_11* object = (struct Struct_ov001_021539d8_11*)archiveAllocator->Allocate(0xac);
            if (object == 0) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            ((TextureArena*)(textureArena))->Restore();
            _ZN8Object3D10InitializeEv(object);
            loadInfo.allocator_c_ = archiveAllocator;
            loadInfo.fileData_4_ = fileData;
            loadInfo.fileSize_8_ = fileSize;
            loadInfo.unknown_10_ = 1;
            if (isCCHROrCMOTArchive == 0) {
                _ZN8Object3D18LoadFromCHRArchiveEP21ObjectArchiveLoadInfo(object, &loadInfo);
            } else if (isCCHROrCMOTArchive == 1) {
                _ZN8Object3D25LoadFromCCHROrCMOTArchiveEP21ObjectArchiveLoadInfoPFiPN4BCFG15AnimationRecordEE(object, &loadInfo, 0);
            }
            ((TextureArena*)(textureArena))->Save();
            _ZN8Object3D8SetScaleEiii(object, 0x10a, 0x10a, 0x10a);
            _ZN8Object3D21MaybeSetBCFGAnimationEii(object, 0, 0);
            SetGameObjectByIndex_0200fd38(gameState, actorEntry->index_2_, object);
            if (actorEntry->unknown_4_ & 1) {
                GetZone3D_02012fe4();
                lightingManager = LightingManager::GetInstance();
                model = object->pModel_8_->rawInternalModel_54_;
                Nitro3DNameList* meshList = model->GetMeshListSafe();
                unsigned int commandOffset;
                unsigned int* commandArgs;
                int argIndex;

                for (i = 0; i < model->numMeshes; i++) {
                    unsigned char firstOpcode;
                    uint32_t* meshOffset;

                    if (meshList != NULL && (meshOffset = meshList->GetEntryByIndex<uint32_t>(i)))
                        mesh = (Nitro3DMesh*)((const char*)meshList + *meshOffset);
                    else
                        mesh = NULL;

                    if (!(mesh->flags & 2))
                        continue;

                    gpuCommands = (unsigned char*)mesh + mesh->gpuCommandsOffset;
                    commandOffset = 0;
                    while (commandOffset < mesh->gpuCommandsLength) {
                        firstOpcode = gpuCommands[commandOffset];
                        secondOpcode = gpuCommands[commandOffset + 1];
                        thirdOpcode = gpuCommands[commandOffset + 2];
                        fourthOpcode = gpuCommands[commandOffset + 3];
                        commandOffset += 4;

                        int numArgs = 0;
                        commandArgs = (unsigned int*)(gpuCommands + commandOffset);

                        argIndex = 0;

                        if (lightingManager->GetFifoCommandData(firstOpcode, &numArgs))
                            commandArgs[argIndex] = lightingManager->ColorTransformTintBrightnessContrast(commandArgs[argIndex]);
                        argIndex += numArgs;

                        if (lightingManager->GetFifoCommandData(secondOpcode, &numArgs))
                            commandArgs[argIndex] = lightingManager->ColorTransformTintBrightnessContrast(commandArgs[argIndex]);
                        argIndex += numArgs;

                        if (lightingManager->GetFifoCommandData(thirdOpcode, &numArgs))
                            commandArgs[argIndex] = lightingManager->ColorTransformTintBrightnessContrast(commandArgs[argIndex]);
                        argIndex += numArgs;

                        if (lightingManager->GetFifoCommandData(fourthOpcode, &numArgs))
                            commandArgs[argIndex] = lightingManager->ColorTransformTintBrightnessContrast(commandArgs[argIndex]);
                        argIndex += numArgs;

                        commandOffset += 4 * argIndex;
                    }
                }
            }
            BindEventActor_ov001_0215ab54(1, actorEntry->index_2_, actorEntry->actorIndex_1_);
            loader->RemoveTask(actorEntry->loadTaskId_2c_);
            actorEntry->unknown_31_ = 1;
            break;
        }
        case 5: {
            struct Struct_ov001_021539d8* spriteNPC = FindNPCById_0203df78(npcManager, actorEntry->npcId_8_);
            if (spriteNPC != 0 && spriteNPC->pSprite_14_ != 0) {
                spriteNPC->flags_0_ |= 0x10000;
                BindEventActor_ov001_0215ab54(2, FindNPCIndexById_0203dfdc(npcManager, actorEntry->npcId_8_), actorEntry->actorIndex_1_);
            }
            break;
        }
        case 3: {
            void* fileData;
            unsigned int fileSize;
            int spriteCache;
            struct Struct_ov001_021539d8_12* sprite;

            if (loader->GetDetailedTaskStatus(actorEntry->loadTaskId_2c_) != 2) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            allocator = GetEventAllocator_ov001_0215aab8();
            loader->GetLoadedFileByID(actorEntry->loadTaskId_2c_, &fileData, &fileSize);
            npc = (struct Struct_ov001_021539d8*)allocator->Allocate(0x20);
            placement = allocator->Allocate(0x78);
            npcData = (struct Struct_ov001_021539d8_2*)allocator->Allocate(sizeof(struct Struct_ov001_021539d8_2));
            sprite = (struct Struct_ov001_021539d8_12*)allocator->Allocate(0x9c);
            if (npc == 0 || npcData == 0 || placement == 0 || sprite == 0) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            InitNPC_020404c0(npc);
            InitNPCPlacement_0206bf2c(placement);
            InitNPCSprite_0203c794(sprite);
            npcData->npcType_2_ = 3;
            if (strstr(actorEntry->filename_8_, gSPRExtension_ov001_02164bc0) != 0) {
                nameLength = 5;
                if (strstr(actorEntry->filename_8_, data_ov001_02164bc5) != 0) {
                    nameLength = 7;
                    sprite->unknown_50_ |= 8;
                }
                memcpy(npcData->resourceName_4_, actorEntry->filename_8_ + 9, nameLength);
                if (nameLength < 7u) {
                    npcData->resourceName_4_[nameLength] = 0;
                }
            } else {
                sprintf(npcData->resourceName_4_, gStringFormat_ov001_02164bc8, actorEntry->filename_8_);
            }
            npc->pSprite_14_ = sprite;
            SetNPCPlacement_02040530(npc, placement);
            SetNPCData_02040520(npc, npcData);
            spriteCache = GetNPCSpriteCache_0203d004(npcManager);
            if (npc->pSprite_14_ != 0) {
                npc->pSprite_14_->pSpriteCache_0_ = spriteCache;
            }
            inline_ov001_021539d8(npc, actorEntry->filename_8_ + 9, allocator, textureArena, fileData, fileSize);
            inline_ov001_021539d8_2(npc, 1);
            SetNPCScale_020408c8(npc, 0x8f, 0x8f, 0x8f);
            actorEntry->index_2_ = FindFreeNPCSlot_0203e03c(npcManager);
            if (actorEntry->index_2_ != -1) {
                SetNPCByIndex_0203dd10(npcManager, actorEntry->index_2_, npc);
                npc->flags_0_ |= 0x10000;
                BindEventActor_ov001_0215ab54(2, actorEntry->index_2_, actorEntry->actorIndex_1_);
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                actorEntry->unknown_31_ = 1;
            }
            break;
        }
        case 6: {
            char buffer[0x50];
            struct Struct_ov001_021539d8_8 loadInfo;
            void* narcBuffer;
            unsigned int narcFileSize;
            unsigned int fileSize;
            void* fileData;
            unsigned int decompressedSize;
            SafeAllocator* allocator;
            struct Struct_ov001_021539d8_11* object;
            void* decompressedData;
            int isCCHROrCMOTArchive;

            if (loader->GetDetailedTaskStatus(actorEntry->loadTaskId_2c_) != 2) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            allocator = GetEventAllocator_ov001_0215aab8();
            loader->GetLoadedFileByID(actorEntry->loadTaskId_2c_, &narcBuffer, &narcFileSize);
            object = (struct Struct_ov001_021539d8_11*)allocator->Allocate(0xac);
            if (object == 0) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            isCCHROrCMOTArchive = 0;
            if (loader->GetTaskFilename(actorEntry->loadTaskId_2c_, buffer)) {
                if (strstr(buffer, gEnemyPathMarker_ov001_02164bb0) != 0 || strstr(buffer, gSubCharacterPathMarker_ov001_02164bb6) != 0) {
                    isCCHROrCMOTArchive = 1;
                }
            }
            if (_Z26FindFilesInNarcBySubstringPKvPKcPS0_Pjj(narcBuffer, gCCHRExtension_ov001_02164bcb, &fileData, &fileSize, 1) == 0) {
                break;
            }
            decompressedData = DecompressLZ77FileIntoAllocatedSpace(allocator, fileData, &decompressedSize);
            if (decompressedData == 0) {
                break;
            }
            ((TextureArena*)(textureArena))->Restore();
            _ZN8Object3D10InitializeEv(object);
            loadInfo.fileData_4_ = decompressedData;
            loadInfo.allocator_c_ = allocator;
            loadInfo.fileSize_8_ = decompressedSize;
            loadInfo.unknown_10_ = 1;
            if (isCCHROrCMOTArchive == 0) {
                _ZN8Object3D18LoadFromCHRArchiveEP21ObjectArchiveLoadInfo(object, &loadInfo);
            } else if (isCCHROrCMOTArchive == 1) {
                _ZN8Object3D25LoadFromCCHROrCMOTArchiveEP21ObjectArchiveLoadInfoPFiPN4BCFG15AnimationRecordEE(object, &loadInfo, 0);
            }
            ((TextureArena*)(textureArena))->Save();
            _ZN8Object3D8SetScaleEiii(object, 0x10a, 0x10a, 0x10a);
            _ZN8Object3D21MaybeSetBCFGAnimationEii(object, 0, 0);
            SetGameObjectByIndex_0200fd38(gameState, actorEntry->index_2_, object);
            BindEventActor_ov001_0215ab54(1, actorEntry->index_2_, actorEntry->actorIndex_1_);
            loader->RemoveTask(actorEntry->loadTaskId_2c_);
            actorEntry->unknown_31_ = 1;
            break;
        }
        case 7: {
            void* fileData;
            unsigned int modelLength;
            SafeAllocator* modelAllocator;
            void* modelFile;

            if (loader->GetDetailedTaskStatus(actorEntry->loadTaskId_2c_) != 2) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            modelAllocator = GetEventAllocator_ov001_0215aab8();
            loader->GetLoadedFileByID(actorEntry->loadTaskId_2c_, &fileData, &modelLength);
            struct Struct_ov001_021539d8_11* object = (struct Struct_ov001_021539d8_11*)modelAllocator->Allocate(0xac);
            if (object == 0) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            modelFile = modelAllocator->Allocate(modelLength);
            memcpy(modelFile, fileData, modelLength);
            ((TextureArena*)(textureArena))->Restore();
            _ZN8Object3D10InitializeEv(object);
            _ZN8Object3D16SetModelFromFileEP13SafeAllocatorPvjN7Model3D18TextureStagingModeE(object, modelAllocator, modelFile, modelLength, 0);
            ((TextureArena*)(textureArena))->Save();
            _ZN8Object3D8SetScaleEiii(object, 0x10a, 0x10a, 0x10a);
            _ZN8Object3D21MaybeSetBCFGAnimationEii(object, 0, 0);
            SetGameObjectByIndex_0200fd38(gameState, actorEntry->index_2_, object);
            BindEventActor_ov001_0215ab54(1, actorEntry->index_2_, actorEntry->actorIndex_1_);
            loader->RemoveTask(actorEntry->loadTaskId_2c_);
            actorEntry->unknown_31_ = 1;
            break;
        }
        case 8: {
            struct Struct_ov001_021539d8_8 loadInfo;
            void* fileData;
            unsigned int fileSize;
            SafeAllocator* chrAllocator;

            if (loader->GetDetailedTaskStatus(actorEntry->loadTaskId_2c_) != 2) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            chrAllocator = GetEventAllocator_ov001_0215aab8();
            loader->GetLoadedFileByID(actorEntry->loadTaskId_2c_, &fileData, &fileSize);
            struct Struct_ov001_021539d8_11* object = (struct Struct_ov001_021539d8_11*)chrAllocator->Allocate(0xac);
            if (object == 0) {
                loader->RemoveTask(actorEntry->loadTaskId_2c_);
                break;
            }
            ((TextureArena*)(textureArena))->Restore();
            _ZN8Object3D10InitializeEv(object);
            loadInfo.fileData_4_ = fileData;
            loadInfo.fileSize_8_ = fileSize;
            loadInfo.unknown_10_ = 1;
            loadInfo.allocator_c_ = chrAllocator;
            _ZN8Object3D18LoadFromCHRArchiveEP21ObjectArchiveLoadInfo(object, &loadInfo);
            ((TextureArena*)(textureArena))->Save();
            Nitro3D_SetModelPolygonID((Nitro3DModel*)(object->pModel_8_->rawInternalModel_54_), 0x3d);
            object->positionX_44_ = 0;
            object->positionY_48_ = -0xa000;
            object->positionZ_4c_ = 0x1000;
            _ZN8Object3D21MaybeSetBCFGAnimationEii(object, 0, 0);
            SetGameObjectByIndex_0200fd38(gameState, actorEntry->index_2_, object);
            _ZN8Object3D10MakeHiddenEv(object);
            BindEventActor_ov001_0215ab54(1, actorEntry->index_2_, actorEntry->actorIndex_1_);
            loader->RemoveTask(actorEntry->loadTaskId_2c_);
            actorEntry->unknown_31_ = 1;
            break;
        }
        }
        actorEntry = actorEntry->pNext_34_;
    }

    animationFile = eventTask->pAnimationFiles_d4_;
    while (animationFile != 0) {
        if (animationFile->unknown_2c_ != 0 || animationFile->loadTaskId_24_ < 0) {
            animationFile = animationFile->pNext_28_;
            continue;
        }
        if (loader->GetDetailedTaskStatus(animationFile->loadTaskId_24_) == 2) {
            struct Struct_ov001_021539d8_3* targetEntry = eventTask->pActorEntries_d0_;
            while (targetEntry != 0) {
                if (targetEntry->actorIndex_1_ == animationFile->actorIndex_0_ && targetEntry->actorType_0_0_ != 3 && targetEntry->actorType_0_0_ != 5) {
                    struct Struct_ov001_021539d8_11* object = (struct Struct_ov001_021539d8_11*)gameState->GetGameObjectByIndex(targetEntry->index_2_);
                    if (object != 0) {
                        struct Struct_ov001_021539d8_8 loadInfo;
                        void* fileData;
                        unsigned int fileSize;
                        SafeAllocator* allocator = GetEventAllocator_ov001_0215aab8();
                        int animationType;

                        loader->GetLoadedFileByID(animationFile->loadTaskId_24_, &fileData, &fileSize);
                        animationType = 0;
                        if (object->loadedAnimationPackageList_c_ != 0) {
                            animationType = object->loadedAnimationPackageList_c_->animationType_0_0_;
                        }
                        loadInfo.allocator_c_ = allocator;
                        loadInfo.fileData_4_ = fileData;
                        loadInfo.fileSize_8_ = fileSize;
                        loadInfo.unknown_10_ = 1;
                        loadInfo.packageID_1c_ = 3;
                        if (animationType == 0) {
                            _ZN8Object3D18LoadFromCHRArchiveEP21ObjectArchiveLoadInfo(object, &loadInfo);
                        } else if (animationType == 1) {
                            _ZN8Object3D25LoadFromCCHROrCMOTArchiveEP21ObjectArchiveLoadInfoPFiPN4BCFG15AnimationRecordEE(object, &loadInfo, 0);
                        }
                        _ZN8Object3D21MaybeSetBCFGAnimationEii(object, 0, 0);
                        break;
                    }
                }
                targetEntry = targetEntry->pNext_34_;
                animationFile->unknown_2c_ = 1;
            }
        }
        loader->RemoveTask(animationFile->loadTaskId_24_);
        animationFile = animationFile->pNext_28_;
    }

    if (eventTask->fileLoadTaskId_f4_ > -1) {
        loader->GetDetailedTaskStatus(eventTask->fileLoadTaskId_f4_);
        loader->RemoveTask(eventTask->fileLoadTaskId_f4_);
    }

    if (eventTask->unknown_f8_0_ != 0) {
        if (eventTask->unknown_f8_0_ & 1) {
            SetFlags04((GameResources*)resources, 8);
        }
        if (eventTask->unknown_f8_0_ & 2) {
            SetFlags04((GameResources*)resources, 0x10);
        }
        if (eventTask->unknown_f8_0_ & 4) {
            unsigned char isCastMember[4];
            struct Struct_ov001_021539d8_3* memberEntry;
            int i;

            __clear(isCastMember, 4);
            for (memberEntry = eventTask->pActorEntries_d0_; memberEntry != 0; memberEntry = memberEntry->pNext_34_) {
                if (memberEntry->actorType_0_0_ == 0 || memberEntry->actorType_0_0_ == 1 || memberEntry->actorType_0_0_ == 9) {
                    isCastMember[memberEntry->index_2_] = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                if (isCastMember[i] == 0) {
                    struct Struct_ov001_021539d8_11* object = (struct Struct_ov001_021539d8_11*)gameState->GetGameObjectByIndex(i);
                    if (object != 0) {
                        _ZN8Object3D10EnableFlagEi(object, 1);
                    }
                }
            }
        }
        if (eventTask->unknown_f8_0_ & 8) {
            SetFlags04((GameResources*)resources, 0x400);
        }
        if (eventTask->unknown_f8_0_ & 0x20) {
            GetNPCManager_0203cf4c()->hideFlags_98_ |= 2;
        }
    }
}
