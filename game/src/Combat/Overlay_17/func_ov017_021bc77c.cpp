#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021bc77c_29156 = 0x6fa4, Enum_ov017_021bc77c_29168 = 0x6fb0, Enum_ov017_021bc77c_29172 = 0x6fb4, Enum_ov017_021bc77c_14104 = 0x3508, Enum_ov017_021bc77c_17580 = 0x41fc, Enum_ov017_021bc77c_268 = 0x108, Enum_ov017_021bc77c_276 = 0x110, Enum_ov017_021bc77c_17122 = 0x40c2 };
#else
enum { Enum_ov017_021bc77c_29156 = 0x71e4, Enum_ov017_021bc77c_29168 = 0x71f0, Enum_ov017_021bc77c_29172 = 0x71f4, Enum_ov017_021bc77c_14104 = 0x3718, Enum_ov017_021bc77c_17580 = 0x44ac, Enum_ov017_021bc77c_268 = 0x10c, Enum_ov017_021bc77c_276 = 0x114, Enum_ov017_021bc77c_17122 = 0x42e2 };
#endif

#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/LightingManager.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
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



enum { Enum_ov017_021bc77c_m1 = -1 };

struct AllocatorUnion;

extern "C" void* func_0202ae18();
extern "C" void* GetFollowCamera_020100f8(char*);
extern "C" unsigned short* GetZone3D_02012fe4();
extern "C" unsigned char* func_0205ec34();
extern "C" unsigned int* func_020d6c00();
extern "C" void RestoreBMDJEntryVisibility_02019678(unsigned short* zone, int arg1);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" Object3D* GetWingsObject_ov017_021bdbc0(unsigned char*);
extern "C" int func_0201bfc0(unsigned char*, int);
extern "C" void DisableInputForDuration_020e1154(void*);
extern "C" void EnableCameraFollow_020a2794(void* camera);
extern "C" void RestoreSavedFollowCameraAngle_020a2744(char*);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void LoadFieldIcons_ov017_0219b624(void* gameResources);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void ReloadFieldObjects_ov017_021a2fa0(void* gameResources);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
struct Struct_02011590;
extern "C" int func_02011590(Struct_02011590*);
extern "C" void func_020115f4(void*, unsigned short);
extern "C" void EndEventTask_ov017_021bb27c(void* eventTask);
extern "C" void func_ov017_021bb0c4(unsigned char*);
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" unsigned char* func_ov017_021b8478(unsigned char* arg0);
extern "C" void RemoveFromQueue_02046a8c(void* queue, unsigned char* node);
extern "C" int GetMusicState_0209ca68(char*);
extern "C" void EndBattleMusic_0209c530(void* manager);
extern "C" unsigned char* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void* GetEventSyncTable_020e3808();
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
struct EventSyncEntry_020e385c;
extern "C" void func_020e3a50(EventSyncEntry_020e385c*, int, int, int);
extern "C" void RemoveEventSyncEntry_020e3994(EventSyncEntry_020e385c*, int, int);
struct Struct_02040774_2;
extern "C" void SetObject3DPosition_020407b4(Struct_02040774_2*, int, int, int);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void SetFadeInOnMove_02039d48(unsigned char*);
void SetBrightness(GameResources*, int, int);
extern "C" int GetZoneMusicIndex_0209cd50(unsigned short zoneId);
struct Struct_0209c3b4_2;
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2*, int);
extern "C" void PlacePartyAfterEvent_ov017_021bd704(void* eventEntry);
void SetMainBrightness(GameResources*, int, int);
extern "C" void func_ov017_021cdd70(unsigned short arg0, unsigned short arg1, unsigned short arg2, unsigned short arg3, unsigned short arg4, unsigned short arg5, unsigned char arg6);
extern "C" void QueuePattyMenuAfterEvent_ov017_021b6728(void* gameResources, int arg1, int selectedMemberId);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void ApplyPlayerControlRequest_02039830(void*);
extern "C" int IsGuestZoneReloadNeeded_ov017_0219bddc(unsigned char* isQuestersRestLevelApplied);
extern "C" void func_ov017_0219bf04(int arg0, int arg1);
extern "C" void func_ov017_021c178c(unsigned char* arg0);
extern "C" void func_ov017_021b8bb0(unsigned short arg0);
extern "C" void InitZoneEntry_02070378(char*);
extern "C" void RequestBMDJEntryVisibilityRestore_02017d68(void* zone);
extern "C" int GetCurrentOverlay_020a1eb0();
#if defined(jpn)
extern "C" void ClearBattleStateAfterEvent_ov001_02156b20(void*);
#else
extern "C" void IsDazzled_ov000_02156b20(GameObject*);
#endif
extern "C" void RequestGuestReloadCheck_ov017_021a01bc(unsigned char*);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);
extern "C" void func_ov017_0219bcac(unsigned char arg0);

