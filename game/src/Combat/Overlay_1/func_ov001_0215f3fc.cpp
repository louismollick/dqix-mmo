#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include <Combat/WorkRecord.h>
#include <std_library_functions.h>

#if defined(jpn)
#define data_ov001_021657ce data_ov001_02166d92
#endif

struct Struct_0203e03c;
struct Struct_0203dd10;
struct Struct_0203d028_19;
struct Struct_ov001_0215f3fc_3
{
    int unknown_0_;
    int unknown_4_;
};
struct Struct_0203d028_14
{
    void* pSpriteCache_0_;
    char unknown_4_[0x4c];
    unsigned int unknown_50_;
};
struct Struct_ov001_0215f3fc_4
{
    char unknown_0_[8];
    void* unknown_8_;
    NPCPlacement_0206bf2c* unknown_c_;
    char unknown_10_[4];
    Struct_0203d028_14* pSprite_14_;
    char unknown_18_[8];
};
struct Struct_ov001_0215f3fc_5
{
    unsigned short unknown_0_;
    unsigned char npcType_2_;
    unsigned char unknown_3_;
#if defined(jpn)
    char unknown1_4_[0xc];
#endif
    char resourceName_4_[16];
};
struct Struct_ov001_0215f3fc
{
    char textureArena_0_[0x70];
};
struct Struct_ov001_0215f3fc_2
{
#if defined(jpn)
    char unknown_0_[0x27c];
#else
    char unknown1_0_[0x2cc];
#endif
    Struct_ov001_0215f3fc textureArenas_2cc_[33];
};
extern "C" void* GetNPCManager_0203cf4c();
extern "C" int GetResources_0200fb8c(int*);
extern "C" const char* GetScriptValueAsString_ov017_021d612c(void*);
extern "C" int FindFreeNPCSlot_0203e03c(Struct_0203e03c*);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);
extern "C" unsigned int LoadFileToScratchSpace_ov001_0215a750(const char*, void**);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(Struct_ov001_0215f3fc_3*);
extern "C" void InitNPC_020404c0(int*);
extern "C" void InitNPCSprite_0203c794(void*);
extern "C" void* GetNPCSpriteCache_0203d004(void*);
extern "C" void SetNPCPlacement_02040530(int*, int);
extern "C" void SetNPCData_02040520(int*, int);
extern "C" void LoadNPCSprite_0203f02c(Struct_0203d028_14*, int, int, char*, int, int);
extern "C" void SetNPCSpriteAnimation_0203f138(Struct_0203d028_14*, int);
extern "C" void SetNPCScale_020408c8(Struct_0203d028_19*, short, short, short);
extern "C" void SetNPCByIndex_0203dd10(Struct_0203dd10*, unsigned int, int);
extern const char gSPRExtension_ov001_021657ad[];
extern const char gNPCSpritePathFormat_ov001_021657b2[];
extern const char gNPCSpriteBaseNamePathFormat_ov001_021657be[];
extern SafeAllocator* data_ov001_021658b8[];
extern const char data_ov001_021657ce[];
extern const char gStringFormat_ov001_021657d1[];

