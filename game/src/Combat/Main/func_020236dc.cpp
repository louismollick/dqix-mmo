#include <globaldefs.h>
#include "Combat/ActionDisplay.h"
#include "Combat/CombatantRecovery.h"
#include "Combat/MapDisplay.h"
#include "GameState/GameState.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/GameResources.h"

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
#define func_02046708 func_02047528
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct Struct_020236dc_5 : Struct_020236dc_2 {
    unsigned char unknown_190_[0x1b2 - 0x190];
    unsigned short battleId_1b2_;
};
struct Struct_02021f88 {
    unsigned char hasMapPosition_0_;
    unsigned char groupNumber_1_;
    unsigned char zoneCount_2_;
    unsigned char unknown_3_;
    short* pZoneIds_4_;
    int mapX_8_;
    int mapZ_c_;
    Struct_02021f88* pNext_10_;
};
struct Struct_02021394_2;
struct Struct_020236dc_6 {
    unsigned char unknown_0_[0x8c];
    unsigned char flags_8c_[1];
};
struct GlobalFlags_02012de8;
struct Struct_020236dc_7;
extern "C" void* GetZone3D_02012fe4();
extern "C" void* func_0202ae18();
extern "C" void* func_0205ec34();
extern "C" void* func_020d6c00();
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" int func_02046708(GlobalFlags_02012de8*, unsigned int);
extern "C" void GetPartyMemberMinimapMarkerPosition_02053f58(Struct_020236dc_7*, int*, int*);
extern "C" unsigned char GetPartyMemberMinimapZoneGroupNumber_02053f74(void*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int GetFollowLineIndex_02039874(void*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" int func_02021394(Struct_02021394_2*, int, int, short*, short*);
#if defined(jpn)
#define data_020e704c data_020e78e8
#endif
extern unsigned short data_020e704c[];

struct Struct_020236dc_4 {
    Struct_020236dc* pMarkers_0_;
    int markerCount_4_;
};

// USA: CollectMinimapMarkers_020236dc
extern "C" ARM int CollectMinimapMarkers_020236dc(Struct_020236dc* markers, unsigned char* groupMarkerCounts, Vector3i* leaderPosition) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GameObject* protagonist = gameState->GetProtagonist();
    Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
    func_0202ae18();
    Struct_020236dc_6* flagManager = (Struct_020236dc_6*)func_0205ec34();
    GlobalFlags_02012de8* globalFlags = (GlobalFlags_02012de8*)func_020d6c00();
    Struct_02021394_2* subScreenDisplay = (Struct_02021394_2*)gameResources->unknown_ptr_36d0;
    Struct_020236dc_4 markerList;
    markerList.pMarkers_0_ = markers;
    markerList.markerCount_4_ = 0;
    for (int i = 0; i < 4; ++i) {
        Struct_020236dc_5* member = (Struct_020236dc_5*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (!member || !(member->memberFlags_18c_ & 8)) continue;
        if (GetCompanionByIndex_0200ff58(gameState, i)) {
            unsigned char j = 0;
            unsigned short zoneNumber = zone->unknown_4_;
            int isZoneListed = 0;
            for (; data_020e704c[j]; ++j) {
                if (zoneNumber == data_020e704c[j]) {
                    isZoneListed = 1;
                    break;
                }
            }
            if (isZoneListed) continue;
        }
        Struct_020236dc* marker = &markerList.pMarkers_0_[markerList.markerCount_4_];
        marker->memberIndex_14_ = i;
        ++markerList.markerCount_4_;
        marker->isInBattle_11_ = member->battleId_1b2_ && !func_02046708(globalFlags, 0x80000) ? 1 : 0;
        marker->isInProtagonistZone_12_ = protagonist ? protagonist->obj3D_.GetField06() == member->obj3D_.GetField06() : 0;
        if (member->memberFlags_18c_ & 0x10) {
            GetPartyMemberMinimapMarkerPosition_02053f58((Struct_020236dc_7*)member, &marker->position_0_.x, &marker->position_0_.z);
            marker->zoneGroupNumber_10_ = GetPartyMemberMinimapZoneGroupNumber_02053f74(member);
            marker->indexInGroup_f_ = groupMarkerCounts[marker->zoneGroupNumber_10_];
            ++groupMarkerCounts[marker->zoneGroupNumber_10_];
            if (i == GetProtagonistObjectIndex_020100a8(gameState)) {
                leaderPosition->x = marker->position_0_.x;
                leaderPosition->z = marker->position_0_.z;
            }
        } else {
            Vector3i memberPosition = member->obj3D_.position_;
            marker->position_0_.x = memberPosition.x;
            marker->position_0_.y = memberPosition.y;
            marker->position_0_.z = memberPosition.z;
            marker->indexInGroup_f_ = -1;
        }
        marker->metatileIndex_c_ = 5;
        marker->palette_d_ = member->obj3D_.unknown_4_ + 4;
        GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, i);
        if (partyMember && (member->obj3D_.unknown_4_ == 0 || companion)) marker->destinationObjIndex_e_ = GetFollowLineIndex_02039874(partyMember) + 0x58;
        else marker->destinationObjIndex_e_ = member->obj3D_.unknown_4_ + 0x5b;
        if (partyMember) marker->followLineIndex_13_ = GetFollowLineIndex_02039874(partyMember);
        if (member->unknown_ac_.unknown_84_->unknown_0_ & 1) {
            marker->metatileIndex_c_ = 6;
            marker->palette_d_ = 6;
        }
    }
    int isShipZoneListed = 0;
    Struct_02020554* subScreenDisplayView = GetGameResources()->unknown_ptr_36d0;
    if (subScreenDisplayView) {
        for (Struct_02021f88* zoneGroup = subScreenDisplayView->pZoneGroups_754_; zoneGroup; zoneGroup = zoneGroup->pNext_10_) {
            for (int i = 0; i < zoneGroup->zoneCount_2_; ++i) {
                int groupZoneId = (unsigned short)zoneGroup->pZoneIds_4_[i];
                int shipZoneId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_;
                if (groupZoneId == shipZoneId) {
                    isShipZoneListed = 1;
                    break;
                }
            }
        }
    }
    if (isShipZoneListed && func_0206dfb0((int)flagManager, flagManager->flags_8c_, 0x2b)) {
        short shipMapX = 0;
        short shipMapZ = 0;
        if (func_02021394(subScreenDisplay, (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_, (unsigned char)(*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_, &shipMapX, &shipMapZ)) {
            Struct_020236dc* shipMarker = &markerList.pMarkers_0_[markerList.markerCount_4_];
            ++markerList.markerCount_4_;
            VectorizedMemset(shipMarker, 0, sizeof(*shipMarker));
            shipMarker->indexInGroup_f_ = -1;
            shipMarker->memberIndex_14_ = 0xff;
            shipMarker->position_0_.x = shipMapX << 12;
            shipMarker->position_0_.z = shipMapZ << 12;
            shipMarker->metatileIndex_c_ = 0x1b;
            shipMarker->palette_d_ = 7;
            shipMarker->destinationObjIndex_e_ = 0x74;
        }
    }
    return markerList.markerCount_4_;
}
