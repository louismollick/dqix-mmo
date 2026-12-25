#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Filesystem/NarcHandle.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
extern "C" char* strcpy(char*, const char*);
extern "C" int sprintf(char*, const char*, ...);
extern "C" char* strstr(const char*, const char*);

struct NPCSpriteCache_0203d028_6;
struct NPCManager_0203cfb4;
struct Struct_02013fb4;
struct NPCManager_0203dce4_2;
struct Struct_ov017_021a2c14 { int unknown_0_; Vector3i position_4_; };
struct Struct_ov017_021a2c14_2 { unsigned int flags_0_; unsigned char unknown_4_[0x10]; Struct_ov017_021a2c14* pSprite_14_; Object3D* pModelObject_18_; };
#if defined(jpn)
enum { Enum_ov017_021a2c14_1500 = 0x58c };
#else
enum { Enum_ov017_021a2c14_1500 = 0x5dc };
#endif
extern "C" void* GetNPCManager_0203cf4c();
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" int GetStoryStep_020107d0(char*);
extern "C" int GetStorySubStep_02010804(char*);
extern "C" void ResetNPCManager_0203cfb4(NPCManager_0203cfb4*);
extern "C" NPCSpriteCache_0203d028_6* GetNPCSpriteCache_0203d004(void*);
extern "C" void InitNPCSpriteCache_020401fc(NPCSpriteCache_0203d028_6*, unsigned int, SafeAllocator*);
extern "C" void* GetNPCPlacementList_0203cffc(void*);
extern "C" void* GetNPCDataList_0203cff4(void*);
extern "C" void ClearNPCPlacementList_0206da74(int*);
extern "C" void ClearNPCDataList_02064e20(int*);
extern "C" void ParseNPCPlacementFile_0206da80(void*, int, int, int, int, SafeAllocator*, const void*, int);
extern "C" void func_02064e2c(int, int, int, Struct_02013fb4*, int);
extern "C" void func_02064e88(void*, void*, SafeAllocator*);
extern "C" void CreateZoneNPCs_0203d028(void*, int, SafeAllocator*, unsigned char*);
extern "C" void func_0203e2c4(void*, unsigned short);
extern "C" void* GetZone3D_02012fe4();
extern "C" Struct_ov017_021a2c14_2* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
extern "C" int GetGroundHeight_02018fbc(void*, Vector3i*);
extern char gZoneNPCArchivePathFormat_ov017_021d76a6[];
extern char gArchiveMountName_ov017_021d76bb[];
extern char gNPCPlacementFileNameSuffix_ov017_021d76bf[];
extern char gNPCFileNameSuffix_ov017_021d76c9[];
extern char gQuestersRestZonePrefix_ov017_021d76d1[];
extern char gQuestersRestGuestExcludedZonePrefix_ov017_021d76d4[];

// USA: LoadZoneNPCs_ov017_021a2c14
extern "C" ARM int LoadZoneNPCs_ov017_021a2c14(GameResources* gameResources, Zone3D_StructPtr_8* mapListEntry) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* npcManager = GetNPCManager_0203cf4c();
    SafeAllocator* allocator = &gameResources->allocator_array_38[7];
    unsigned char* textureArena = reinterpret_cast<unsigned char*>(gameResources) + Enum_ov017_021a2c14_1500;
    int zoneId = mapListEntry->unknown_0_;
    int storyChapter = GetStoryChapter_0201079c((char*)gameState);
    int storyStep = GetStoryStep_020107d0((char*)gameState);
    int storySubStep = GetStorySubStep_02010804((char*)gameState);
    ResetNPCManager_0203cfb4((NPCManager_0203cfb4*)npcManager);
    if (loader->GetNumQueuedTasks() > 0) return 0;
    char archivePath[0x50];
    NarcHandle narc;
    NitroVM machine;
    char placeFilePath[0x50];
    char npcFilePath[0x50];
    char mapPrefix[8];
    unsigned int archiveSize;
    strcpy(mapPrefix, mapListEntry->mapShortName_);
    mapPrefix[3] = 0;
    if (mapPrefix[0] == 'F') mapPrefix[1] = 0;
    BackgroundLoader::AddLockGlobal();
    sprintf(archivePath, gZoneNPCArchivePathFormat_ov017_021d76a6, mapPrefix);
    if (!LoadFileIntoMemory(archivePath, g_fileScratchSpace, &archiveSize)) {
        InitNPCSpriteCache_020401fc(GetNPCSpriteCache_0203d004(npcManager), 12, allocator);
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    if (!narc.Initialize(gArchiveMountName_ov017_021d76bb, g_fileScratchSpace)) {
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    NitroVM_Initialize(&machine);
    unsigned int placeFileIndex;
    unsigned int npcFileIndex;
    int entrySize;
    void* placementList = GetNPCPlacementList_0203cffc(npcManager);
    ClearNPCPlacementList_0206da74((int*)placementList);
    placeFileIndex = 0;
    while (PrepareReadFileInNARCByID(&machine, &narc, placeFileIndex)) {
        NitroVM_WriteOutFilePath(&machine, placeFilePath, 0x50);
        const void* placeFile = narc.GetFileByIndex(placeFileIndex);
        entrySize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
        if (strstr(placeFilePath, gNPCPlacementFileNameSuffix_ov017_021d76bf)) {
            ParseNPCPlacementFile_0206da80(placementList, storyChapter, storyStep, storySubStep, zoneId, allocator, placeFile, entrySize);
        }
        NitroVM_FinishRead(&machine);
        ++placeFileIndex;
    }
    void* npcDataList = GetNPCDataList_0203cff4(npcManager);
    ClearNPCDataList_02064e20((int*)npcDataList);
    npcFileIndex = 0;
    while (PrepareReadFileInNARCByID(&machine, &narc, npcFileIndex)) {
        NitroVM_WriteOutFilePath(&machine, npcFilePath, 0x50);
        const void* npcFile = narc.GetFileByIndex(npcFileIndex);
        entrySize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
        if (strstr(npcFilePath, gNPCFileNameSuffix_ov017_021d76c9)) {
            func_02064e2c((int)npcDataList, (int)placementList, (int)allocator, (Struct_02013fb4*)npcFile, entrySize);
            if (strstr(npcFilePath, gQuestersRestZonePrefix_ov017_021d76d1) && !strstr(npcFilePath, gQuestersRestGuestExcludedZonePrefix_ov017_021d76d4)) {
                func_02064e88(npcDataList, placementList, allocator);
            }
        }
        NitroVM_FinishRead(&machine);
        ++npcFileIndex;
    }
    narc.Destroy();
    BackgroundLoader::RemoveLockGlobal();
    CreateZoneNPCs_0203d028(npcManager, 0, allocator, textureArena);
    func_0203e2c4(npcManager, zoneId);
    void* zone = GetZone3D_02012fe4();
    for (int i = 0; i < 32; ++i) {
        Struct_ov017_021a2c14_2* npc = GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)npcManager, i);
        if (!npc || (npc->flags_0_ & 0x800) || (npc->flags_0_ & 0x1000)) continue;
        if (npc->pSprite_14_) {
            Vector3i position = npc->pSprite_14_->position_4_;
            position.y = GetGroundHeight_02018fbc(zone, &position);
            npc->pSprite_14_->position_4_ = position;
        } else if (npc->pModelObject_18_) {
            Vector3i position = npc->pModelObject_18_->position_;
            position.y = GetGroundHeight_02018fbc(zone, &position);
            npc->pModelObject_18_->position_ = position;
        }
    }
    return 1;
}
