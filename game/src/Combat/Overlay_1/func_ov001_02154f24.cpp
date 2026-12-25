#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include <GameState/GameState.h>
#include <Resource/Brightness.h>
#include <Filesystem/BackgroundLoader.h>
#include <NitroSDK/Memory/AllocatorUnion.h>
#include <NitroSDK/Memory/HMRFAllocator.h>
#include <std_library_functions.h>

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif


struct NPCManager_0203cf58;
struct EventSyncEntry_020e385c;
struct Struct_ov001_02154f24_3
{
    char unknown_0_[8];
    unsigned short eventId_8_;
    unsigned short state_a_;
    char unknown_c_[7];
    unsigned char isEvsptLv5Event_13_;
    char unknown_14_[4];
    unsigned short syncEventId_18_;
    char unknown_1a_[0x3e - 0x1a];
    char filename_3e_[0x50 - 0x3e];
    unsigned short flags_50_;
    char unknown_52_[0x74 - 0x52];
    int loadTaskId_74_;
#if !defined(jpn)
    int textLoadTaskId_78_;
#endif
    SafeAllocator eventAllocator_7c_;
    unsigned int fieldObjectHeapSize_90_;
    char unknown_94_[8];
    unsigned char isZoneEntryEvent_9c_;
    char unknown_9d_[0x110 - 0x9d];
    int spriteLoadTaskId_110_;
};
struct Struct_ov001_02154f24
{
    unsigned short currentZoneID_0_;
};
struct Struct_ov001_02154f24_2
{
    char unknown_0_[8];
    unsigned int eventId_8_;
    char unknown_c_[0x34 - 0xc];
};
extern "C" void* GetNPCManager_0203cf4c();
extern "C" Struct_ov001_02154f24* GetZone3D_02012fe4();
extern "C" void* func_0202ae18();
extern "C" void func_02012de4(AllocatorUnion*);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(int);
extern "C" void SaveNPCStates_0203e0a0(void*, int);
extern "C" void UnloadFieldObjects_ov017_021a316c(GameResources*);
extern "C" void InitNPCManager_0203cf58(NPCManager_0203cf58*);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void __clear(void*, unsigned int);
extern "C" void* func_0205ec34();
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(void*);
extern "C" EventSyncEntry_020e385c* GetEventSyncTable_020e3808();
extern "C" void* FindEventSyncEntry_020e385c(EventSyncEntry_020e385c*, int, int);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" void RemoveEventSyncEntry_020e3994(EventSyncEntry_020e385c*, int, int);
extern "C" void AddEventSyncEntry_020e392c(EventSyncEntry_020e385c*, int, int);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void AddEventSyncPlayer_020e39d4(EventSyncEntry_020e385c*, int, int, int);
extern AllocatorUnion gMainHeap_02114e20;
extern const char gZoneEntryEventPathFormat_ov001_02164bef[];
extern const char data_ov001_02164c01[];
extern const char gEventPathFormat_ov001_02164c13[];
#if defined(jpn)
extern const char data_ov001_021661c1[];
#else
extern const char gGP2Extension_ov001_02164c21[];
#endif
extern const char gEventScriptFileNameFormat_ov001_02164c26[];
extern const char gEventTextFileNameFormat_ov001_02164c2d[];
extern const char gPenSpritePath_ov001_02164c39[];

static inline SafeAllocator* inline_ov001_02154f24(GameResources* arg0, int arg1)
{
    return &arg0->allocator_array_38[arg1];
}

