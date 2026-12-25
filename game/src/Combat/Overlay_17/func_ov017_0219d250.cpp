#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/MessageSystem.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_02099950 func_0209b684
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif


struct Struct_ov017_0219d250_6 {
    unsigned short zoneId_0_;
    unsigned char unknown_2_[3];
    signed char firstPrefixCharacter_5_;
    signed char secondPrefixCharacter_6_;
    signed char thirdPrefixCharacter_7_;
    unsigned char unknown_8_[4];
    unsigned char zoneType_c_0_ : 4;
};

struct Struct_ov017_0219d250_7 {
    unsigned short zoneId_0_;
    unsigned char unknown_2_;
    unsigned char isModelReloadPending_3_;
    unsigned char unknown_4_;
    unsigned char unknown_5_[5];
    unsigned char isSetupSkipped_a_;
    unsigned char unknown_b_[0x15];
    int eventId_20_;
    unsigned char unknown_24_[0x3c];
    unsigned char unknown_60_;
    unsigned char unknown_61_;
    unsigned char unknown_62_;
    unsigned char unknown_63_[4];
    unsigned char unknown_67_;
    unsigned char unknown_68_[6];
    unsigned char loadFlags_6e_;
};

struct Struct_ov017_0219d250_9 {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
#if defined(jpn)
    unsigned char unknown_3_[0x174 - 3];
#else
    unsigned char unknown1_3_[0x178 - 3];
#endif
    unsigned char isStoryReceived_178_0_ : 1;
    unsigned char unknown_178_1_ : 7;
    unsigned char storyChapter_179_;
    unsigned char storyStep_17a_;
    unsigned char storySubStep_17b_;
    float dayTimer_17c_;
};

struct Struct_ov017_0219d250 {
    Object3D obj3D_0_;
#if defined(jpn)
    char unknown_ac_[0x150 - 0xac];
#else
    char unknown1_ac_[0x15c - 0xac];
#endif
    int battleStartZoneId_15c_;
};

struct Struct_ov017_0219d250_2 {
    Object3D obj3D_0_;
    char unknown_ac_[0xb8 - 0xac];
    unsigned short nodeIndex_b8_;
    char unknown_ba_[0x130 - 0xba];
    unsigned char* pStatus_130_;
};

struct Struct_ov017_0219d250_3 {
    char unknown_0_[4];
    short objectIndex_4_;
};

