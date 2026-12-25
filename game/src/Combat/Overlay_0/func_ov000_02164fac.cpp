#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/GPC.h"
#include "GameState/GameState.h"
#include "Resource/ActionDataTables.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02013fb4;
struct TextureVRAMArea_0203d028;
struct PartyMember_0205faf4_11;
struct ObjectArchiveLoadInfo_0203d028_11;
struct TextureVRAMArea_02015ef4_5;

extern "C" void* func_0202ae18(void);
extern "C" void UpdateLidSleep_02012de8(void);

extern "C" void ParseBACTData_ov000_0216d1c4(int, Struct_02013fb4*, int, int*);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void func_020d84f4(void);
extern "C" void* InitGPCReadPair_02079a3c(void* readPair);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int IsNPCCompanion_02061bd8(PartyMember_0205faf4_11* partyMember);
extern "C" void FormatPartyMemberAnimationName_02072c9c(int memberIndex, char* animationName);
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(ObjectArchiveLoadInfo_0203d028_11* loadInfo);
extern "C" void SetCombatantBattleState_02049c88(void* combatant, void* battleState);
extern "C" void SetCombatantFirstBACTEntry_ov000_02165480(void*, int);
struct Struct_ov000_02164fac;
extern "C" Struct_ov000_02164fac* func_02053c6c(unsigned char* arg0);
extern "C" void LoadCommonBattleGraphics_ov000_02166a94(void* battleScene);
#if defined(jpn)
extern "C" void func_0207ab68(ActionTables_02108e10* arg0, SafeAllocator* arg1);
#endif
extern "C" int GetAllocatorLayout_ov017_0219e008(void* gameResources);

extern const char data_ov000_02183960[];
extern const char data_ov000_02183976[];
extern const char data_ov000_02183983[];
extern const char data_ov000_0218399e[];
extern const char data_ov000_021839b8[];
extern const char data_ov000_021839c0[];
extern const char data_ov000_021839da[];
extern const char data_ov000_021839e2[];
extern const char data_ov000_021839e8[];

struct Struct_01ff91ac_11 { char unknown_0_[0x70]; };
struct Struct_ov000_02164fac_2 { char unknown_0_[0x70]; };
static inline SafeAllocator* inline_ov000_02164fac(GameResources* arg0, int arg1) { return &arg0->allocator_array_38[arg1]; }

struct Struct_ov000_02164fac_3 {
    char unknown_0_[4];
    int pBattleManagerAllocator_4_;
    char unknown_8_[0x44 - 0x8];
    SafeAllocator enemyAllocator_44_;
    SafeAllocator actionTextAllocator_58_;
#if defined(jpn)
    char unknown_6c_[0x1a8 - 0x6c];
    char enemyTextureArena_1bc_[0x21c - 0x1a8];
    unsigned char* pBattleSetup_2a0_;
    char unknown_220_[0x5914 - 0x220];
    int pFirstBACTEntry_5724_;
    char unknown_5918_[0x5e2c - 0x5918];
#else
    char unknown1_6c_[0x1bc - 0x6c];
    char enemyTextureArena_1bc_[0x2a0 - 0x1bc];
    unsigned char* pBattleSetup_2a0_;
    char unknown_2a4_[0x5724 - 0x2a4];
    int pFirstBACTEntry_5724_;
    char unknown_5728_[0x5c3c - 0x5728];
#endif
    Struct_01ff91ac_11 battleStates_5c3c_[4];
};

struct Struct_ov000_02164fac_4 {
    unsigned char gender_0_0_ : 1;
    unsigned char unknown_0_1_ : 7;
};

struct Struct_ov000_02164fac {
    char unknown_0_[0x49c];
    Struct_ov000_02164fac_4 unknown_49c_;
#if defined(jpn)
    char unknown_49d_[0x8b4 - 0x49d];
#else
    char unknown1_49d_[0x94c - 0x49d];
#endif
    int tactic_94c_;
};

#if defined(jpn)
#define INFO_NAME_ID 0xc
#else
#define INFO_NAME_ID 0x11
#endif

struct Struct_ov000_02164fac_5 {
    Object3D obj3D_0_;
    char unknown_ac_[0xc2 - 0xac];
    unsigned char flags_c2_;
#if defined(jpn)
    char unknown_c3_[0x144 - 0xc3];
    Struct_ov000_02164fac* pPartyMemberData_150_;
    unsigned char* pModelMemory_154_;
    char unknown_14c_[0x1b8 - 0x14c];
#else
    char unknown1_c3_[0x150 - 0xc3];
    Struct_ov000_02164fac* pPartyMemberData_150_;
    unsigned char* pModelMemory_154_;
    char unknown_158_[0x1c4 - 0x158];
#endif
    unsigned char* pNPCCompanionRecord_1c4_;
};