// USA: UpdateEventLoadState_ov001_02154f24
extern "C" ARM int UpdateEventLoadState_ov001_02154f24(Struct_ov001_02154f24_3* eventTask)
{
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    void* npcManager = GetNPCManager_0203cf4c();
    Struct_ov001_02154f24* zone = GetZone3D_02012fe4();
    void* wireless = func_0202ae18();
    if (!TestFlags00(gameResources, 0x1000))
    {
        if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00()))
        {
            return eventTask->state_a_;
        }
    }
    if (IsBrightnessTransitionActive(gameResources))
    {
        return eventTask->state_a_;
    }
    func_02012de4(&gMainHeap_02114e20);
    ReleaseFileTablesForSpace_020a0cc4(0x40400);
    func_02012de4(&gMainHeap_02114e20);
    if ((eventTask->flags_50_ & 1) && !TestFlags00(gameResources, 0x1000))
    {
        SaveNPCStates_0203e0a0(npcManager, zone->currentZoneID_0_);
        UnloadFieldObjects_ov017_021a316c(gameResources);
        InitNPCManager_0203cf58((NPCManager_0203cf58*)GetNPCManager_0203cf4c());
        SafeAllocator* fieldObjectAllocator = inline_ov001_02154f24(gameResources, 7);
        eventTask->fieldObjectHeapSize_90_ = fieldObjectAllocator->GetSize();
        void* fieldObjectBlock = fieldObjectAllocator->GetSignedAllocator();
        fieldObjectAllocator->Destroy();
        func_02012da4(&gMainHeap_02114e20, fieldObjectBlock);
    }
    else if (eventTask->flags_50_ & 4)
    {
        SaveNPCStates_0203e0a0(npcManager, zone->currentZoneID_0_);
        UnloadFieldObjects_ov017_021a316c(gameResources);
        InitNPCManager_0203cf58((NPCManager_0203cf58*)GetNPCManager_0203cf4c());
        gameResources->allocator_array_38[7].Reset();
    }
    unsigned int eventHeapSize = 0x40400;
    if (eventTask->flags_50_ & 8)
    {
        eventHeapSize -= 0xa000;
    }
    if (eventTask->flags_50_ & 1)
    {
        eventHeapSize += eventTask->fieldObjectHeapSize_90_;
    }
    if (!TestFlags00(gameResources, 0x1000))
    {
        void* eventBlock = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, eventHeapSize);
        eventTask->eventAllocator_7c_.CreateTypeA(eventBlock, eventHeapSize);
        eventTask->eventAllocator_7c_.Reset();
    }
    else
    {
        ((HMRFAllocator*)eventTask->eventAllocator_7c_.pSignedAlloc)->Free(1);
    }
    func_02012de4(&gMainHeap_02114e20);
    char archivePath[80];
    if (eventTask->isZoneEntryEvent_9c_)
    {
        sprintf(archivePath, gZoneEntryEventPathFormat_ov001_02164bef, eventTask->filename_3e_);
    }
    else if (eventTask->isEvsptLv5Event_13_)
    {
        sprintf(archivePath, data_ov001_02164c01, eventTask->filename_3e_);
    }
    else
    {
        sprintf(archivePath, gEventPathFormat_ov001_02164c13, eventTask->filename_3e_);
    }
    int extensionOffset = strlen(archivePath) - 4;
#if defined(jpn)
    memcpy(archivePath + extensionOffset, data_ov001_021661c1, 4);
    backgroundLoader->AddFence();
    eventTask->loadTaskId_74_ = backgroundLoader->QueueLoadFile(archivePath, &eventTask->eventAllocator_7c_);
#else
    memcpy(archivePath + extensionOffset, gGP2Extension_ov001_02164c21, 4);
    char baseName[16];
    __clear(baseName, 16);
    memcpy(baseName, eventTask->filename_3e_, strlen(eventTask->filename_3e_) - 4);
    char scriptFilename[16];
    sprintf(scriptFilename, gEventScriptFileNameFormat_ov001_02164c26, baseName);
    char textFilename[32];
    sprintf(textFilename, gEventTextFileNameFormat_ov001_02164c2d, baseName);
    backgroundLoader->AddFence();
    eventTask->loadTaskId_74_ = backgroundLoader->QueueLoadFileInGP2(archivePath, scriptFilename, &eventTask->eventAllocator_7c_);
    eventTask->textLoadTaskId_78_ = backgroundLoader->QueueLoadFileInGP2(archivePath, textFilename, &eventTask->eventAllocator_7c_);
#endif
    if (eventTask->flags_50_ & 0x200)
    {
        eventTask->spriteLoadTaskId_110_ = backgroundLoader->QueueLoadFile(gPenSpritePath_ov001_02164c39, &eventTask->eventAllocator_7c_);
    }
    void* flagManager = func_0205ec34();
    Struct_ov001_02154f24_2 triggerResult;
    triggerResult.eventId_8_ = eventTask->eventId_8_;
    if (RunTrigger_020649b0(flagManager, 10, &triggerResult))
    {
        RunDeferredTriggerActions_0206f81c(&triggerResult);
    }
    EventSyncEntry_020e385c* eventSyncTable = GetEventSyncTable_020e3808();
    void* scriptedBattleSyncEntry = FindEventSyncEntry_020e385c(eventSyncTable, 1, 0x71e8);
    if (IsNotLocalWirelessGuest_0202c508(wireless) && !scriptedBattleSyncEntry && !FindEventSyncEntry_020e385c(eventSyncTable, 1, eventTask->syncEventId_18_))
    {
        RemoveEventSyncEntry_020e3994(eventSyncTable, 1, -1);
        AddEventSyncEntry_020e392c(eventSyncTable, 1, eventTask->syncEventId_18_);
    }
    AddEventSyncPlayer_020e39d4(eventSyncTable, GetProtagonistObjectIndex_020100a8(gameState), 1, eventTask->syncEventId_18_);
    return 2;
}