struct Struct_ov017_0219d250_4 {
    unsigned char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov017_0219d250_5 {
#if defined(jpn)
    char unknown_0_[0x3448];
#else
    char unknown1_0_[0x3658];
#endif
    unsigned char spriteDragState_3658_;
    char unknown_3659_[0x36f0 - 0x3659];
    int unknown_36f0_;
    int unknown_36f4_;
    char unknown_36f8_[0x370c - 0x36f8];
    unsigned char* pZoneLoadTask_370c_;
    char unknown_3710_[0x3734 - 0x3710];
    Struct_ov017_0219d250_9* pEventTask_3734_;
#if defined(jpn)
    char unknown_3528_[0x40c9 - 0x3528];
#else
    char unknown_3738_[0x42e9 - 0x3738];
#endif
    unsigned char isReloadCheckPending_42e9_;
    unsigned char timeOfDay_42ea_;
    char unknown_42eb_;
    unsigned short doorPushCount_42ec_;
#if defined(jpn)
    char unknown_40ce_[0x4214 - 0x40ce];
#else
    char unknown_42ee_[0x44c4 - 0x42ee];
#endif
    void* pTalkCounts_44c4_;
};

extern "C" char* GetZone3D_02012fe4(void);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" void* GetActiveZones_02027ca4(void);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void* func_02011584(void*);
extern "C" Struct_ov017_0219d250_7* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void* func_0202ae18(void);
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* func_0205ec34(void);
extern "C" void func_ov017_02191bdc(unsigned char*, int);
struct Struct_02095924_2;
extern "C" Struct_ov017_0219d250_6* func_02099950(Struct_02095924_2*, int);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void SetStoryChapter_02010774(char*, int);
extern "C" void SetStoryStep_020107a8(char*, int);
extern "C" void SetStorySubStep_020107dc(char*, int);
struct LocalWireless_0202b2f0;
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0*, int);
struct LocalWireless_0202c1a4;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" int func_0206e558(void* arg0);
extern "C" int SyncDayTimerWithHost_ov017_0219c774(Struct_ov017_0219d250_6* zoneMap, int isTimeOfDayChangeAllowed, int arg2);
extern "C" void* GetNoticeQueue_020936f8(void);
extern "C" void QueueNotice_02094030(void* noticeQueue, int noticeId, int arg2, int memberIndex);
extern "C" void func_0203e074(char*);
extern "C" int GetZoneMusicIndex_0209cd50(int zoneId);
struct Struct_0209cae8;
extern "C" int GetMusicIndex_0209cae8(Struct_0209cae8*);
struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
extern "C" Struct_ov017_0219d250_6* func_020999d8(unsigned char*, unsigned int);
extern "C" void ReviveMembersOnZoneEntry_ov017_0219cdc0(unsigned short zoneId, int isOwnParty, signed char memberIndex);
extern "C" void _ZN8Object3D10SetField06Et(Object3D* arg0, int arg1);
extern "C" void ResetFollowTrail_02039d24(unsigned char*);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" void StopGesture_020531f0(void* gameObject);
extern "C" void ClearPitfallTime_0203409c(unsigned char* gameObject);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void SetDQLocationVisitedFlag_ov017_0219e290(void*, unsigned short);
extern "C" void ClearMapTalkCounts_0206ebc8(void* talkCounts);
extern "C" void ClearZoneTalkCounts_0206ebdc(unsigned char*);
extern "C" void UnloadFieldObjects_ov017_021a316c(Struct_ov017_0219d250_5* gameResources);
extern "C" void SwitchAllocatorLayout_ov017_0219de70(Struct_ov017_0219d250_5* gameResources, Struct_ov017_0219d250_6* previousZoneMap, Struct_ov017_0219d250_6* zoneMap);
extern "C" void func_02012040(void*);
extern "C" unsigned char GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(Struct_ov017_0219d250_5* gameResources, int memberIndex, int isForced, int useAlternateAnimationPackage, int isFullReload);
extern "C" void UpdateActiveGrottoForZoneChange_0208fa8c(void* activeGrotto);
struct ActiveZone_020fdd44;
extern "C" void* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
struct Struct_ov017_0219d250_8;
extern "C" void UnloadZoneMonsters_ov017_0219e014(unsigned char*, Struct_ov017_0219d250_8*);
extern "C" void ResetUnoccupiedActiveZones_020288e0(void* activeZones);
extern "C" void ResetUnusedZoneMonsters_ov017_0219e0ec(void* arg0);
struct NPCManager_0203cfb4;
extern "C" void ResetNPCManager_0203cfb4(NPCManager_0203cfb4*);
struct Struct_0205859c;
extern "C" void func_0205859c(Struct_0205859c*);
extern "C" void func_ov017_0219e234(Struct_ov017_0219d250_5*, Struct_ov017_0219d250_7*, Struct_ov017_0219d250_6*, void*);
extern "C" void SetUpSingleActiveZone_ov017_0219fda0(Struct_ov017_0219d250_5* gameResources);
extern "C" void func_ov017_0219fec0(void* arg0);
extern "C" int IsQuestersRestZone_020981e4(int, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(Struct_ov017_0219d250_5* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void LinkPartyFollowers_ov017_021907dc(int, int, int, int, int);

extern char gMusicManager_02109bf4;

#if defined(jpn)
enum { Enum_ov017_0219d250_10198 = 0x2816 };
#else
enum { Enum_ov017_0219d250_10198 = 0x27d6 };
#endif

// USA: SwitchFieldZone_ov017_0219d250
extern "C" ARM void SwitchFieldZone_ov017_0219d250(Struct_ov017_0219d250_5* gameResources, unsigned char arg1) {
    Struct_ov017_0219d250_9* eventTask;
    Struct_ov017_0219d250_7* zoneEntry;
    int zoneId;
    Struct_ov017_0219d250_6* zoneMap;
    Struct_ov017_0219d250_6* previousZoneMap;
    GameState* gameState;
    char* messageWindow;
    void* zones;
    void* effectManager;
    GameObject* protagonist;
    GameObject* currentLeader;
    void* zoneList;
    void* wireless;
    void* npcManager;
    Struct_ov017_0219d250_4* party;
    int previousZoneId;
    TimeOfDay previousTimeOfDay;
    Struct_ov017_0219d250_2* partyMember;
    int i;
    int isUnloadCheckNeeded;
    void* flagManager;
    void* wirelessForPlayerCheck;
    GameState* gameStateForPlayerCheck;
    unsigned char* zoneLoadTask;
    int isFieldUnloadForced;
    int isUnloadCheckForced;
    unsigned short destinationZoneId;

    gameState = GameState::GetInstance();
    char* zone = GetZone3D_02012fe4();
    messageWindow = GetMessageWindow_020421a0();
    zones = GetActiveZones_02027ca4();
    effectManager = GetEffectManager_02057924();
    protagonist = gameState->GetProtagonist();
    currentLeader = gameState->GetUnknownGameObject();
    zoneList = func_02011584(gameState);
    zoneEntry = GetZoneEntry_0200fd0c(gameState);
    wireless = func_0202ae18();
    npcManager = GetNPCManager_0203cf4c();
    party = (Struct_ov017_0219d250_4*)GetParty_02010828(gameState);
    char* activeGrotto = (char*)&((Zone3D*)zone)->grotto_;
    func_0205ec34();
    zoneLoadTask = gameResources->pZoneLoadTask_370c_;
    if (protagonist == NULL || currentLeader == NULL) {
        return;
    }

    func_ov017_02191bdc((unsigned char*)gameResources, 1);
    zoneId = zoneEntry->zoneId_0_;
    previousZoneId = protagonist->obj3D_.GetField06();
    zoneMap = func_02099950((Struct_02095924_2*)zoneList, zoneId);
    previousZoneMap = func_02099950((Struct_02095924_2*)zoneList, previousZoneId);
    eventTask = gameResources->pEventTask_3734_;

    if (eventTask->isQueued_2_ != 0 && eventTask->isStoryReceived_178_0_ && IsLocalWirelessGuest_0202c540(wireless)) {
        SetStoryChapter_02010774((char*)gameState, eventTask->storyChapter_179_);
        SetStoryStep_020107a8((char*)gameState, eventTask->storyStep_17a_);
        SetStorySubStep_020107dc((char*)gameState, eventTask->storySubStep_17b_);
    } else {
        previousTimeOfDay = gameState->GetTimeOfDay();
        if (IsLocalWirelessGuest_0202c540(wireless) && zoneEntry->unknown_60_ == 0 && gameResources->pEventTask_3734_->isQueued_2_ == 0) {
            GameObject* firstPartyMember = gameState->GetPartyMemberByIndex(0);
            if ((firstPartyMember != NULL && zoneId == firstPartyMember->obj3D_.GetField06()) || zoneEntry->unknown_62_ != 0) {
                if (zoneEntry->unknown_62_ != 0) {
                    isUnloadCheckForced = 1;
                } else {
                    isUnloadCheckForced = 0;
                }
                gameStateForPlayerCheck = GameState::GetInstance();
                wirelessForPlayerCheck = func_0202ae18();
                flagManager = func_0205ec34();
                isUnloadCheckNeeded = 1;
                destinationZoneId = zoneMap->zoneId_0_;
                isFieldUnloadForced = 0;
                for (i = 1; i < 4; i++) {
                    if (IsLocalWirelessPlayerJoined_0202c1c0((LocalWireless_0202b2f0*)wirelessForPlayerCheck, i) &&
                        i != GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wirelessForPlayerCheck)) {
                        Struct_ov017_0219d250* partyMemberBase = (Struct_ov017_0219d250*)GetPartyMemberBaseByIndex_0200ff1c(gameStateForPlayerCheck, i);
                        if (partyMemberBase != NULL && (destinationZoneId == partyMemberBase->obj3D_0_.GetField06() || destinationZoneId == partyMemberBase->battleStartZoneId_15c_)) {
                            isUnloadCheckNeeded = 0;
                            break;
                        }
                    }
                }
                Struct_ov017_0219d250* firstPartyMemberBase = (Struct_ov017_0219d250*)GetPartyMemberBaseByIndex_0200ff1c(gameStateForPlayerCheck, 0);
                if (firstPartyMemberBase != NULL && (destinationZoneId == firstPartyMemberBase->obj3D_0_.GetField06() || destinationZoneId == firstPartyMemberBase->battleStartZoneId_15c_)) {
                    isUnloadCheckNeeded = 1;
                }
                if (isUnloadCheckForced) {
                    isUnloadCheckNeeded = 1;
                }
                if (isUnloadCheckNeeded) {
                    int isFlagDataChanged = func_0206e558(flagManager) ? 1 : 0;
                    int isTimeOfDayChanged = SyncDayTimerWithHost_ov017_0219c774(zoneMap, 1, 0);
                    isFieldUnloadForced = (isFlagDataChanged | isTimeOfDayChanged) ? 1 : 0;
                }
                if (isFieldUnloadForced) {
                    if (gameResources->isReloadCheckPending_42e9_ != 0) {
                        QueueNotice_02094030(GetNoticeQueue_020936f8(), 0x4e23, -1, 0);
                    }
                    zoneEntry->loadFlags_6e_ &= ~2;
                    func_0203e074((char*)npcManager);
                }
                if (GetZoneMusicIndex_0209cd50(zoneId) != GetMusicIndex_0209cae8((Struct_0209cae8*)&gMusicManager_02109bf4) &&
                    zoneEntry->eventId_20_ <= 0) {
                    StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
                    zoneLoadTask[0xa] = 1;
                }
            }
        }
        gameResources->isReloadCheckPending_42e9_ = 0;
        TimeOfDay currentTimeOfDay = gameState->GetTimeOfDay();
        if ((previousTimeOfDay == 0 && currentTimeOfDay != 0) || (previousTimeOfDay != 0 && currentTimeOfDay == 0)) {
            zoneEntry->loadFlags_6e_ &= ~2;
            func_0203e074((char*)npcManager);
        }
    }

    eventTask->isStoryReceived_178_0_ = 0;
    eventTask->unknown_178_1_ = 0;
    eventTask->storyChapter_179_ = 0;
    eventTask->storyStep_17a_ = 0;
    eventTask->storySubStep_17b_ = 0;
    eventTask->dayTimer_17c_ = -1.0f;
    if (zoneEntry->unknown_67_ != 0) {
        zoneEntry->loadFlags_6e_ &= ~2;
        func_0203e074((char*)npcManager);
    }
    if (zoneMap == NULL) {
        zoneMap = func_020999d8((unsigned char*)zoneList, 0);
        zoneId = zoneMap->zoneId_0_;
        zoneEntry->zoneId_0_ = zoneId;
    }
    ReviveMembersOnZoneEntry_ov017_0219cdc0(zoneId, 1, -1);

    for (int i = 0; i < party->memberCount_f7c_; i++) {
        partyMember = (Struct_ov017_0219d250_2*)gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]);
        if (partyMember != NULL) {
            _ZN8Object3D10SetField06Et(&partyMember->obj3D_0_, zoneId);
            partyMember->obj3D_0_.SetInheritedAlpha(0x1f);
            partyMember->nodeIndex_b8_ = 0;
            ResetFollowTrail_02039d24((unsigned char*)partyMember);
            if (zoneId != previousZoneId) {
                partyMember->pStatus_130_[8] = 0;
                QueuePartyMemberStatusPacket_ov017_021c9e00(party->memberObjectIndices_f78_[i], 1, 0, 1);
            }
        }
    }

    if (IsPerformingGesture_020535c8((signed char*)currentLeader)) {
        StopGesture_020531f0(currentLeader);
    }
    ClearPitfallTime_0203409c((unsigned char*)protagonist);
    if (((MessageWindow_02021b84*)messageWindow)->isOpen_998_ != NULL) {
        ResetMessageWindow_02043204(messageWindow);
    }
    CloseMessageWindow_02043124(messageWindow);

    int isMapPrefixChanged;
    if (previousZoneMap == NULL) {
        isMapPrefixChanged = 1;
    } else {
        isMapPrefixChanged = previousZoneMap->firstPrefixCharacter_5_ != zoneMap->firstPrefixCharacter_5_ || previousZoneMap->secondPrefixCharacter_6_ != zoneMap->secondPrefixCharacter_6_ || previousZoneMap->thirdPrefixCharacter_7_ != zoneMap->thirdPrefixCharacter_7_;
    }
    SetDQLocationVisitedFlag_ov017_0219e290(gameResources, zoneEntry->zoneId_0_);
    if (zoneEntry->isSetupSkipped_a_ == 0) {
        if (isMapPrefixChanged) {
            ClearMapTalkCounts_0206ebc8(gameResources->pTalkCounts_44c4_);
        }
        if (zoneId != previousZoneId) {
            ClearZoneTalkCounts_0206ebdc((unsigned char*)gameResources->pTalkCounts_44c4_);
        }
    }
    if (zoneId != previousZoneId) {
        zoneEntry->loadFlags_6e_ &= ~2;
    }
    if (!(zoneEntry->loadFlags_6e_ & 2)) {
        UnloadFieldObjects_ov017_021a316c(gameResources);
        if (((Zone3D*)zone)->internalAllocator_.GetSignedAllocator()) {
            ((Zone3D*)zone)->internalAllocator_.Destroy();
            ((Zone3D*)zone)->internalAllocator_.ResetAllocatorPointer();
        }
        SwitchAllocatorLayout_ov017_0219de70(gameResources, previousZoneMap, zoneMap);
    }
    if (zoneMap->zoneType_c_0_ == 2 && zoneMap->zoneId_0_ != 0x170c) {
        func_02012040(gameState);
    }
    if (zoneEntry->isModelReloadPending_3_ != 0) {
        QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, GetProtagonistObjectIndex_020100a8(gameState), 1, 0, 0);
        zoneEntry->isModelReloadPending_3_ = 0;
    }
    UpdateActiveGrottoForZoneChange_0208fa8c(activeGrotto);
    UnloadZoneMonsters_ov017_0219e014((unsigned char*)gameResources, (Struct_ov017_0219d250_8*)(FindActiveZone_02028bd0((ActiveZone_020fdd44*)zones, previousZoneId)));
    ResetUnoccupiedActiveZones_020288e0(zones);
    ResetUnusedZoneMonsters_ov017_0219e0ec(gameResources);
    ResetNPCManager_0203cfb4((NPCManager_0203cfb4*)npcManager);
    func_0205859c((Struct_0205859c*)effectManager);
    func_ov017_0219e234(gameResources, zoneEntry, previousZoneMap, zoneMap);
    gameResources->unknown_36f0_ = 0;
    gameResources->unknown_36f4_ = 0;
    gameResources->timeOfDay_42ea_ = gameState->GetTimeOfDay();
    gameResources->doorPushCount_42ec_ = 0;
    if (!(zoneEntry->loadFlags_6e_ & 1)) {
        SetFlags04((GameResources*)gameResources, 1);
    }
    if ((previousZoneMap == NULL || previousZoneMap->zoneId_0_ != 3) && zoneMap->zoneId_0_ == 3) {
        SetUpSingleActiveZone_ov017_0219fda0(gameResources);
    } else if (previousZoneMap != NULL && previousZoneMap->zoneId_0_ == 3 && zoneMap->zoneId_0_ != 3) {
        func_ov017_0219fec0(gameResources);
    }
    gameResources->spriteDragState_3658_ = 0;
    ((Zone3D*)zone)->SwitchZone(zoneEntry->zoneId_0_, zoneEntry->unknown_4_);
    if (IsQuestersRestZone_020981e4((int)(((Zone3D*)zone)->unk_840), zoneId) || IsQuestersRestZone_020981e4((int)(((Zone3D*)zone)->unk_840), previousZoneId)) {
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) {
            RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        } else {
            for (int i = 0; i < 4; i++) {
                if (IsNotLocalWirelessGuest_0202c508(wireless)) {
                    RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
                } else {
                    LinkPartyFollowers_ov017_021907dc((int)gameResources, 0, 1, 1, 1);
                }
            }
        }
    }
    *(unsigned short*)(zone + Enum_ov017_0219d250_10198) = 0;
    for (int i = 0; i < 4; i++) {
        if (partyMember != NULL && i != ((Struct_ov017_0219d250_3*)currentLeader)->objectIndex_4_) {
            partyMember->obj3D_0_.DisableFlag(0x1010);
        }
    }
}
