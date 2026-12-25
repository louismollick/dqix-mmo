#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/GPC.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/TextureArena.h"
#include "Filesystem/FileIO.h"

struct Struct_0206f01c_2;
struct Struct_ov017_021a28a8 {
#if defined(jpn)
    char unknown_0_[0x40];
#else
    char unknown1_0_[0x44];
#endif
    char monsterIds_44_[0x2b4];
    char monsterTable_2f8_[0xc];
    char fieldMonsterList_304_[0xc];
};
struct Struct_ov017_021a28a8_2 { int unknown_0_; int pModelName_4_; };
struct Struct_ov017_021a28a8_3 { Object3D obj3D_0_; int unknown_ac_; };
struct Struct_ov017_021a28a8_4 {
#if defined(jpn)
    char unknown_0_[0xf2c];
#else
    char unknown1_0_[0x113c];
#endif
    SafeAllocator monsterModelAllocator_113c_;
    char monsterTextureArena_1150_[0x20];
};

extern "C" void ClearEffectResourcesAndMonsterModelTemplates_ov017_021a27e8(void*);
extern "C" Struct_ov017_021a28a8* FindCurrentActiveZone_02027cb0();
extern "C" int GetZoneMonsterIdCount_0209c0ec(char*);
extern "C" int GetZoneMonsterId_0209c0a8(void*, int);
extern "C" Struct_ov017_021a28a8_2* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" void* FindFieldMonsterData_0206ef18(void*, int);
extern "C" void RecordErrorCode_0209953c(unsigned short);
extern "C" void InitMonsterModelTemplate_02072ac4(void*);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern "C" void func_ov017_021a2b1c(void*);
extern char gEnemyModelArchivePath_ov017_021d7668[];
extern char gFieldMonsterFileNameFormat_ov017_021d7680[];
extern char gCCHRExtension_ov017_021d7689[];

// USA: LoadZoneMonsterModelTemplates_ov017_021a28a8
// JPN: func_ov017_021a3338
extern "C" ARM void LoadZoneMonsterModelTemplates_ov017_021a28a8(Struct_ov017_021a28a8_4* gameResources) {
    GameState* gameState = GameState::GetInstance();
    SafeAllocator* allocator = &gameResources->monsterModelAllocator_113c_;
    char* textureArena = gameResources->monsterTextureArena_1150_;
    ClearEffectResourcesAndMonsterModelTemplates_ov017_021a27e8(gameResources);
    Struct_ov017_021a28a8* activeZone = FindCurrentActiveZone_02027cb0();
    if (!activeZone) return;
    Struct_ov017_021a28a8_3* modelTemplates = (Struct_ov017_021a28a8_3*)allocator->Allocate(GetZoneMonsterIdCount_0209c0ec(activeZone->monsterIds_44_) * 0xb0);
    if (!modelTemplates) return;
    ((TextureArena*)(textureArena))->Restore();
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    GPCReadPair gpcReadPair;
    GPCReadPair* pair = &gpcReadPair;
    ZeroInitGPCPointer(&gpcReadPair.pGPCFile);
    pair->ZeroInitializeMachine();
    unsigned int headerDecompressedLength;
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, gEnemyModelArchivePath_ov017_021d7668, g_fileScratchSpace, &headerDecompressedLength, 0x30000, false, 0)) {
        unsigned int outputOffset = headerDecompressedLength;
        unsigned int outputCapacity = 0x30000 - outputOffset;
        for (int i = 0; i < GetZoneMonsterIdCount_0209c0ec(activeZone->monsterIds_44_); ++i) {
            int monsterId = GetZoneMonsterId_0209c0a8(activeZone->monsterIds_44_, i);
            Struct_ov017_021a28a8_2* monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)activeZone->monsterTable_2f8_, (short)monsterId);
            void* fieldMonsterData = FindFieldMonsterData_0206ef18(activeZone->fieldMonsterList_304_, (short)monsterId);
            if (monsterData && fieldMonsterData) {
                char filename[16];
                sprintf(filename, gFieldMonsterFileNameFormat_ov017_021d7680, monsterData->pModelName_4_);
                unsigned int decompressedLength = 0;
                if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, g_fileScratchSpace + outputOffset, &decompressedLength, outputCapacity, filename)) {
                    const void* fileData;
                    unsigned int fileSize;
                    if (FindFilesInNarcBySubstring(g_fileScratchSpace + outputOffset, gCCHRExtension_ov017_021d7689, &fileData, &fileSize, 1)) {
                        unsigned int decompressedSize;
                        void* cchrData = DecompressLZ77FileIntoAllocatedSpace(allocator, fileData, &decompressedSize);
                        if (!cchrData) {
                            RecordErrorCode_0209953c(3);
                        } else {
                            InitMonsterModelTemplate_02072ac4(&modelTemplates[i]);
                            modelTemplates[i].obj3D_0_.unknown_2_ = monsterId;
                            ObjectArchiveLoadInfo loadInfo;
                            loadInfo.fileData = cchrData;
                            loadInfo.unk_8 = decompressedSize;
                            loadInfo.unk_0 = 0;
                            loadInfo.unk_10 = 0;
                            loadInfo.unk_14 = 0;
                            loadInfo.unk_18 = 0;
                            loadInfo.packageID = 0;
                            loadInfo.allocator = allocator;
                            if (modelTemplates[i].obj3D_0_.LoadFromCCHROrCMOTArchive(&loadInfo, 0)) {
                                SetGameObjectByIndex_0200fd38(gameState, i + 7, (GameObject*)&modelTemplates[i]);
                            } else RecordErrorCode_0209953c(3);
                        }
                    }
                }
            }
        }
        gpcReadPair.Reset();
    }
    BackgroundLoader::RemoveLockGlobal();
    ((TextureArena*)(textureArena))->Save();
    func_ov017_021a2b1c(gameResources);
    gpcReadPair.Reset();
    ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
}
