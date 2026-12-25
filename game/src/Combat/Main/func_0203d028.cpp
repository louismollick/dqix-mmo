#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "Combat/Main/BattleList.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/GPC.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"
#include "NitroSDK/Filesystem/NitroVM.h"
#include "std_library_functions.h"
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020daf90 func_020dc998
#define data_020efdc4 data_020efcdc
#define data_020efdda data_020efcf2
#define data_020efde9 data_020efd01
#define data_020efdf0 data_020efd08
#define data_020efe08 data_020efd20
#define data_020efe0e data_020efd26
#define data_020efe20 data_020efd38
#define data_020efe27 data_020efd3f
#define data_020efe30 data_020efd48
#define data_020efe38 data_020efd50
#endif
struct Struct_0203d028_5 {
    char unknown_0_[6];
    unsigned char npcId_6_;
};
struct Struct_0203d028_2 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_0203d028_3* unknown_8_[0xe9];
#if defined(jpn)
    char unknown_3ac_[0x7c38 - 0x3ac];
#else
    char unknown1_3ac_[0x7e78 - 0x3ac];
#endif
    struct Struct_0203d028_5 unknown_7e78_;
    struct Struct_0203d028_5* inline_0203d028() { return &unknown_7e78_; }
};

struct Struct_020652b4 { int unknown_0_; };
extern "C" int func_020652b4(struct Struct_020652b4* arg0);
extern "C" int func_0206dda4(int* arg0);

struct NPCSpriteCache_0203d028_6 {
    unsigned int slotCount_0_;
    unsigned char loadCount_4_;
    unsigned char unknown_5_;
    unsigned char unknown_6_[2];
    void* pSlots_8_;
};
extern "C" void InitNPCSpriteCache_020401fc(struct NPCSpriteCache_0203d028_6* spriteCache, unsigned int slotCount, SafeAllocator* allocator);

extern "C" int GetFirstNPCData_020652c8(int* npcDataList);

struct Struct_0203d028_7 {
    char unknown_0_[0xb5c];
    unsigned char* pMemberData_b5c_;
};
struct Struct_0203d028_8 {
    unsigned short unknown_0_;
    char unknown_2_[0x1840 - 2];
    struct Struct_0203d028_7 unknown_1840_;
    struct Struct_0203d028_7* inline_0203d028_2() { return &unknown_1840_; }
};
extern "C" struct Struct_0203d028_8* GetZone3D_02012fe4(void);
extern "C" unsigned int* func_020d6c00(void);

extern "C" int IsQuestersRestZone_020981e4(int questersRest, int zoneId);
extern "C" int IsQuestersRestLobbyZone_02098210(int questersRest, int zoneId);

extern "C" void InitNPC_020404c0(int* npc);

struct Struct_0203d028_9 {
    char unknown_0_[0xa];
    unsigned char unknown_a_0_ : 7;
    unsigned char unknown_a_7_ : 1;
    unsigned char unknown_b_;
    int flags_c_;
    int positionX_10_;
    int positionY_14_;
    int positionZ_18_;
    short angle_1c_;
    unsigned char animationIndex_1e_;
    unsigned char movementType_1f_;
    char unknown_20_[0x38 - 0x20];
    int moveSpeed_38_;
    int angleOffset_3c_;
    char unknown_40_[0x54 - 0x40];
    int animationFilePath_54_;
    int animationName_58_;
};
extern "C" struct Struct_0203d028_9* FindNPCPlacement_0206db20(void* placementList, int npcId);

extern "C" void SetNPCData_02040520(int* npc, int npcData);
extern "C" void SetNPCPlacement_02040530(int* npc, int placement);

struct Struct_0203d028_10 {
    char unknown_0_[0xac];
    unsigned short unknown_ac_;
    char unknown_ae_[2];
    int unknown_b0_;
    char unknown_b4_[0xc];
    int unknown_c0_;
    unsigned char unknown_c4_;
    char unknown_c5_[3];
    int unknown_c8_;
    int unknown_cc_;
    int unknown_d0_;
    unsigned char unknown_d4_;
};
extern "C" void func_02041244(struct Struct_0203d028_10* arg0);