extern AllocatorUnion gMainHeap_02114e20;
extern char gMusicManager_02109bf4[];

struct Struct_ov017_021bc77c {
    int unknown_0_[0x11];
    unsigned short flags_44_;
    short doneFlagOffset_46_;
    unsigned char unknown_48_[0x20];
};

struct Struct_ov017_021bc77c_2 {
    int unknown_0_;
    int unknown_4_;
    int eventId_8_;
    unsigned char unknown_c_[0x28];
};

struct Struct_ov017_021bc77c_3 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned short eventId_8_;
    unsigned short state_a_;
    Struct_ov017_021bc77c eventEntry_c_;
    #if defined(jpn)
    unsigned char unknown_74_[0x18];
#else
    unsigned char unknown1_74_[0x1c];
#endif
    int fieldObjectHeapSize_90_;
    unsigned char unknown_94_[6];
    unsigned char isBattleTransitionQueued_9a_;
    unsigned char unknown_9b_;
    unsigned char isZoneEntryEvent_9c_;
    unsigned char unknown_9d_[3];
    signed char zoneEntryEventId_a0_;
    unsigned char unknown_a1_;
    unsigned short zoneEntryEventZoneId_a2_;
    unsigned char unknown_a4_[0x18];
    Vector3i zoneEntryEventPosition_bc_;
    short zoneEntryEventFacing_c8_;
    unsigned char unknown_ca_[2];
    unsigned char unknown_cc_;
    unsigned char unknown_cd_[2];
    unsigned char unknown_cf_;
    unsigned char unknown_d0_[0x2d];
    unsigned char isChainedEvent_fd_;
    unsigned char unknown_fe_[0xd];
    unsigned char isFadeInSkipped_10b_;
    unsigned char unknown_10c_[8];
    unsigned short arrivalEventId_114_;
    unsigned char unknown_116_[4];
    unsigned short nextEventId_11a_;
    unsigned char unknown_11c_[0x1c];
    SafeAllocator* pQuestDisplayAllocator_138_;
    unsigned char hostSyncType_13c_;
    unsigned char unknown_13d_[3];
    unsigned short hostZoneId_140_;
    unsigned short unknown_142_;
    unsigned char unknown_144_;
    unsigned char unknown_145_;
    unsigned short unknown_146_;
    unsigned short unknown_148_;
    unsigned char unknown_14a_[2];
    unsigned short hostSyncEventId_14c_;
    unsigned short scriptedBattleId_14e_;
    unsigned char unknown_150_[0x34];
    unsigned short postBattleZoneId_184_;
};

struct Struct_ov017_021bc77c_4 {
    #if defined(jpn)
    unsigned char unknown_0_[0x420];
#else
    unsigned char unknown1_0_[0x630];
#endif
    int eventSprite_630_;
    unsigned char unknown_634_[0xd8];
    unsigned char* unknown_70c_;
    unsigned char* unknown_710_;
    unsigned char unknown_714_[4];
    unsigned char* unknown_718_;
    unsigned char unknown_71c_[0x18];
    unsigned char* unknown_734_;
    #if defined(jpn)
    unsigned char unknown_528_[0x410];
#else
    unsigned char unknown_738_[0x420];
#endif
    unsigned char* unknown_b58_;
};

struct Struct_01ff91ac_25 {
    unsigned char unknown_0_[0xc4];
    SafeAllocator unknown_c4_;
};

struct Struct_ov017_021bc77c_5 {
    unsigned char unknown_0_[0x3000];
    Struct_ov017_021bc77c_4 unknown_3000_;
};

#define RES_PTR(res, off) (((Struct_ov017_021bc77c_5*)(res))->unknown_3000_.unknown_##off##_)

static inline SafeAllocator* inline_ov017_021bc77c(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

static inline void inline_01ff91ac_2(SafeAllocator* arg0, unsigned int arg1) {
    arg0->CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, arg1), arg1);
}

