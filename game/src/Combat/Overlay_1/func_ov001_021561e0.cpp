#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "World/ZoneChest.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"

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
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct Struct_ov001_021561e0_4 {
    char unknown_0_[8];
    unsigned short eventId_8_;
    unsigned short state_a_;
    char unknown_c_[0x44];
    unsigned short flags_50_;
    char unknown_52_[RG(0x2a, 0x26)];
    SafeAllocator eventAllocator_7c_;
    char unknown_90_[0x6c];
    unsigned char isHostSyncReceived_fc_;
    char unknown_fd_[6];
    unsigned char isMemberPositionSyncBlocked_103_;
    char unknown_104_[2];
    unsigned char isScriptFinished_106_;
    char unknown_107_[0x13];
    unsigned short nextEventId_11a_;
    char unknown_11c_[8];
    SafeAllocator questDisplayAllocator_124_;
    SafeAllocator* pQuestDisplayAllocator_138_;
    char unknown_13c_[0x20];
    int isEndedByHostLoss_15c_;
    void* pStaffRollPlayer_160_;
};
struct Struct_ov001_021561e0 { char unknown_0_[RG(0x5cac, 0x5a4c)]; unsigned char unknown_5cac_; };
struct Struct_ov001_021561e0_2 { Object3D obj3D_0_; char unknown_ac_[RG(0xe0, 0xd4)]; unsigned int memberFlags_18c_; };
struct Struct_ov001_021561e0_3 { char unknown_0_[0x8c]; unsigned char flags_8c_[1]; };
struct ActiveZone_020fdd44;
struct Struct_02018300_2;
extern "C" int UpdateEventScript_ov001_02153994();
extern "C" int* func_0202ae18();
extern "C" void func_ov001_0215aac8();
extern "C" void CloseStaffRoll_ov028_021d8c20(void*);
extern "C" void SetScriptAllocator_ov001_0215aaa8(int, int);
extern "C" void TearDownEventActors_ov001_02154974(void*);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void DestroyScriptAllocators_ov001_0215aa5c();
extern "C" void* GetZone3D_02012fe4();
extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char*, unsigned int);
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" Struct_02018300_2* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" void MarkActiveZoneDoorOpen_02028c64(Struct_02018300_2*, int);
extern "C" Struct_ov001_021561e0_3* func_0205ec34();
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" void SendHostSyncOrRequest_ov017_021d0490(int);
extern AllocatorUnion gMainHeap_02114e20;

// USA: UpdateEventTeardownState_ov001_021561e0
extern "C" ARM int UpdateEventTeardownState_ov001_021561e0(Struct_ov001_021561e0_4* eventTask) {
    if (UpdateEventScript_ov001_02153994() != 1) return eventTask->state_a_;
    eventTask->isScriptFinished_106_ = 1;
    if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return 11;
    GameResources* gameResources = GetGameResources();
    GameState* gameState = GameState::GetInstance();
    int* wireless = func_0202ae18();
    if (eventTask->isEndedByHostLoss_15c_) ((Struct_ov001_021561e0*)gameState)->unknown_5cac_ = 0;
    func_ov001_0215aac8();
    if (eventTask->pStaffRollPlayer_160_) {
        CloseStaffRoll_ov028_021d8c20(eventTask->pStaffRollPlayer_160_);
        eventTask->pStaffRollPlayer_160_ = 0;
    }
    if (eventTask->flags_50_ & 4) SetScriptAllocator_ov001_0215aaa8(1, 0);
    TearDownEventActors_ov001_02154974(eventTask);
    if ((eventTask->flags_50_ & 2) || (eventTask->flags_50_ & 8)) {
        SignedAllocatorHeader* questDisplayBlock = eventTask->questDisplayAllocator_124_.GetSignedAllocator();
        if (questDisplayBlock) {
            eventTask->questDisplayAllocator_124_.Destroy();
            eventTask->eventAllocator_7c_.Free(questDisplayBlock);
        }
        if (eventTask->pQuestDisplayAllocator_138_) {
            SignedAllocatorHeader* mainHeapQuestDisplayBlock = eventTask->pQuestDisplayAllocator_138_->GetSignedAllocator();
            if (mainHeapQuestDisplayBlock) {
                eventTask->pQuestDisplayAllocator_138_->Destroy();
                func_02012da4(&gMainHeap_02114e20, mainHeapQuestDisplayBlock);
                eventTask->pQuestDisplayAllocator_138_ = 0;
            }
        }
    }
    if (!TestFlags00(gameResources, 0x1000) || !eventTask->nextEventId_11a_) {
        SignedAllocatorHeader* eventBlock = eventTask->eventAllocator_7c_.GetSignedAllocator();
        if (eventBlock) {
            eventTask->eventAllocator_7c_.Destroy();
            func_02012da4(&gMainHeap_02114e20, eventBlock);
        }
        DestroyScriptAllocators_ov001_0215aa5c();
    }
    Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
    Struct_020134e0::Struct_02018300* door = (Struct_020134e0::Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&zone->substruct_6c_, 2);
    while (door) {
        if (door->typeData_2c_.unknown1_0_.unknown_2_4_ & 0x200) {
            int doorIndex = GetDoorIndex_02018bc4(zone, door);
            Struct_02018300_2* activeZone = FindActiveZone_02028bd0(GetActiveZones_02027ca4(), zone->currentZoneID_);
            if (activeZone) MarkActiveZoneDoorOpen_02028c64(activeZone, doorIndex);
            door->typeData_2c_.unknown1_0_.unknown_2_4_ &= ~0x200;
        }
        door = door->pNext_70_;
    }
    if (eventTask->eventId_8_ == 0x730a) {
        Struct_ov001_021561e0_3* flagManager = func_0205ec34();
        SetFlag_0206df6c(flagManager, flagManager->flags_8c_, 0x1142, 0);
    }
    for (int i = 0; i < 4; ++i) {
        Struct_ov001_021561e0_2* partyMemberBase = (Struct_ov001_021561e0_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (partyMemberBase) {
            partyMemberBase->obj3D_0_.DisableFlag(0x800000);
            partyMemberBase->memberFlags_18c_ &= ~2;
        }
    }
    if (!IsLocalWirelessOn_0202b7d8(wireless) || IsNotLocalWirelessGuest_0202c508(wireless)) return 10;
    SendHostSyncOrRequest_ov017_021d0490(0);
    eventTask->isHostSyncReceived_fc_ = 0;
    eventTask->isMemberPositionSyncBlocked_103_ = 0;
    return 16;
}