struct ObjectArchiveLoadInfo_0203d028_11 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
};
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);


struct Struct_0203d028_12;
extern "C" struct Struct_0203d028_12* func_0209854c(struct Struct_0203d028_12* arg0, int arg1);

extern "C" void* func_020daf90(void);
extern "C" int func_020db2d4(void* arg0);
extern "C" void SetLoadingIndicator_020daf9c(int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);

void SetMainBrightness(GameResources*, int, int);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" int func_020cede0(void);
extern "C" int SetScreenPower_020cedc0(int isOn);

extern "C" void CreatePartyMemberObject_ov017_0218f064(void* gameResources, int memberIndex, int kind, int requestModelLoad, int arg4);

struct Struct_0203d028_3;

struct Struct_0203d028_13 { char unknown_0_[6]; unsigned short unknown_6_; };
extern "C" void _ZN8Object3D10SetField06Et(struct Struct_0203d028_13* arg0, int arg1);

extern "C" int* GetPartyMemberModelLoadTask_ov017_021a4658(void* gameResources, int memberIndex);

struct Queue_0203d028_4;
extern "C" void UpdateTaskQueue_ov017_021a3498(struct Queue_0203d028_4* queue);

struct QueueNode_02015438 { signed char type_0_; };
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);

extern "C" void InitNPCSprite_0203c794(void* sprite);
extern "C" void SetNPCSpriteCache_0203db24(unsigned char* npc, int spriteCache);

struct Struct_0203d028_14;
extern "C" void LoadNPCSprite_0203f02c(struct Struct_0203d028_14* sprite, int spriteFileName, int allocator, char* textureArena, int fileData, int fileSize);

extern "C" void SetNPCSpriteAnimation_0203f138(void* sprite, int animationIndex);

extern "C" void RenderGameObjectToNPCSprite_0203e8f8(void* unused, void* npc, void* allocator);

struct TextureVRAMArea_0203d028;

struct GameState;
extern "C" void ClearGameObjectByIndex_0200fd48(GameState*, int);

struct GlobalFlags_02038598_4 { unsigned int bits_0_; };
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);

struct NPCSprite_02040774 { char unknown_0_[4]; int positionX_4_; int positionY_8_; int positionZ_c_; };
struct NPC_0203d028_15 {
    char unknown_0_[0x14];
    struct NPCSprite_02040774* pSprite_14_;
    void* unknown_18_;
    void* unknown_1c_;
};
extern "C" void SetNPCPosition_02040774(struct NPC_0203d028_15* npc, int x, int y, int z);

struct Struct_0203cda8;
struct Struct_0203d028_16 {
    char unknown_0_[0x14];
    struct Struct_0203cda8* unknown_14_;
    unsigned char* unknown_18_;
    unsigned char* unknown_1c_;
};
extern "C" void func_0204085c(struct Struct_0203d028_16* arg0, int arg1, int arg2, int arg3);

struct Struct_0203cec4;
struct Struct_02037d88_8;
struct Struct_02040540 { char unknown_0_[0xc]; unsigned int unknown_c_; };
struct Struct_0203d028_17 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    struct Struct_02040540* unknown_c_;
    unsigned int unknown_10_;
    struct Struct_0203cec4* unknown_14_;
    struct Struct_02037d88_8* unknown_18_;
};
extern "C" void func_02040540(struct Struct_0203d028_17* arg0);

struct ObjectArchiveLoadInfo;

struct Struct_0203d028_18 { char unknown_0_[0x5c]; short unknown_5c_; short unknown_5e_; short unknown_60_; };

