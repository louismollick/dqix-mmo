#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"
#include "std_library_functions.h"
#include "Graphics/OBJSpriteSet.h"
#include "Graphics/TextureArena.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif
#if defined(jpn)
#include "Filesystem/FileIO.h"
#endif



struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
struct QuestDisplay_0208b8c4;
struct NPCSpriteCache_0203d028_6;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct TextureVRAMArea_0203d028;
struct Struct_020213fc;

struct Struct_ov001_021552a8_3 {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
    Sprite_02043368_2* pMetatiles_40_;
    char unknown_44_[8];
    unsigned short metatileCount_4c_;
    char unknown_4e_[2];
    unsigned char isSubScreen_50_;
};

struct Struct_ov001_021552a8_4 {
    int unknown_0_;
    char unknown_4_[3];
    unsigned char isEvsptLv5Event_7_;
    char unknown_8_[0x38];
    unsigned short setupScriptEntryId_40_;
    unsigned short unknown_42_;
    unsigned short flags_44_;
    char unknown_46_[0x22];
};

struct Struct_ov001_021552a8 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[8];
    unsigned short state_a_;
    Struct_ov001_021552a8_4 eventEntry_c_;
    int loadTaskId_74_;
#if !defined(jpn)
    int textLoadTaskId_78_;
#endif
    SafeAllocator eventAllocator_7c_;
    char unknown_90_[4];
    int savedMusicVolume_94_;
    char unknown_98_[4];
    unsigned char isZoneEntryEvent_9c_;
    char unknown_9d_[0x107 - 0x9d];
    unsigned char isFirstPartyMemberDead_107_;
    char unknown_108_[8];
    int spriteLoadTaskId_110_;
    char unknown_114_[0xc];
    void* pQuestDisplay_120_;
    SafeAllocator questDisplayAllocator_124_;
    char unknown_138_[0x30];
    Struct_ov001_021552a8_3* pSpriteSet_168_;
    void* pSpriteList_16c_;
    Sprite_02043368_2* pMetatiles_170_;
};

struct Struct_ov001_021552a8_2 {
    char unknown_0_[0x45b];
    unsigned char entryVisibilityBits_45b_[0x20];
};