// USA: RunCreateSpriteNPCScriptCommand_ov001_0215f3fc
extern "C" ARM int RunCreateSpriteNPCScriptCommand_ov001_0215f3fc(Struct_ov001_0215f3fc_3* args, int argCount)
{
    GameState* gameState = GameState::GetInstance();
    void* npcManager = GetNPCManager_0203cf4c();
    Struct_ov001_0215f3fc_2* gameResources = (Struct_ov001_0215f3fc_2*)GetResources_0200fb8c((int*)gameState);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (!gameResources)
    {
        return 0;
    }
    const char* spriteName = GetScriptValueAsString_ov017_021d612c(args++);
    int npcIndex = FindFreeNPCSlot_0203e03c((Struct_0203e03c*)npcManager);
    if (npcIndex == -1)
    {
        return 0;
    }
    SetScriptRefInt_ov017_021d6134(args++, npcIndex);
    if (npcIndex >= 32)
    {
        return 0;
    }
    char path[80];
    if (strstr(spriteName, gSPRExtension_ov001_021657ad))
    {
        sprintf(path, gNPCSpritePathFormat_ov001_021657b2, spriteName);
    }
    else
    {
        sprintf(path, gNPCSpriteBaseNamePathFormat_ov001_021657be, spriteName);
    }
    void* fileData;
    unsigned int fileSize;
    int isLoaderLocked = 0;
    backgroundLoader->GetLoadedFileByName(path, &fileData, &fileSize);
    if (!fileData)
    {
        BackgroundLoader::AddLockGlobal();
        isLoaderLocked = 1;
        if (!LoadFileToScratchSpace_ov001_0215a750(path, &fileData))
        {
            BackgroundLoader::RemoveLockGlobal();
            return 0;
        }
    }
    int allocatorIndex = 0;
    if (argCount >= 3)
    {
        allocatorIndex = GetScriptValueAsInt_ov017_021d60f4(args++);
    }
    SafeAllocator* allocator = data_ov001_021658b8[allocatorIndex];
    int textureArenaIndex = 27;
    if (argCount >= 4)
    {
        textureArenaIndex = GetScriptValueAsInt_ov017_021d60f4(args);
    }
    Struct_ov001_0215f3fc_4* npc = (Struct_ov001_0215f3fc_4*)allocator->Allocate(0x20);
    if (!npc)
    {
        if (isLoaderLocked)
        {
            BackgroundLoader::RemoveLockGlobal();
        }
        return 0;
    }
    InitNPC_020404c0((int*)npc);
    NPCPlacement_0206bf2c* placement = (NPCPlacement_0206bf2c*)allocator->Allocate(0x78);
    if (!placement)
    {
        if (isLoaderLocked)
        {
            BackgroundLoader::RemoveLockGlobal();
        }
        return 0;
    }
    InitNPCPlacement_0206bf2c(placement);
#if defined(jpn)
    enum { Enum_ov001_0215f3fc_20 = 0x20 };
#else
    enum { Enum_ov001_0215f3fc_20 = 0x14 };
#endif
    Struct_ov001_0215f3fc_5* npcData = (Struct_ov001_0215f3fc_5*)allocator->Allocate(Enum_ov001_0215f3fc_20);
    if (!npcData)
    {
        if (isLoaderLocked)
        {
            BackgroundLoader::RemoveLockGlobal();
        }
        return 0;
    }
    memset(npcData, 0, Enum_ov001_0215f3fc_20);
    npc->pSprite_14_ = (Struct_0203d028_14*)allocator->Allocate(0x9c);
    if (!npc->pSprite_14_)
    {
        if (isLoaderLocked)
        {
            BackgroundLoader::RemoveLockGlobal();
        }
        return 0;
    }
    InitNPCSprite_0203c794(npc->pSprite_14_);
    void* spriteCache = GetNPCSpriteCache_0203d004(npcManager);
    if (npc->pSprite_14_)
    {
        npc->pSprite_14_->pSpriteCache_0_ = spriteCache;
    }
    npcData->npcType_2_ = 3;
    if (strstr(spriteName, gSPRExtension_ov001_021657ad))
    {
        int nameLength = 5;
        if (strstr(spriteName, data_ov001_021657ce))
        {
            nameLength = 7;
            npc->pSprite_14_->unknown_50_ |= 8;
        }
        memcpy(npcData->resourceName_4_, spriteName, nameLength);
        npcData->resourceName_4_[nameLength] = 0;
    }
    else
    {
        sprintf(npcData->resourceName_4_, gStringFormat_ov001_021657d1, spriteName);
    }
    SetNPCPlacement_02040530((int*)npc, (int)placement);
    SetNPCData_02040520((int*)npc, (int)npcData);
    Struct_ov001_0215f3fc* textureArenas = gameResources->textureArenas_2cc_;
    char* textureArena = textureArenas[textureArenaIndex].textureArena_0_;
    unsigned int spriteFileSize = fileSize;
    void* spriteFileData = fileData;
    if (npc->pSprite_14_)
    {
        LoadNPCSprite_0203f02c(npc->pSprite_14_, (int)(path + 9), (int)allocator,
            textureArena, (int)spriteFileData, spriteFileSize);
    }
    if (npc->pSprite_14_)
    {
        SetNPCSpriteAnimation_0203f138(npc->pSprite_14_, 1);
    }
    if (isLoaderLocked)
    {
        BackgroundLoader::RemoveLockGlobal();
    }
    SetNPCScale_020408c8((Struct_0203d028_19*)npc, 0x8f, 0x8f, 0x8f);
    SetNPCByIndex_0203dd10((Struct_0203dd10*)npcManager, npcIndex, (int)npc);
    return 1;
}