struct Struct_020408c8 { char unknown_0_[0x1c]; int scaleX_1c_; int scaleY_20_; int scaleZ_24_; };
struct Struct_0203d028_19 {
    char unknown_0_[0x14];
    struct Struct_020408c8* pSprite_14_;
    void* pModelObject_18_;
    void* pGameObject_1c_;
};
extern "C" void SetNPCScale_020408c8(struct Struct_0203d028_19* npc, short x, short y, short z);

struct Struct_0203d028_20 {
    char unknown_0_[0xc4];
    char animationIndex_c4_;
    char unknown_c5_[0xb];
    int animationFlags_d0_;
};
extern "C" int SetNPCModelAnimationByIndex_02041598(struct Struct_0203d028_20* model, int animationIndex, int arg2);

extern "C" void SetObject3DRotation_0203db34(unsigned char* object, int x, int y, int z);

struct NPCModel_0203d028_21 {
    char unknown_0_[0xcc];
    int unknown_cc_;
    int animationFlags_d0_;
};
extern "C" int SetNPCModelAnimation_020415b0(NPCModel_0203d028_21*, int, int);

extern "C" void TintNPCModelPalette_0203db44(void* arg0, void* npc, void* allocator);

extern "C" void func_02041628(void* arg0, int arg1, int arg2);
extern "C" void func_02041640(void* arg0, int arg1, int arg2);
struct Vector3i;

extern "C" int GetGroundHeight_02018fbc(void* zone, int* position);

struct Struct_02040bfc { char unknown_0_[0x8c]; int unknown_8c_; };
struct Struct_02040bfc_2 { char unknown_0_[0xc8]; int unknown_c8_; };
struct Struct_02040bfc_3 { char unknown_0_[0x2ec]; int unknown_2ec_; };
struct Struct_0203d028_22 {
    char unknown_0_[0x14];
    struct Struct_02040bfc* unknown_14_;
    struct Struct_02040bfc_2* unknown_18_;
    struct Struct_02040bfc_3* unknown_1c_;
};
extern "C" void func_02040bfc(struct Struct_0203d028_22* arg0, int arg1);

struct Struct_0203d028_23 {
    unsigned short npcId_0_;
    unsigned char npcType_2_;
    unsigned char unknown_3_;
#if defined(jpn)
    char unknown_4_[0xc];
#endif
    char resourceName_4_[12];
    struct Struct_0203d028_23* pNext_10_;
};

struct Struct_0203d028_24 {
    unsigned int flags_0_;
    int unknown_4_;
    struct Struct_0203d028_23* unknown_8_;
    struct Struct_0203d028_9* unknown_c_;
    void* pHalo_10_;
    void* pSprite_14_;
    struct Struct_0203d028_10* pModelObject_18_;
    struct Struct_0203d028_3* pGameObject_1c_;
};

struct Struct_0203d028_25 {
    struct NPCSpriteCache_0203d028_6 spriteCache_0_;
    struct Struct_0203d028_24* npcs_c_[0x20];
    int npcCount_8c_;
    int npcDataList_90_;
    void* pPlacementList_94_;
    char unknown_98_[4];
    unsigned char unknown_9c_;
};

extern char data_020efdc4;
extern char data_020efdda;
extern char data_020efde9;
extern char data_020efdf0;
extern char data_020efe08;
extern char data_020efe0e;
extern char data_020efe20;
extern char data_020efe27;
extern char data_020efe30;
extern char data_020efe38;

struct Struct_0203d028_26 { unsigned int animationType_0_0_ : 1; };

static inline void inline_0203d028_3(void* arg0, short arg1) { *(short*)((char*)arg0 + 0x2e) = arg1; }
static inline void inline_0203d028_4(void* arg0, unsigned char arg1) { *((unsigned char*)arg0 + 0x95) = arg1; }

static inline SafeAllocator& inline_02021578(GameResources* arg0, int arg1) {
    return arg0->allocator_array_1a0[arg1];
}

static inline char& inline_0203d028_5(GameResources* arg0, int arg1) {
    return arg0->unknown_2cc_[arg1];
}