extern "C" char* GetFollowCamera_020100f8(char* gameState);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);
extern "C" void EndEventTask_ov017_021bb27c(void* eventTask);
extern "C" void ResetQuestDisplay_0208b9a0(void* display, unsigned char arg1);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" void AllocateQuestDisplay_0208b8c4(QuestDisplay_0208b8c4* display, SafeAllocator* allocator);
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* GetNPCSpriteCache_0203d004(void* npcManager);
extern "C" void InitNPCSpriteCache_020401fc(NPCSpriteCache_0203d028_6* spriteCache, unsigned int slotCount, SafeAllocator* allocator);
extern "C" void InitEventBuffers_ov001_0215a850(SafeAllocator* allocator);
extern "C" void func_ov001_0215a8dc(void);
extern "C" void InitEventScriptVM_ov001_021538d4(int scriptData, void* arg1, SafeAllocator* allocator);
extern "C" void ResetScriptAllocators_ov001_0215aa14(SafeAllocator* allocator);
extern "C" void SetScriptAllocator_ov001_0215aaa8(int allocatorIndex, int allocator);
extern "C" void func_ov001_0215acf8(int arg0, int arg1);
extern "C" int StartEventScriptEntry_ov001_02153948(unsigned short entryId);
extern "C" Struct_ov001_021552a8_2* func_0205ec34(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void* func_0202ae18(void);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* func_020d6c00(void);
extern "C" void func_02019568(void* arg0, int arg1);
extern "C" Object3D* GetWingsObject_ov017_021bdbc0(unsigned char* gameResources);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" void SetSubScreenFadeInHeld_020213fc(Struct_020213fc* subScreenDisplay, int isHeld);

extern AllocatorUnion gMainHeap_02114e20;
extern char gMusicManager_02109bf4;
#if defined(jpn)
extern const char data_ov001_021661d7[];
extern const char data_ov001_021661dc[];
#endif

static inline void inline_ov001_021552a8(Struct_ov001_021552a8_3* arg0, Sprite_02043368_2* arg1, unsigned short arg2) {
    arg0->pMetatiles_40_ = arg1;
    arg0->metatileCount_4c_ = arg2;
}

// USA: UpdateEventSetupState_ov001_021552a8
extern "C" ARM int UpdateEventSetupState_ov001_021552a8(Struct_ov001_021552a8* eventTask) {
    char* textureArenas;
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    char* camera = GetFollowCamera_020100f8((char*)gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    textureArenas = gameResources->unknown_2cc_;

    if (backgroundLoader->GetTaskStatus(eventTask->loadTaskId_74_) == 0) {
        return eventTask->state_a_;
    }
#if !defined(jpn)
    if (backgroundLoader->GetTaskStatus(eventTask->textLoadTaskId_78_) == 0) {
        return eventTask->state_a_;
    }
#endif
    if (eventTask->eventEntry_c_.flags_44_ & 0x200) {
        if (backgroundLoader->GetTaskStatus(eventTask->spriteLoadTaskId_110_) == 0) {
            return eventTask->state_a_;
        }
    }
#if defined(jpn)
    if (backgroundLoader->GetDetailedTaskStatus(eventTask->loadTaskId_74_) != 2) {
#else
    if (backgroundLoader->GetDetailedTaskStatus(eventTask->loadTaskId_74_) != 2 || backgroundLoader->GetDetailedTaskStatus(eventTask->textLoadTaskId_78_) != 2) {
#endif
        SignedAllocatorHeader* eventBlock = eventTask->eventAllocator_7c_.GetSignedAllocator();
        eventTask->eventAllocator_7c_.Destroy();
        func_02012da4(&gMainHeap_02114e20, eventBlock);
        backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
#if !defined(jpn)
        backgroundLoader->RemoveTask(eventTask->textLoadTaskId_78_);
#endif
        backgroundLoader->RemoveTask(eventTask->spriteLoadTaskId_110_);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, eventTask->savedMusicVolume_94_, 0);
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }

    void* eventFile;
#if !defined(jpn)
    void* eventSubFile;
#endif
    unsigned int eventFileSize;
#if !defined(jpn)
    unsigned int eventSubFileSize;
#endif
    backgroundLoader->GetLoadedFileByID(eventTask->loadTaskId_74_, &eventFile, &eventFileSize);
#if !defined(jpn)
    backgroundLoader->GetLoadedFileByID(eventTask->textLoadTaskId_78_, &eventSubFile, &eventSubFileSize);
#endif

    if (eventTask->eventEntry_c_.flags_44_ & 2) {
        eventTask->pQuestDisplay_120_ = eventTask->eventAllocator_7c_.Allocate(0xe4);
        ResetQuestDisplay_0208b9a0(eventTask->pQuestDisplay_120_, 0);
        char* messageWindow = GetMessageWindow_020421a0();
        eventTask->questDisplayAllocator_124_.CreateTypeA(eventTask->eventAllocator_7c_.Allocate(0xa000), 0xa000);
        eventTask->questDisplayAllocator_124_.Reset();
        AllocateQuestDisplay_0208b8c4((QuestDisplay_0208b8c4*)eventTask->pQuestDisplay_120_, &eventTask->questDisplayAllocator_124_);
#if defined(jpn)
        *(void**)(messageWindow + 0x4c) = eventTask->pQuestDisplay_120_;
#else
        *(void**)(messageWindow + 0x8c) = eventTask->pQuestDisplay_120_;
#endif
    }
    if ((eventTask->eventEntry_c_.flags_44_ & 1) || (eventTask->eventEntry_c_.flags_44_ & 4)) {
        InitNPCSpriteCache_020401fc((NPCSpriteCache_0203d028_6*)GetNPCSpriteCache_0203d004(GetNPCManager_0203cf4c()), 0xc, &eventTask->eventAllocator_7c_);
    }
    if (eventTask->eventEntry_c_.flags_44_ & 0x200) {
        eventTask->eventAllocator_7c_.GetMaxPossibleAllocation();
        eventTask->pMetatiles_170_ = (Sprite_02043368_2*)eventTask->eventAllocator_7c_.Allocate(0x230);
        eventTask->pSpriteSet_168_ = (Struct_ov001_021552a8_3*)eventTask->eventAllocator_7c_.Allocate(0x54);
        eventTask->pSpriteList_16c_ = eventTask->eventAllocator_7c_.Allocate(8);
        for (int i = 0; i < 0xe; i++) {
            ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)((char*)eventTask->pMetatiles_170_ + i * 0x28)))->Reset();
        }
        ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)eventTask->pSpriteList_16c_))->Reset();
        ((OBJSpriteSet*)((char*)eventTask->pSpriteSet_168_))->Reset();
        eventTask->pSpriteSet_168_->isSubScreen_50_ = 0;
        inline_ov001_021552a8(eventTask->pSpriteSet_168_, eventTask->pMetatiles_170_, 0xe);
        eventTask->pSpriteSet_168_->pSpriteList_3c_ = eventTask->pSpriteList_16c_;

        void* innerName;
        void* fileData;
        unsigned int fileSize;
        int innerLength;
        backgroundLoader->GetLoadedFileByID(eventTask->spriteLoadTaskId_110_, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
        for (int i = 0; i < numFiles; i++) {
            void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
            ((OBJSpriteSet*)(eventTask->pSpriteSet_168_))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(&eventTask->eventAllocator_7c_));
        }
        backgroundLoader->RemoveTask(eventTask->spriteLoadTaskId_110_);
        eventTask->spriteLoadTaskId_110_ = -1;
    }