static inline Vector3i inline_ov017_021bc77c_2(GameState* arg0) {
    return *(Vector3i*)((unsigned char*)arg0 + Enum_ov017_021bc77c_29156);
}

// USA: UpdateEventEndState_ov017_021bc77c
extern "C" ARM int UpdateEventEndState_ov017_021bc77c(Struct_ov017_021bc77c_3* eventTask, void* queue) {
    if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) {
        return eventTask->state_a_;
    }
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    void* wireless = func_0202ae18();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    GameObject* firstPartyMember = gameState->GetPartyMemberByIndex(0);
    void* camera = GetFollowCamera_020100f8((char*)gameState);
    unsigned short* cleanupZone;
    GameState* eventObjectGameState;
    GameResources* resources;
    unsigned char* guestFlagManager;
    unsigned char* talkTask;
    unsigned char* fieldReloadTask;
    unsigned short* zone = GetZone3D_02012fe4();
    unsigned char* flagManager = func_0205ec34();
    talkTask = RES_PTR(gameResources, 710);
    unsigned char* battleManager = RES_PTR(gameResources, 718);
    fieldReloadTask = RES_PTR(gameResources, b58);
    func_020d6c00();
    {
        Struct_ov017_021bc77c eventEntry = eventTask->eventEntry_c_;
        unsigned char isZoneEntryEvent = eventTask->isZoneEntryEvent_9c_;
        eventObjectGameState = GameState::GetInstance();
        GameResources* gameResources = GetGameResources();
        cleanupZone = GetZone3D_02012fe4();
        func_0202ae18();
        if (!(eventEntry.flags_44_ & 0x400)) {
            RestoreBMDJEntryVisibility_02019678(cleanupZone, isZoneEntryEvent);
        }
        for (int i = 0; i < 0x20; i++) {
            GameObject* eventObject = eventObjectGameState->GetGameObjectByIndex(i + 0xa0);
            if (eventObject != 0) {
                eventObject->obj3D_.Destroy();
                ClearGameObjectByIndex_0200fd48(eventObjectGameState, i + 0xa0);
            }
        }
        ((Struct_ov017_021bc77c_5*)gameResources)->unknown_3000_.eventSprite_630_ = 0;
        Object3D* wingsObject = GetWingsObject_ov017_021bdbc0((unsigned char*)gameResources);
        if (wingsObject != 0) {
            wingsObject->MakeVisible();
        }
        if (func_0201bfc0((unsigned char*)cleanupZone, 1) || func_0201bfc0((unsigned char*)cleanupZone, 0)) {
            DisableInputForDuration_020e1154((void*)0x1388);
        }
    }
    EnableCameraFollow_020a2794(camera);
    RestoreSavedFollowCameraAngle_020a2744((char*)camera);
    if (eventTask->eventEntry_c_.doneFlagOffset_46_ > Enum_ov017_021bc77c_m1) {
        SetFlag_0206df6c(flagManager, flagManager + 0x8c, eventTask->eventEntry_c_.doneFlagOffset_46_ + 0x38e, 1);
    }
    if (eventTask->zoneEntryEventId_a0_ > Enum_ov017_021bc77c_m1 && eventTask->isZoneEntryEvent_9c_) {
        SetFlag_0206df6c(flagManager, flagManager + 0x8c, eventTask->zoneEntryEventId_a0_ + 0xbea, 1);
    }
    if (eventTask->isBattleTransitionQueued_9a_) {
        LoadFieldIcons_ov017_0219b624(gameResources);
    }
    if (eventTask->pQuestDisplayAllocator_138_) {
        SignedAllocatorHeader* block = eventTask->pQuestDisplayAllocator_138_->GetSignedAllocator();
        if (block) {
            eventTask->pQuestDisplayAllocator_138_->Destroy();
            func_02012da4(&gMainHeap_02114e20, block);
        }
        eventTask->pQuestDisplayAllocator_138_ = 0;
    }
    if (!TestFlags00(gameResources, 0x1000) || eventTask->nextEventId_11a_ == 0) {
        int size = eventTask->fieldObjectHeapSize_90_;
        if (size) {
            SafeAllocator* fieldObjectAllocator = inline_ov017_021bc77c(gameResources, 7);
            fieldObjectAllocator->CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, size), size);
            ReloadFieldObjects_ov017_021a2fa0(gameResources);
            eventTask->fieldObjectHeapSize_90_ = 0;
        } else if (eventTask->eventEntry_c_.flags_44_ & 4) {
            ReloadFieldObjects_ov017_021a2fa0(gameResources);
        }
    }
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) && func_02011590((Struct_02011590*)gameState)) {
        if (eventTask->nextEventId_11a_) {
            func_020115f4(gameState, eventTask->nextEventId_11a_);
        }
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }
    if (eventTask->nextEventId_11a_) {
        eventTask->eventId_8_ = eventTask->nextEventId_11a_;
        eventTask->isChainedEvent_fd_ = 1;
        func_ov017_021bb0c4((unsigned char*)eventTask);
        return 0;
    }
    if (*((unsigned char*)gameResources + Enum_ov017_021bc77c_17122) == 0) {
        Struct_ov017_021bc77c_2 triggerResult;
        triggerResult.eventId_8_ = eventTask->eventId_8_;
        if (RunTrigger_020649b0(flagManager, 0xb, &triggerResult)) {
            RunDeferredTriggerActions_0206f81c(&triggerResult);
        }
        if (IsLocalWirelessGuest_0202c540(wireless)) {
            int isBattleCancelled = 0;
            if (eventTask->hostSyncType_13c_ == 2) {
                if (battleManager[2]) isBattleCancelled = 1;
            } else if (eventTask->hostSyncType_13c_ == 1) {
                if (battleManager[2] && !func_0206dfb0((int)flagManager, flagManager + 0x8c, eventTask->unknown_148_ + 0x38e)) {
                    if (eventTask->unknown_148_ == 0xffff) {
                        if (eventTask->hostSyncEventId_14c_ != *(unsigned short*)((unsigned char*)eventTask + 0x18)) isBattleCancelled = 1;
                    } else {
                        isBattleCancelled = 1;
                    }
                }
            } else if (eventTask->hostSyncType_13c_ == 0) {
                if (battleManager[2]) {
                    int scriptedBattleId = *(int*)(func_ov017_021b8478(battleManager) + 0xc);
                    if (scriptedBattleId != (short)eventTask->unknown_146_) isBattleCancelled = 1;
                }
            }
            if (isBattleCancelled) {
                RemoveFromQueue_02046a8c(queue, battleManager);
                if (GetMusicState_0209ca68((char*)gMusicManager_02109bf4) == 2) {
                    EndBattleMusic_0209c530(gMusicManager_02109bf4);
                }
                ClearFlags04(gameResources, 4);
                ClearFlags04(gameResources, 0x10);
                ClearFlags04(gameResources, 2);
                ClearFlags00(gameResources, 4);
                ClearFlags00(gameResources, 0x800);
            }
        }
    } else {
        eventTask->hostSyncType_13c_ = 2;
    }
    unsigned char* zoneEntry = GetZoneEntry_0200fd0c(gameState);
    void* eventSyncTable = GetEventSyncTable_020e3808();
    if (battleManager[2]) {
        func_020e3a50((EventSyncEntry_020e385c*)eventSyncTable, GetProtagonistObjectIndex_020100a8(gameState), 1, *(unsigned short*)((unsigned char*)eventTask + 0x18));
    } else if (*(int*)(zoneEntry + 0x20) <= 0 || zoneEntry[2] == 0) {
        RemoveEventSyncEntry_020e3994((EventSyncEntry_020e385c*)eventSyncTable, 1, *(unsigned short*)((unsigned char*)eventTask + 0x18));
    }
    if (eventTask->unknown_cc_ && eventTask->unknown_cf_ == 3) {
        SetObject3DPosition_020407b4((Struct_02040774_2*)currentLeader, 0x48cc, 0x199, -0x733);
        SetFacingInstantly_02033874((Struct_02033834*)currentLeader, 0);
        for (int i = 1; i < 4; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
            if (partyMember) {
                SetObject3DPosition_020407b4((Struct_02040774_2*)partyMember, 0x48cc, 0x199, -0x733);
                SetFacingInstantly_02033874((Struct_02033834*)partyMember, 0x3244);
                SetFadeInOnMove_02039d48((unsigned char*)partyMember);
            }
        }
    }
    if (zoneEntry[2]) {
        SetBrightness(gameResources, -16, 0);
    } else if (talkTask[2]) {
        PlayMusic_0209c3b4((Struct_0209c3b4_2*)gMusicManager_02109bf4, GetZoneMusicIndex_0209cd50(*zone));
        PlacePartyAfterEvent_ov017_021bd704(&eventTask->eventEntry_c_);
        SetMainBrightness(gameResources, 0, 0x28);
    } else if (battleManager[2]) {
        SetBrightness(gameResources, -16, 0);
        *(unsigned short*)(battleManager + 0x6c4) = eventTask->postBattleZoneId_184_;
        if (IsLocalWirelessGuest_0202c540(wireless)) {
            eventTask->scriptedBattleId_14e_ = *(int*)(func_ov017_021b8478(*(unsigned char**)((unsigned char*)gameResources + Enum_ov017_021bc77c_14104)) + 0xc);
            func_ov017_021cdd70(eventTask->scriptedBattleId_14e_, 0, 0, 0, 0, 0, 0);
            unsigned char* zoneLoadTask = RES_PTR(gameResources, 70c);
            if (zoneLoadTask[2]) {
                RemoveFromQueue_02046a8c(queue, zoneLoadTask);
            }
            return 5;
        }
    } else if (eventTask->unknown_cc_) {
        if (eventTask->unknown_cc_ == 1) {
            QueuePattyMenuAfterEvent_ov017_021b6728(gameResources, eventTask->unknown_cf_, -1);
        }
        if (eventTask->unknown_cf_ == 2) {
            EnablePlayerControl_020397c0(currentLeader);
            ApplyPlayerControlRequest_02039830(currentLeader);
        }
        SetMainBrightness(gameResources, 0, 0x28);
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    } else {
        int isReceivedEventStarted;
        unsigned short currentZoneId;
        {
            unsigned short* zone;
            unsigned short eventId = eventTask->eventId_8_;
            void* wireless = func_0202ae18();
            zone = GetZone3D_02012fe4();
            guestFlagManager = func_0205ec34();
            resources = GetGameResources();
            unsigned char* eventTaskBytes = RES_PTR(resources, 734);
            unsigned char isQuestersRestLevelApplied = 0;
            unsigned short zoneId = *zone;
            if (!IsLocalWirelessGuest_0202c540(wireless)) { isReceivedEventStarted = 0; goto checked; }
            if (eventTask->hostSyncType_13c_ != 1) { isReceivedEventStarted = 0; goto checked; }
            if (eventTask->hostZoneId_140_ != zoneId && eventTask->unknown_142_ != zoneId) { isReceivedEventStarted = 0; goto checked; }
            if (!eventTask->unknown_144_) { isReceivedEventStarted = 0; goto checked; }
            if (func_0206dfb0((int)guestFlagManager, guestFlagManager + 0x8c, eventTask->unknown_148_ + 0x38e)) { isReceivedEventStarted = 0; goto checked; }
            unsigned short receivedEventId = eventTask->unknown_146_;
            if (receivedEventId == eventId) { isReceivedEventStarted = 0; goto checked; }
            if (eventId == 0x733c || eventId == 0x733f || eventId == 0x7342 || eventId == 0x7345 || eventId == 0x7348) {
                if (receivedEventId == 0x733d || receivedEventId == 0x7340 || receivedEventId == 0x7343 || receivedEventId == 0x7346 || receivedEventId == 0x7349 || receivedEventId == 0x721a ||
                    receivedEventId == 0x7080) {
                    isReceivedEventStarted = 0;
                    goto checked;
                }
            }
            int isReloadNeeded = IsGuestZoneReloadNeeded_ov017_0219bddc(&isQuestersRestLevelApplied);
            if (isReloadNeeded) {
                func_ov017_0219bf04(0, 1);
                eventTaskBytes[Enum_ov017_021bc77c_268] = 1;
            }
            unsigned char* fieldReloadTask = RES_PTR(resources, b58);
            if (fieldReloadTask[2]) {
                if (isReloadNeeded) {
                    func_ov017_021c178c(fieldReloadTask);
                    isReceivedEventStarted = 0;
                    goto checked;
                }
                if (eventTask->hostSyncEventId_14c_) {
                    *(unsigned short*)(eventTaskBytes + Enum_ov017_021bc77c_276) = eventTask->hostSyncEventId_14c_;
                } else {
                    *(unsigned short*)(eventTaskBytes + Enum_ov017_021bc77c_276) = eventTask->unknown_146_;
                }
                isReceivedEventStarted = 0;
                goto checked;
            }
            if (!isReloadNeeded) {
                ClearFlags00(resources, 0x10);
            }
            isReceivedEventStarted = isReloadNeeded == 0;
        }
    checked:
        if (isReceivedEventStarted) {
        if (eventTask->hostSyncEventId_14c_) {
            eventTask->eventId_8_ = eventTask->hostSyncEventId_14c_;
        } else {
            eventTask->eventId_8_ = eventTask->unknown_146_;
        }
        func_ov017_021bb0c4((unsigned char*)eventTask);
        return 0;
    } else if (IsLocalWirelessOn_0202b7d8((int*)wireless) && IsLocalWirelessGuest_0202c540(wireless) && firstPartyMember && (currentZoneId = *zone, currentZoneId == firstPartyMember->obj3D_.GetField06()) &&
               eventTask->hostSyncType_13c_ == 0 && (short)eventTask->unknown_146_ >= 0) {
        func_ov017_021b8bb0((short)eventTask->unknown_146_);
    } else if (eventTask->isZoneEntryEvent_9c_ && eventTask->zoneEntryEventZoneId_a2_ != *zone) {
        InitZoneEntry_02070378((char*)zoneEntry);
        zoneEntry[2] = 1;
        *(unsigned short*)zoneEntry = eventTask->zoneEntryEventZoneId_a2_;
        zoneEntry[7] = 1;
        *(Vector3i*)(zoneEntry + 0x10) = eventTask->zoneEntryEventPosition_bc_;
        *(short*)(zoneEntry + 0x1c) = eventTask->zoneEntryEventFacing_c8_;
        SetBrightness(gameResources, -16, 0);
    } else if (*(int*)((unsigned char*)gameState + Enum_ov017_021bc77c_29172) > 0) {
        InitZoneEntry_02070378((char*)zoneEntry);
        zoneEntry[2] = 1;
        *(unsigned short*)zoneEntry = *(int*)((unsigned char*)gameState + Enum_ov017_021bc77c_29172);
        zoneEntry[7] = 1;
        *(Vector3i*)(zoneEntry + 0x10) = inline_ov017_021bc77c_2(gameState);
        *(short*)(zoneEntry + 0x1c) = *(int*)((unsigned char*)gameState + Enum_ov017_021bc77c_29168);
        *(int*)((unsigned char*)gameState + Enum_ov017_021bc77c_29172) = 0;
        SetBrightness(gameResources, -16, 0);
        RequestBMDJEntryVisibilityRestore_02017d68(GetZone3D_02012fe4());
    } else {
        if (GetCurrentOverlay_020a1eb0() == 1) {
#if defined(jpn)
            ClearBattleStateAfterEvent_ov001_02156b20(eventTask);
#else
            IsDazzled_ov000_02156b20((GameObject*)eventTask);
#endif
        }
        PlayMusic_0209c3b4((Struct_0209c3b4_2*)gMusicManager_02109bf4, GetZoneMusicIndex_0209cd50(*zone));
        PlacePartyAfterEvent_ov017_021bd704(&eventTask->eventEntry_c_);
        RequestGuestReloadCheck_ov017_021a01bc((unsigned char*)gameResources);
        if (fieldReloadTask[2]) {
            SetBrightness(gameResources, -16, 0);
        } else if (!eventTask->isFadeInSkipped_10b_) {
            SetMainBrightness(gameResources, 0, 0x28);
        }
        EnablePlayerControl_020397c0(currentLeader);
        ApplyPlayerControlRequest_02039830(currentLeader);
        SetMusicVolume_0209c2e0(gMusicManager_02109bf4, 0x7f, 0);
        if (eventTask->arrivalEventId_114_) {
            *(unsigned short*)((unsigned char*)gameResources + Enum_ov017_021bc77c_17580) = eventTask->arrivalEventId_114_;
            eventTask->arrivalEventId_114_ = 0;
        }
        if (eventTask->eventId_8_ == 0x6013) {
            LightingManager* lightingManager = LightingManager::GetInstance();
            int timeOfDay = gameState->GetTimeOfDay();
            if (timeOfDay != lightingManager->timeOfDayIndex_) {
                if (fieldReloadTask[2]) {
                    fieldReloadTask[9] = 1;
                }
                SetBrightness(gameResources, -16, 0);
                func_ov017_0219bcac(0);
            }
        }
    }
    }
    *(int*)((unsigned char*)gameState + Enum_ov017_021bc77c_29172) = 0;
    EndEventTask_ov017_021bb27c(eventTask);
    eventTask->isFinished_1_ = 1;
    return eventTask->state_a_;
}
