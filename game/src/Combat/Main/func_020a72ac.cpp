#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_020a72ac {
    Object3D unknown_0_;
    unsigned char unknown_ac_[0x144 - 0xac];
    Vector3i previousPosition_144_;
};
struct Struct_020a72ac_2 {
    unsigned char unknown_0_[8];
    Vector3i shipPosition_8_;
    unsigned char unknown_14_[0x20 - 0x14];
    short shipFacing_20_;
};
struct Struct_02017a94;
struct BMDJEntry_02013380;
struct Struct_02033834;
struct Struct_0200ffc0;

struct Struct_020a72ac_3 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    char unknown_2_[0x27c4 - 2];
#else
    char unknown1_2_[0x2784 - 2];
#endif
    short shipFeatureId_2784_;
    unsigned short shipZoneId_2786_;
    unsigned char isShipAtSea_2788_;
};

extern "C" void* func_0202ae18();
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void func_020a6aa4(Vector3i* arg0, int arg1, int arg2, int arg3);
extern "C" void* GetShip_0200ffc0(struct Struct_0200ffc0* gameState);
extern "C" struct Struct_02017a94* FindFirstBMDJEntry_0201b600(Struct_02017a94* zone, int bmdjId, unsigned short entryId);
extern "C" void SetBMDJEntryVisible_02013380(struct BMDJEntry_02013380* entry, int bmdjId, int isVisible);
extern "C" void func_0201b8c8(struct Struct_02017a94* arg0, int arg1, int arg2, int arg3);
extern "C" void* func_0201b754(void* arg0, int arg1);
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);

// USA: UpdateShipPlacement_020a72ac
extern "C" ARM void UpdateShipPlacement_020a72ac(struct Struct_020a72ac_3* zone) {
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    void* wireless = func_0202ae18();
    LightingManager::GetInstance();
    Object3D* ship = static_cast<Object3D*>(GetShip_0200ffc0((struct Struct_0200ffc0*)gameState));
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    gameState->GetPartyMemberByIndex(0);

    if (zone->isShipAtSea_2788_ == 0) {
        if (zone->shipZoneId_2786_ == zone->currentZoneID_0_) {
            if (zone->currentZoneID_0_ == 0x76c) {
                struct Struct_02017a94* shipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 4);
                if (shipEntry) SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)shipEntry, 0, 1);
                shipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 0x28);
                if (shipEntry) SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)shipEntry, 0, 1);
            } else if (ship) {
                ship->MakeVisible();
                Struct_020a72ac_2* mooring = static_cast<Struct_020a72ac_2*>(func_0201b754(zone, zone->shipFeatureId_2784_));
                if (mooring) {
                    ship->position_ = mooring->shipPosition_8_;
                    reinterpret_cast<Struct_020a72ac*>(ship)->previousPosition_144_ = mooring->shipPosition_8_;
                    SetFacingInstantly_02033874((struct Struct_02033834*)ship, mooring->shipFacing_20_);
                }
            }
        } else {
            if (zone->currentZoneID_0_ == 0x170c) {
                func_0201b8c8((struct Struct_02017a94*)zone, 0, 1, 0);
            } else if (zone->currentZoneID_0_ == 0x2774 || zone->currentZoneID_0_ == 0x2710) {
                if (ship) ship->MakeVisible();
            } else if (ship) {
                ship->MakeHidden();
            }
        }
    } else {
        if (zone->shipZoneId_2786_ == zone->currentZoneID_0_) {
            if (ship) ship->MakeHidden();
        } else if (zone->currentZoneID_0_ == 0x170c) {
            func_0201b8c8((struct Struct_02017a94*)zone, 1, 0, 1);
            Vector3i leaderPosition = currentLeader->obj3D_.position_;
            if (leaderPosition.z >= 0x6000 && leaderPosition.x >= -0x8333 && leaderPosition.x <= -0x5ccc) {
                func_020a6aa4(&leaderPosition, -0x7000, 0x2e1, 0x5e66);
                currentLeader->obj3D_.position_ = leaderPosition;
            }
        } else if (zone->currentZoneID_0_ == 0x76c) {
            struct Struct_02017a94* hiddenShipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 4);
            if (hiddenShipEntry) SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)hiddenShipEntry, 0, 0);
            hiddenShipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 0x28);
            if (hiddenShipEntry) SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)hiddenShipEntry, 0, 0);
        } else if (zone->currentZoneID_0_ == 0x2774) {
            if (ship) ship->MakeVisible();
        } else if (IsLocalWirelessGuest_0202c540(wireless) && zone->currentZoneID_0_ == 0x2710) {
            if (ship) ship->MakeVisible();
        } else if (ship) {
            ship->MakeHidden();
        }
    }
}