#if defined(jpn)
    const void* eventSubFile;
    unsigned int eventSubFileSize;
    if (FindFilesInNarcBySubstring(eventFile, data_ov001_021661d7, &eventSubFile, &eventSubFileSize, 1) == 0) {
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }
    InitEventBuffers_ov001_0215a850(&eventTask->eventAllocator_7c_);
    func_ov001_0215a8dc();
    InitEventScriptVM_ov001_021538d4((int)eventSubFile, 0, &eventTask->eventAllocator_7c_);
#else
    InitEventBuffers_ov001_0215a850(&eventTask->eventAllocator_7c_);
    func_ov001_0215a8dc();
    InitEventScriptVM_ov001_021538d4((int)eventFile, 0, &eventTask->eventAllocator_7c_);
#endif
    ResetScriptAllocators_ov001_0215aa14(&eventTask->eventAllocator_7c_);
    if (eventTask->eventEntry_c_.flags_44_ & 4) {
        SetScriptAllocator_ov001_0215aaa8(1, (int)&gameResources->allocator_array_38[7]);
    }
#if defined(jpn)
    if (FindFilesInNarcBySubstring(eventFile, data_ov001_021661dc, &eventSubFile, &eventSubFileSize, 1) != 0)
#endif
    func_ov001_0215acf8((int)eventSubFile, eventSubFileSize);
    GameObject* firstPartyMember = gameState->GetPartyMemberByIndex(0);
    if (firstPartyMember != NULL && (**(unsigned int**)((char*)firstPartyMember + 0x130) & 1)) {
        eventTask->isFirstPartyMemberDead_107_ = 1;
    }
    backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
#if !defined(jpn)
    backgroundLoader->RemoveTask(eventTask->textLoadTaskId_78_);
#endif
    ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArenas + 0xbd0)))->Reset();

    if (StartEventScriptEntry_ov001_02153948(eventTask->eventEntry_c_.setupScriptEntryId_40_) == 0) {
        SignedAllocatorHeader* questDisplayBlock = eventTask->questDisplayAllocator_124_.GetSignedAllocator();
        if (questDisplayBlock != NULL) {
            eventTask->questDisplayAllocator_124_.Destroy();
            eventTask->eventAllocator_7c_.Free(questDisplayBlock);
        }
        SignedAllocatorHeader* eventBlock = eventTask->eventAllocator_7c_.GetSignedAllocator();
        eventTask->eventAllocator_7c_.Destroy();
        func_02012da4(&gMainHeap_02114e20, eventBlock);
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }

    int i;
    int entryCount;
    BMDJStruct_02013454* bmdj;
    Struct_ov001_021552a8_2* flagManager = func_0205ec34();
    bmdj = GetBMDJStructByIndex_020196fc((Zone3D*)GetZone3D_02012fe4(), 0);
    entryCount = bmdj->unknown_4_.entryCount_10_;
    if (bmdj != NULL) {
        memset(flagManager->entryVisibilityBits_45b_, 0, sizeof(flagManager->entryVisibilityBits_45b_));
        for (i = 0; i < entryCount; i++) {
            BMDJEntry_02016874_2* entry = &bmdj->pEntries_44_[i];
            if (entry != NULL && !(entry->flags_2_ & 4)) {
                SetFlag_0206df6c(flagManager, flagManager->entryVisibilityBits_45b_, (unsigned char)i, 1);
            }
        }
    }

    unsigned char isZoneEntryEvent = eventTask->isZoneEntryEvent_9c_;
    Struct_ov001_021552a8_4 eventEntry = eventTask->eventEntry_c_;
    GameState* partyGameState = GameState::GetInstance();
    GameResources* wingsGameResources = GetGameResources();
    void* zone = (Zone3D*)GetZone3D_02012fe4();
    func_0202ae18();
    GetParty_02010828(partyGameState);
    func_020d6c00();
    if (!(eventEntry.flags_44_ & 0x400)) {
        func_02019568(zone, isZoneEntryEvent);
    }
    *((char*)func_0205ec34() + 0x490) = -1;
    if (eventEntry.isEvsptLv5Event_7_ != 0) {
        Object3D* wingsObject = GetWingsObject_ov017_021bdbc0((unsigned char*)wingsGameResources);
        if (wingsObject != NULL) {
            wingsObject->MakeHidden();
        }
    }

    DisableCameraFollow_020a27a0(camera);
    DisableCameraTurning_020a27b8((unsigned char*)camera);
    *(short*)((char*)currentLeader + 0xb2) = 0;
    SetSubScreenFadeInHeld_020213fc((Struct_020213fc*)gameResources->unknown_ptr_36d0, 0);
    return 3;
}
