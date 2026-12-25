#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000];
#include <Filesystem/FileIO.h>
#include <Filesystem/BackgroundLoader.h>
#include <Resource/GameResources.h>
#include <World/Object3D.h>
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


struct Struct_ov000_02166a94_2 { int polygonID_0_; char unknown_4_[0x84]; };
struct Struct_ov000_02166a94_3 {
    char unknown_0_[4];
    SafeAllocator* pBattleManagerAllocator_4_;
#if defined(jpn)
    char unknown_8_[0xe20 - 8];
    void* pCombatantSlots_ea4_;
    char unknown_e24_[0x57f0 - 0xe24];
    Struct_ov000_02166a94_2 cursorSprites_5600_[2];
    char unknown_5900_[0x5ca0 - 0x5900];
    Object3D targetArrows_5ab0_[2];
    char unknown_5df8_[0x71ec - 0x5df8];
#else
    char unknown1_8_[0xea4 - 8];
    void* pCombatantSlots_ea4_;
    char unknown_ea8_[0x5600 - 0xea8];
    Struct_ov000_02166a94_2 cursorSprites_5600_[2];
    char unknown_5710_[0x5ab0 - 0x5710];
    Object3D targetArrows_5ab0_[2];
    char unknown_5c08_[0x6ffc - 0x5c08];
#endif
    char hitsBanner_6ffc_[4];
};
struct Struct_ov000_02166a94_4 {
    char unknown_0_[0x230];
    char textureArena_230_[4];
};
struct EffectManager_02057de0_2;
struct ObjectArchiveLoadInfo_0203d028_11 { int unknown_0_[8]; };
union Struct_ov000_02166a94 { ObjectArchiveLoadInfo_0203d028_11 clearableLoadInfo_0_; ObjectArchiveLoadInfo archiveLoadInfo_0_; };
struct Struct_020d6d18_2;
struct Struct_020d6d90_3;
struct Struct_020d76fc;
struct Struct_020d6ec8;
extern "C" EffectManager_02057de0_2* GetEffectManager_02057924();
extern "C" void func_020c9be0();
extern "C" void LoadEffectResource_02057de0(EffectManager_02057de0_2*, int, SafeAllocator*, int, int);
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(ObjectArchiveLoadInfo_0203d028_11*);
extern "C" void func_ov000_02182114(char*);
extern "C" void func_ov000_0218214c(void*, SafeAllocator*, const void*);
extern "C" char* GetBattleNumberPopups_02039e70();
extern "C" void ResetBattleNumberPopups_02039e7c(void*);
extern "C" void LoadBattleNumberPopupSprites_02039f04(char*, int, const void*);
extern "C" void func_020d6d18(Struct_020d6d18_2*);
extern "C" void func_020d6d90(Struct_020d6d90_3*, const void*, SafeAllocator*, char*);
extern "C" void func_020d76fc(Struct_020d76fc*);
extern "C" void func_020d771c(unsigned char*);
extern "C" void InitCombatantSlotsAllocator_020d6ec8(Struct_020d6ec8*, SafeAllocator*);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void*, int);
extern const char gBattleArchivePath_ov000_02183a5a[], gMonsterDeathEffectFileName_ov000_02183a6f[], gTargetArrowModelFileNameFormat_ov000_02183a7a[], gBattleCursorSpriteFileName_ov000_02183a85[], gOtherMemberBattleCursorSpriteFileName_ov000_02183a93[];
extern const char gBattleHitEffectFileNameTable_ov000_02183910[][16];
struct Struct_ov000_02183028 {
    int effectFileNumbers_0_[3];
    int inline_ov000_02166a94(int arg0) const { return effectFileNumbers_0_[arg0]; }
};
extern int data_ov000_021838fc[];
extern Struct_ov000_02183028 data_ov000_02183028;