static inline void inline_0203d028_6(void* arg0, int arg1)
{
    if (arg0 != 0) {
        *(int*)((char*)arg0 + 0x90) = arg1;
    }
}

// USA: CreateZoneNPCs_0203d028
extern "C" ARM void CreateZoneNPCs_0203d028(struct Struct_0203d028_25* npcManager, void* arg1, SafeAllocator* allocator, char* textureArena)
{
    if (func_020652b4((struct Struct_020652b4*)&npcManager->npcDataList_90_) ||
        func_0206dda4((int*)&npcManager->pPlacementList_94_))
    {
        InitNPCSpriteCache_020401fc(&npcManager->spriteCache_0_, 0xc, allocator);
        return;
    }

    struct Struct_0203d028_2* gameState = (Struct_0203d028_2*)GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    struct Struct_0203d028_23* npcData = (struct Struct_0203d028_23*)GetFirstNPCData_020652c8(&npcManager->npcDataList_90_);
    struct Struct_0203d028_8* zone = GetZone3D_02012fe4();
#if defined(jpn)
    char* var4 = (char*)zone + 0x860;
#define GLOBAL_SUB var4
#else
#define GLOBAL_SUB ((char*)zone + 0x840)
#endif
    unsigned int* globalFlags = func_020d6c00();
    unsigned int zoneId = *(unsigned short*)zone;
    void* halo = 0;
    unsigned int i = 0;
    int isHaloTaken = 0;
    InitNPCSpriteCache_020401fc(&npcManager->spriteCache_0_, 0xc, allocator);

    if (IsQuestersRestZone_020981e4((int)GLOBAL_SUB, zoneId) &&
        IsQuestersRestLobbyZone_02098210((int)GLOBAL_SUB, zoneId) == 0) {
        npcManager->spriteCache_0_.unknown_5_ = 1;
    } else {
        npcManager->spriteCache_0_.unknown_5_ = 0;
    }
    npcManager->npcCount_8c_ = 0;
    npcManager->unknown_9c_ = 0;
    BackgroundLoader::AddLockGlobal();

    while (npcData != 0) {
        struct Struct_0203d028_24* npc = (struct Struct_0203d028_24*)allocator->Allocate(0x20);
        if (npc == 0) goto abort_unlock;
        InitNPC_020404c0((int*)npc);
        struct Struct_0203d028_9* placement = FindNPCPlacement_0206db20(&npcManager->pPlacementList_94_, npcData->npcId_0_);
        SetNPCData_02040520((int*)npc, (int)npcData);
        SetNPCPlacement_02040530((int*)npc, (int)placement);

        if (gameState->inline_0203d028()->npcId_6_ != 0xff && placement != 0 && placement->movementType_1f_ != 0) {
            npc->flags_0_ |= 0x40000;
        }

        int hasNamedSprite = 0;
        unsigned int chrFileLength;
        unsigned int headerDecompressedLength;
        unsigned int decompressedLength;
        unsigned int fileSize;
        const void* fileData;
        unsigned int decompressedSize;
        unsigned int animationFileLength;
        unsigned int haloFileLength;
        void* haloClone;
        void* haloFile;
        void* cchrData;

        if (npcData->npcType_2_ == 2) {
            npc->pModelObject_18_ = (struct Struct_0203d028_10*)allocator->Allocate(0xd8);
            if (npc->pModelObject_18_ == 0) goto abort_unlock;
            func_02041244(npc->pModelObject_18_);
            char chrPath[40];
            sprintf(chrPath, &data_020efdc4, npcData->resourceName_4_);
            void* chrFile = LoadFileIntoNewAllocation(chrPath, &(*allocator), &chrFileLength);
            if (chrFile == 0) goto abort_unlock;
            struct ObjectArchiveLoadInfo_0203d028_11 chrLoadInfo;
            ClearObjectArchiveLoadInfo_0203dafc(&chrLoadInfo);
            ((TextureArena*)(textureArena))->Restore();
            chrLoadInfo.unknown_c_ = (int)allocator;
            chrLoadInfo.unknown_4_ = (int)chrFile;
            chrLoadInfo.unknown_8_ = (int)chrFileLength;
            ((Object3D*)npc->pModelObject_18_)->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&chrLoadInfo, 0);
            ((TextureArena*)(textureArena))->Save();
        }
        else if (npcData->npcType_2_ == 4) {
#if defined(jpn)
            unsigned char* memberData = ((struct Struct_0203d028_7*)(var4 + 0x1000))->pMemberData_b5c_;
#else
            unsigned char* memberData = zone->inline_0203d028_2()->pMemberData_b5c_;
#endif
            int memberIndex = 5;
            struct Struct_0203d028_12* guest = func_0209854c((struct Struct_0203d028_12*)GLOBAL_SUB, npcData->npcId_0_);
            if (guest != 0) {
                {
                    if (func_020db2d4(func_020daf90()) == 0) {
                        SetLoadingIndicator_020daf9c(1, 0, 1, 0);
                        SetMainBrightness(gameResources, ~0xf, 0);
                    }
                    SetGlobalFlags_020466e4(globalFlags, 0x400000);
                    if (!func_020cede0()) {
                        while (SetScreenPower_020cedc0(1) == 0) {
                        }
                        SleepCurrentContext(1);
                    }
                    *(short*)(memberData + 0x568) = memberIndex;
                    ((unsigned char*)memberData)[0x56a] = ((unsigned char*)guest)[0x4f];
                    memcpy(memberData + 0x488, (unsigned char*)guest + 0x1a, 0x1c);

                    CreatePartyMemberObject_ov017_0218f064(gameResources, 5, 0x4000, 1, 0);

                    npc->pGameObject_1c_ = (Struct_0203d028_3*)((GameState*)gameState)->GetGameObjectByIndex(5);
                    _ZN8Object3D10SetField06Et((struct Struct_0203d028_13*)npc->pGameObject_1c_, zoneId);

                    int* modelLoadTask = GetPartyMemberModelLoadTask_ov017_021a4658(gameResources, 5);
                    modelLoadTask[3] = 1;

                    char* var31 = (char*)gameResources + 0x3000;
#if defined(jpn)
                    void* modelLoadQueue = *(void**)(var31 + 0x4f0);
                    void* queue = *(void**)(var31 + 0x4f4);
#else
                    void* modelLoadQueue = *(void**)(var31 + 0x700);
                    void* queue = *(void**)(var31 + 0x704);
#endif
                    BackgroundLoader* loader = BackgroundLoader::GetInstance();

                    while (GetQueueHeadType_02046b24((struct QueueNode_02015438**)modelLoadQueue) == 0x13) {
                        loader->RemoveAllLocks();
                        UpdateTaskQueue_ov017_021a3498((struct Queue_0203d028_4*)modelLoadQueue);
                        if (GetQueueHeadType_02046b24((struct QueueNode_02015438**)queue) == 0x14) {
                            UpdateTaskQueue_ov017_021a3498((struct Queue_0203d028_4*)queue);
                        }
                    }

                    npc->pSprite_14_ = allocator->Allocate(0x9c);
                    if (npc->pSprite_14_ == 0) goto abort_unlock;
                    InitNPCSprite_0203c794(npc->pSprite_14_);
                    SetNPCSpriteCache_0203db24((unsigned char*)npc, (int)npcManager);

                    const char* spriteFileName = &data_020efdda;
                    if (npc->pSprite_14_ != 0) {
                        LoadNPCSprite_0203f02c(*(struct Struct_0203d028_14**)((char*)npc + 0x14), (int)spriteFileName, (int)allocator, textureArena, 0, 0);
                    }
                    if (npc->pSprite_14_ != 0) {
                        SetNPCSpriteAnimation_0203f138(npc->pSprite_14_, 1);
                    }
                    inline_0203d028_3(npc->pSprite_14_, 0x3d);
                    inline_0203d028_4(npc->pSprite_14_, 1);
                    SetNPCSpriteCache_0203db24((unsigned char*)npc, (int)npcManager);

                    SafeAllocator* renderAllocator = &inline_02021578(gameResources, 8);
                    renderAllocator->Reset();
                    RenderGameObjectToNPCSprite_0203e8f8(npcManager, npc, renderAllocator);

                    npc->pGameObject_1c_ = 0;
                    SafeAllocator* memberSourceAllocator = &inline_02021578(gameResources, 3);
                    char* memberTextureArena = &inline_0203d028_5(gameResources, 0x930);
                    npcData->npcType_2_ = 0;
                    memberSourceAllocator->Reset();
                    ((TextureArena*)((struct TextureVRAMArea_0203d028*)memberTextureArena))->Reset();
                    ClearGameObjectByIndex_0200fd48((GameState*)gameState, 5);
                    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x400000);
                }
            }
        }
        else if (npcData->npcType_2_ == 5) {
            npc->pModelObject_18_ = (struct Struct_0203d028_10*)allocator->Allocate(0xd8);
            if (npc->pModelObject_18_ == 0) goto abort_unlock;
            func_02041244(npc->pModelObject_18_);
            BackgroundLoader::FreeAllocationsGlobal();

            GPCReadPair reader;
#if defined(jpn)
            GPCReadPair* var40 = &reader;
#define PAIR (*var40)
#else
#define PAIR reader
#endif
            ZeroInitGPCPointer(&PAIR.pGPCFile);
            PAIR.ZeroInitializeMachine();

            char filename[16];
            sprintf(filename, &data_020efde9, npcData->resourceName_4_);

            if (!LoadAndDecompressGPCHeaderAndInnerFileInfo(&PAIR.pGPCFile, &reader.machine, &data_020efdf0, g_fileScratchSpace, &headerDecompressedLength, 0x30000, false, NULL))
            {
                PAIR.Reset();
                ZeroDestroyGPCPointer(&PAIR.pGPCFile);
                goto abort_unlock;
            }

            unsigned char* outputBuffer = g_fileScratchSpace + headerDecompressedLength;
            if (!DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &decompressedLength, 0x30000 - headerDecompressedLength, filename))
            {
                reader.Reset();
                reader.Reset();
                ZeroDestroyGPCPointer(&reader.pGPCFile);
                goto abort_unlock;
            }

            if (!FindFilesInNarcBySubstring(outputBuffer, &data_020efe08, &fileData, &fileSize, 1)) {
                reader.Reset();
                reader.Reset();
                ZeroDestroyGPCPointer(&reader.pGPCFile);
                goto abort_unlock;
            }

            cchrData = DecompressLZ77FileIntoAllocatedSpace(&(*allocator), fileData, &decompressedSize);

            struct ObjectArchiveLoadInfo_0203d028_11 monsterLoadInfo;
            ClearObjectArchiveLoadInfo_0203dafc(&monsterLoadInfo);
            ((TextureArena*)(textureArena))->Restore();
            monsterLoadInfo.unknown_c_ = (int)allocator;
            monsterLoadInfo.unknown_4_ = (int)cchrData;
            monsterLoadInfo.unknown_8_ = (int)decompressedSize;
            ((Object3D*)npc->pModelObject_18_)->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&monsterLoadInfo, 0);
            ((TextureArena*)(textureArena))->Save();

            npc->pModelObject_18_->unknown_d4_ |= 2;
            reader.Reset();
            reader.Reset();
            ZeroDestroyGPCPointer(&reader.pGPCFile);
        }
        else {
            npc->pSprite_14_ = allocator->Allocate(0x9c);
            if (npc->pSprite_14_ == 0) goto abort_unlock;
            InitNPCSprite_0203c794(npc->pSprite_14_);
            SetNPCSpriteCache_0203db24((unsigned char*)npc, (int)npcManager);

            if (npcData->resourceName_4_[0] != 0 && npcData->npcType_2_ == 0) {
                int var44 = 0;
                char spriteFileName[40];
                if (placement != 0 && (placement->flags_c_ & 0x800)) {
                    var44 = 1;
                    sprintf(spriteFileName, &data_020efe0e, npcData->resourceName_4_);
                    NitroVM vm;
                    NitroVM_Initialize(&vm);
                    if (!NitroVM_PrepareReadFileByPath(&vm, spriteFileName)) {
                        var44 = 0;
                    }
                }
                if (var44 == 0) {
                    sprintf(spriteFileName, &data_020efe20, npcData->resourceName_4_);
                } else {
                    sprintf(spriteFileName, &data_020efe27, npcData->resourceName_4_);
                }
                if (npc->pSprite_14_ != 0) {
                    LoadNPCSprite_0203f02c(*(struct Struct_0203d028_14**)((char*)npc + 0x14), (int)spriteFileName, (int)allocator, textureArena, 0, 0);
                }
                if (npc->pSprite_14_ != 0) {
                    SetNPCSpriteAnimation_0203f138(npc->pSprite_14_, 1);
                }
                inline_0203d028_3(npc->pSprite_14_, 0x3d);
                hasNamedSprite = 1;
            }
        }

        if (i < 0x20) {
            npcManager->npcs_c_[i] = npc;
        }

        if (placement != 0) {
            SetNPCPosition_02040774((struct NPC_0203d028_15*)npc, placement->positionX_10_, placement->positionY_14_, placement->positionZ_18_);
            func_0204085c((struct Struct_0203d028_16*)npc, 0, placement->angle_1c_, 0);
            func_02040540((struct Struct_0203d028_17*)npc);

            if (hasNamedSprite == 0 && placement->animationFilePath_54_ != 0) {
                char animationFilePath[60];
                sprintf(animationFilePath, &data_020efe30, placement->animationFilePath_54_);
                void* animationFile = LoadFileIntoNewAllocation(animationFilePath, &(*allocator), &animationFileLength);
                if (animationFile != 0) {
                    int animationType = 0;
                    struct Struct_0203d028_26* animationPackage = 0;
                    if (npc->pModelObject_18_ != 0) animationPackage = *(struct Struct_0203d028_26**)((char*)npc->pModelObject_18_ + 0xc);
                    else if (npc->pGameObject_1c_ != 0) animationPackage = *(struct Struct_0203d028_26**)((char*)npc->pGameObject_1c_ + 0xc);
                    if (animationPackage != 0) animationType = animationPackage->animationType_0_0_;

                    struct ObjectArchiveLoadInfo_0203d028_11 animationLoadInfo;
                    animationLoadInfo.unknown_4_ = (int)animationFile;
                    animationLoadInfo.unknown_c_ = (int)allocator;
                    animationLoadInfo.unknown_8_ = (int)animationFileLength;
                    animationLoadInfo.unknown_1c_ = 1;

                    if (animationType == 0) {
                        ((Object3D*)((int)npc->pModelObject_18_))->LoadFromCHRArchive((ObjectArchiveLoadInfo*)((int)&animationLoadInfo));
                    } else if (animationType == 1) {
                        ((Object3D*)npc->pModelObject_18_)->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&animationLoadInfo, 0);
                    }
                }
            }

            if (placement->flags_c_ & 0x2000) {
                if (halo == 0) {
                    halo = allocator->Allocate(0xac);
                    if (halo == 0) goto abort_unlock;
                    ((Object3D*)halo)->Initialize();
                    haloFile = LoadFileIntoNewAllocation(&data_020efe38, &(*allocator), &haloFileLength);
                    if (haloFile != 0) {
                        struct ObjectArchiveLoadInfo_0203d028_11 haloLoadInfo;
                        ClearObjectArchiveLoadInfo_0203dafc(&haloLoadInfo);
                        ((TextureArena*)(textureArena))->Restore();
                        haloLoadInfo.unknown_4_ = (int)haloFile;
                        haloLoadInfo.unknown_8_ = (int)haloFileLength;
                        haloLoadInfo.unknown_c_ = (int)allocator;
                        ((Object3D*)((int)halo))->LoadFromCHRArchive((ObjectArchiveLoadInfo*)((int)&haloLoadInfo));
                        ((TextureArena*)(textureArena))->Save();
                    }
                    ((Object3D*)((struct Struct_0203d028_18*)halo))->SetScale(0x10a, 0x10a, 0x10a);
                    ((Object3D*)((unsigned char*)halo))->SetFlag16();
                }
                if (isHaloTaken == 0) {
                    npc->pHalo_10_ = halo;
                    isHaloTaken = 1;
                } else {
                    haloClone = allocator->Allocate(0xac);
                    if (haloClone == 0) goto abort_unlock;
                    ((Object3D*)haloClone)->Initialize();
                    ((Object3D*)halo)->ShallowCloneTo((Object3D*)haloClone);
                    ((Object3D*)((unsigned char*)haloClone))->SetFlag16();
                    npc->pHalo_10_ = haloClone;
                }
            }

            if (npc->pSprite_14_ != 0) {
                SetNPCScale_020408c8((struct Struct_0203d028_19*)npc, 0x8f, 0x8f, 0x8f);
            }
            else if (npc->pModelObject_18_ != 0) {
                ((Object3D*)((struct Struct_0203d028_18*)npc->pModelObject_18_))->SetScale(0x10a, 0x10a, 0x10a);
                SetNPCModelAnimationByIndex_02041598((struct Struct_0203d028_20*)npc->pModelObject_18_, placement->animationIndex_1e_, 0);
                if (npc->flags_0_ & 0x800) {
                    ((Object3D*)((unsigned char*)npc->pModelObject_18_))->SetFlag16();
                    ((Object3D*)((unsigned char*)npc->pModelObject_18_))->EnableFlag(0x2000000);
                    SetObject3DRotation_0203db34((unsigned char*)npc->pModelObject_18_, 0x4b5c, placement->angle_1c_, 0);
                }
                if (placement->animationName_58_ != 0) {
                    SetNPCModelAnimation_020415b0((struct NPCModel_0203d028_21*)npc->pModelObject_18_, placement->animationName_58_, 0);
                }
                if (placement->unknown_a_7_) {
                    TintNPCModelPalette_0203db44(npcManager, npc, allocator);
                }
            }
            else if (npc->pGameObject_1c_ != 0) {
                ((Object3D*)((struct Struct_0203d028_18*)npc->pGameObject_1c_))->SetScale(0x10a, 0x10a, 0x10a);
                func_02041628(npc->pGameObject_1c_, placement->animationIndex_1e_, 0);
                if (npc->flags_0_ & 0x800) {
                    ((Object3D*)((unsigned char*)npc->pGameObject_1c_))->SetFlag16();
                    SetObject3DRotation_0203db34((unsigned char*)npc->pGameObject_1c_, 0x4b5c, placement->angle_1c_, 0);
                }
                if (placement->animationName_58_ != 0) {
                    func_02041640(npc->pGameObject_1c_, placement->animationName_58_, 0);
                }
                int position[3];
                *(Vector3i*)position = *(Vector3i const*)((int*)((char*)npc->pGameObject_1c_ + 0x44));
                position[1] = GetGroundHeight_02018fbc(zone, position);
                *(Vector3i*)((int*)((char*)npc->pGameObject_1c_ + 0x44)) = *(Vector3i const*)position;
            }
            func_02040bfc((struct Struct_0203d028_22*)npc, placement->moveSpeed_38_);

            inline_0203d028_6(npc->pSprite_14_, placement->angleOffset_3c_);
        }

        i++;
        npcManager->npcCount_8c_++;
        npcData = npcData->pNext_10_;
    }

abort_unlock:
    BackgroundLoader::RemoveLockGlobal();
}