// USA: LoadBattleResources_ov000_02164fac
extern "C" ARM void LoadBattleResources_ov000_02164fac(Struct_ov000_02164fac_3* battleScene) {
    GPCReadPair reader;
    char filename[0x50];
    ObjectArchiveLoadInfo loadInfo;
    ObjectArchiveLoadInfo extraLoadInfo;
    unsigned int length;
    const void* defaultBACTData;
    unsigned int defaultBACTSize;
    char animationName[8];
    const void* modelBACTData;
    unsigned int modelBACTSize;
    int firstBACTEntry;
    Struct_ov000_02164fac_2* textureArenas;

    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    int* wireless = (int*)func_0202ae18();
    SafeAllocator* battleAllocator = inline_ov000_02164fac(gameResources, 7);
    textureArenas = (Struct_ov000_02164fac_2*)gameResources->unknown_2cc_;
    battleAllocator->Reset();
    ((TextureArena*)((TextureVRAMArea_0203d028*)&textureArenas[7]))->Reset();
    BackgroundLoader::AddLockGlobal();
    UpdateLidSleep_02012de8();
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
#if defined(jpn)
    func_0207ab68(actionTables, battleAllocator);
#else
    battleScene->actionTextAllocator_58_.Reset();
    func_02079cf8(actionTables, battleAllocator, &battleScene->actionTextAllocator_58_);
#endif
    UpdateLidSleep_02012de8();

    if (LoadFileIntoMemory(data_ov000_02183960, g_fileScratchSpace, &length)) {
        GetFileInNarc(g_fileScratchSpace, data_ov000_02183976, &defaultBACTData, &defaultBACTSize, 0);
        if (defaultBACTData != NULL) {
            UpdateLidSleep_02012de8();
            ParseBACTData_ov000_0216d1c4(battleScene->pBattleManagerAllocator_4_, (Struct_02013fb4*)defaultBACTData, defaultBACTSize, &battleScene->pFirstBACTEntry_5724_);
        }
    }
    if (IsLocalWirelessOn_0202b7d8(wireless)) {
        func_020d84f4();
    }

    unsigned char* outputBuffer = g_fileScratchSpace;
    int outputCapacity = 0x30000;
    InitGPCReadPair_02079a3c(&reader);
    const char* gpcFilePath = data_ov000_02183983;
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&reader.pGPCFile, &reader.machine, gpcFilePath, outputBuffer, &length, outputCapacity, false, 0)) {
        outputBuffer += length;
        outputCapacity -= length;

        for (int i = 0; i < 4; i++) {
            if (!IsPartyMemberInBattle_020a35e0(battleScene->pBattleSetup_2a0_, i)) {
                continue;
            }
            Struct_ov000_02164fac_5* partyMemberBase = (Struct_ov000_02164fac_5*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
            unsigned char* modelMemory;
            if (partyMemberBase == NULL || (modelMemory = partyMemberBase->pModelMemory_154_) == NULL) {
                continue;
            }

            SafeAllocator* allocator;
            UpdateLidSleep_02012de8();
            if (IsNPCCompanion_02061bd8((PartyMember_0205faf4_11*)partyMemberBase)) {
                partyMemberBase->obj3D_0_.Destroy();
                if (partyMemberBase->pNPCCompanionRecord_1c4_ != NULL) {
                    sprintf(filename, data_ov000_0218399e, partyMemberBase->pNPCCompanionRecord_1c4_[INFO_NAME_ID]);
                }
                allocator = (SafeAllocator*)(modelMemory + 4);
                allocator->Reset();
                ((TextureArena*)((TextureVRAMArea_0203d028*)(modelMemory + 0xcc)))->Reset();
                ((TextureArena*)((char*)(modelMemory + 0xcc)))->Restore();
                LoadFileIntoMemory(filename, g_fileScratchSpace, &length);
                outputBuffer = g_fileScratchSpace;
            } else {
                FormatPartyMemberAnimationName_02072c9c(i, animationName);
                if (partyMemberBase->pPartyMemberData_150_->unknown_49c_.gender_0_0_ == 1) {
                    animationName[0] = 'w';
                }
                sprintf(filename, data_ov000_021839b8, animationName);
                allocator = (SafeAllocator*)(modelMemory + 0x52c);
                DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &length, outputCapacity, filename);
            }

            if (length != 0) {
                partyMemberBase->obj3D_0_.RemoveAllAnimationPackages();
                ((SafeAllocator*)(modelMemory + 0x52c))->Reset();
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                loadInfo.allocator = allocator;
                loadInfo.unk_10 = 1;
                loadInfo.packageID = 0;
                loadInfo.unk_8 = length;
                loadInfo.fileData = outputBuffer;
                partyMemberBase->obj3D_0_.LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
            }

            SetCombatantBattleState_02049c88(partyMemberBase, &battleScene->battleStates_5c3c_[i]);
            UpdateLidSleep_02012de8();
            if (IsNPCCompanion_02061bd8((PartyMember_0205faf4_11*)partyMemberBase)) {
                ((TextureArena*)((char*)(modelMemory + 0xcc)))->Save();
                if (partyMemberBase->pNPCCompanionRecord_1c4_ != NULL) {
                    sprintf(filename, data_ov000_021839c0, partyMemberBase->pNPCCompanionRecord_1c4_[INFO_NAME_ID]);
                }
                LoadFileIntoMemory(filename, g_fileScratchSpace, &length);
                outputBuffer = g_fileScratchSpace;
            } else {
                animationName[0] = 'm';
                sprintf(filename, data_ov000_021839da, animationName);
                DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &length, outputCapacity, filename);
            }

            if (length != 0) {
                partyMemberBase->obj3D_0_.RemoveAnimationPackageByID(1);
                ((SafeAllocator*)(modelMemory + 0x540))->Reset();
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&extraLoadInfo);
                extraLoadInfo.unk_10 = 1;
                extraLoadInfo.packageID = 1;
                extraLoadInfo.allocator = (SafeAllocator*)(modelMemory + 0x540);
                extraLoadInfo.unk_8 = length;
                extraLoadInfo.fileData = outputBuffer;
                partyMemberBase->obj3D_0_.LoadFromCCHROrCMOTArchive(&extraLoadInfo, NULL);
                if (FindFilesInNarcBySubstring(outputBuffer, data_ov000_021839e2, &modelBACTData, &modelBACTSize, 1)) {
                    ParseBACTData_ov000_0216d1c4((int)(modelMemory + 0x540), (Struct_02013fb4*)modelBACTData, modelBACTSize, &firstBACTEntry);
                    SetCombatantFirstBACTEntry_ov000_02165480(partyMemberBase, firstBACTEntry);
                }
            }

            partyMemberBase->flags_c2_ |= 0x20;
            partyMemberBase->obj3D_0_.MaybeSetRegularAnimation(data_ov000_021839e8, 0);
            if (IsNPCCompanion_02061bd8((PartyMember_0205faf4_11*)partyMemberBase)) {
                Struct_ov000_02164fac* partyMemberData = func_02053c6c((unsigned char*)partyMemberBase);
                if (partyMemberData != NULL) {
                    partyMemberData->tactic_94c_ = 0;
                }
            }
            if (IsLocalWirelessOn_0202b7d8(wireless)) {
                func_020d84f4();
            }
        }
    }

    BackgroundLoader::RemoveLockGlobal();
    UpdateLidSleep_02012de8();
    LoadCommonBattleGraphics_ov000_02166a94(battleScene);
#if defined(jpn)
    unsigned int bufferSize = battleAllocator->GetMaxPossibleAllocation();
#else
    unsigned int bufferSize = 0x26a80;
#endif
    void* bufferStart = battleAllocator->Allocate(bufferSize);
    if (bufferStart != NULL) {
        battleScene->enemyAllocator_44_.CreateTypeA(bufferStart, bufferSize);
    }
    if (GetAllocatorLayout_ov017_0219e008(gameResources) == 0) {
        ((TextureArena*)((TextureVRAMArea_02015ef4_5*)gameResources->unknown_2cc_))->CreateDescendant((TextureArena*)((TextureVRAMArea_02015ef4_5*)battleScene->enemyTextureArena_1bc_));
    } else {
        ((TextureArena*)((TextureVRAMArea_02015ef4_5*)&textureArenas[7]))->CreateDescendant((TextureArena*)((TextureVRAMArea_02015ef4_5*)battleScene->enemyTextureArena_1bc_));
    }
    reader.Reset();
    ZeroDestroyGPCPointer(&reader.pGPCFile);
}