// USA: LoadCommonBattleGraphics_ov000_02166a94
extern "C" ARM void LoadCommonBattleGraphics_ov000_02166a94(Struct_ov000_02166a94_3* battleScene) {
    SafeAllocator* firstAllocator;
    Struct_ov000_02166a94_4* textureArenas;
    EffectManager_02057de0_2* effectManager;
    SafeAllocator* sixthAllocator;
    GameResources* gameResources = GetGameResources();
    effectManager = GetEffectManager_02057924();
    firstAllocator = &gameResources->allocator_array_38[0];
    sixthAllocator = &gameResources->allocator_array_38[5];
    textureArenas = (Struct_ov000_02166a94_4*)gameResources->unknown_2cc_;
    unsigned int fileSize;
    const void* fileData;
    BackgroundLoader::AddLockGlobal();
    if (!LoadFileIntoMemory(gBattleArchivePath_ov000_02183a5a, g_fileScratchSpace, &fileSize)) func_020c9be0();
    ((TextureArena*)(textureArenas->textureArena_230_))->Restore();
    if (GetFileInNarc(g_fileScratchSpace, gMonsterDeathEffectFileName_ov000_02183a6f, &fileData, &fileSize, 0)) {
        void* effectFileData = firstAllocator->Allocate(fileSize);
        if (effectFileData) {
            memcpy(effectFileData, fileData, fileSize);
            LoadEffectResource_02057de0(effectManager, 2, firstAllocator, (int)effectFileData, fileSize);
        }
    }
    SafeAllocator* fileAllocators[4] = {firstAllocator, battleScene->pBattleManagerAllocator_4_, battleScene->pBattleManagerAllocator_4_, battleScene->pBattleManagerAllocator_4_};
    SafeAllocator* resourceAllocators[4] = {sixthAllocator, sixthAllocator, battleScene->pBattleManagerAllocator_4_, battleScene->pBattleManagerAllocator_4_};
    long effectIndex;
    SafeAllocator** fileAllocator;
    SafeAllocator** resourceAllocator;
    effectIndex = 0;
    fileAllocator = fileAllocators;
    resourceAllocator = resourceAllocators;
    for (; data_ov000_021838fc[effectIndex] >= 0; ++effectIndex, ++fileAllocator, ++resourceAllocator) {
        if (GetFileInNarc(g_fileScratchSpace, gBattleHitEffectFileNameTable_ov000_02183910[effectIndex], &fileData, &fileSize, 0)) {
            void* effectFileData = (*fileAllocator)->Allocate(fileSize);
            if (effectFileData) {
                memcpy(effectFileData, fileData, fileSize);
                LoadEffectResource_02057de0(effectManager, data_ov000_021838fc[effectIndex], *resourceAllocator, (int)effectFileData, fileSize);
            }
        }
    }
    Object3D* targetArrows[3] = {};
    targetArrows[0] = &battleScene->targetArrows_5ab0_[0];
    targetArrows[1] = &battleScene->targetArrows_5ab0_[1];
    char filename[80];
    Struct_ov000_02166a94 loadInfo;
    Object3D* const* targetArrowList;
    Struct_ov000_02183028* effectFileNumberTable;
    long i;
    Object3D* targetArrow;
    for (i = 0; data_ov000_02183028.effectFileNumbers_0_[i] > 0; ++i) {
        effectFileNumberTable = &data_ov000_02183028;
        sprintf(filename, gTargetArrowModelFileNameFormat_ov000_02183a7a, effectFileNumberTable->inline_ov000_02166a94(i));
        GetFileInNarc(g_fileScratchSpace, filename, &fileData, &fileSize, 0);
        if (fileData) {
            targetArrowList = targetArrows;
            targetArrow = targetArrowList[i];
            ClearObjectArchiveLoadInfo_0203dafc(&loadInfo.clearableLoadInfo_0_);
            const void* chrFileData;
            int chrFileSize;
            chrFileSize = fileSize;
            chrFileData = fileData;
            loadInfo.archiveLoadInfo_0_.unk_10 = 1;
            loadInfo.archiveLoadInfo_0_.fileData = chrFileData;
            loadInfo.archiveLoadInfo_0_.allocator = sixthAllocator;
            loadInfo.archiveLoadInfo_0_.unk_8 = chrFileSize;
            targetArrow->Initialize();
            targetArrow->LoadFromCHRArchive(&loadInfo.archiveLoadInfo_0_);
            targetArrow->SetScale(0x10a, 0x10a, 0x10a);
        }
    }
    if (GetFileInNarc(g_fileScratchSpace, gBattleCursorSpriteFileName_ov000_02183a85, &fileData, &fileSize, 0)) {
        ((SPRSprite*)(&battleScene->cursorSprites_5600_[0]))->LoadFromSPR((const void*)((int)fileData), fileSize, (SafeAllocator*)((int)sixthAllocator));
        battleScene->cursorSprites_5600_[0].polygonID_0_ = 0x3e;
    }
    if (GetFileInNarc(g_fileScratchSpace, gOtherMemberBattleCursorSpriteFileName_ov000_02183a93, &fileData, &fileSize, 0)) {
        ((SPRSprite*)(&battleScene->cursorSprites_5600_[1]))->LoadFromSPR((const void*)((int)fileData), fileSize, (SafeAllocator*)((int)sixthAllocator));
        battleScene->cursorSprites_5600_[1].polygonID_0_ = 0x3e;
    }
    char* hitsBanner = battleScene->hitsBanner_6ffc_;
    func_ov000_02182114(hitsBanner);
    func_ov000_0218214c(hitsBanner, sixthAllocator, g_fileScratchSpace);
    char* battleNumberPopups = GetBattleNumberPopups_02039e70();
    ResetBattleNumberPopups_02039e7c(battleNumberPopups);
    LoadBattleNumberPopupSprites_02039f04(battleNumberPopups, (int)sixthAllocator, g_fileScratchSpace);
    ((TextureArena*)(textureArenas->textureArena_230_))->Save();
    battleScene->pCombatantSlots_ea4_ = sixthAllocator->Allocate(0xa48);
    func_020d6d18((Struct_020d6d18_2*)battleScene->pCombatantSlots_ea4_);
    func_020d6d90((Struct_020d6d90_3*)battleScene->pCombatantSlots_ea4_, g_fileScratchSpace, sixthAllocator, textureArenas->textureArena_230_);
    func_020d76fc((Struct_020d76fc*)battleScene->pCombatantSlots_ea4_);
    func_020d771c((unsigned char*)battleScene->pCombatantSlots_ea4_);
    InitCombatantSlotsAllocator_020d6ec8((Struct_020d6ec8*)battleScene->pCombatantSlots_ea4_, battleScene->pBattleManagerAllocator_4_);
    ((TextureArena*)(textureArenas->textureArena_230_))->Restore();
    ((TextureArena*)(textureArenas->textureArena_230_))->Save();
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x40);
    BackgroundLoader::RemoveLockGlobal();
}
