#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


#if defined(jpn)
#define data_020e909c data_020e91a8
#endif

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" void* func_0205ec34(void);
extern "C" void* GetFollowCamera_020100f8(char* gameState);

struct Struct_0200ffc0
{
    char unknown_0_[0x32c];
    void* pShip_32c_;
};
extern "C" void* GetShip_0200ffc0(struct Struct_0200ffc0* gameState);

extern "C" void* GetZoneEntry_0200fd0c(GameState*);

extern "C" void func_020da77c(void* arg0, int arg1, void* arg2);

extern "C" void SetCameraTargetObjectIndex_020a2770(void* camera, short targetObjectIndex);

extern "C" void SetObject3DRotation_0203db34(unsigned char* object, int x, int y, int z);

extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);

extern "C" void QueueShipPositionPacket_ov017_021d1a18(int shipZoneId, short shipFeatureId, short isShipAtSea, unsigned char arg3);

struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);

extern "C" void* func_0201b678(void* arg0, void* arg1);
struct Struct_020a6aac;
extern "C" int GetGroundHeight_02018fbc(Struct_020a6aac*, Vector3fix*);
extern "C" void PlacePartyOnZoneEntry_ov017_0219c598(int* requestedPosition, short* requestedFacing, int isForced);

extern "C" void* func_0201b754(void* arg0, int arg1);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState*, int);

struct Struct_02017a94;
struct BMDJEntry_0201b600;
struct BMDJEntry_02013380;
extern "C" struct BMDJEntry_0201b600* FindFirstBMDJEntry_0201b600(Struct_02017a94*, int, unsigned short);
extern "C" void SetBMDJEntryVisible_02013380(struct BMDJEntry_02013380* entry, int bmdjId, int isVisible);
extern "C" void func_0201b8c8(struct Struct_02017a94* arg0, int arg1, int arg2, int arg3);

extern "C" void UnloadVehicleEffects_020da244(void* vehicleEffects);

extern "C" void func_020a6aa4(Vector3i* arg0, int arg1, int arg2, int arg3);

struct Struct_ov017_021d82fc_2;
extern Struct_ov017_021d82fc_2 data_ov017_021d82fc;
extern Vector3i data_020e909c;

struct Struct_020a6aac_2
{
    unsigned char unknown_0_[0x1f8];
    unsigned char isSwaying_1f8_;
    unsigned char unknown_1f9_[7];
    float swaySpeed_200_;
    int swayAmplitude_204_;
};
struct Struct_020a6aac_3
{
    Object3D obj3D_0_;
    unsigned char unknown_ac_[0x144 - 0xac];
    Vector3i previousPosition_144_;
    unsigned char unknown_150_[4];
    unsigned char isControllable_154_;
};
struct Struct_020a6aac_4
{
    unsigned char unknown_0_[5];
    unsigned char isDefaultPlacementSkipped_5_;
    unsigned char unknown_6_[0x20 - 6];
    int eventId_20_;
};
struct Struct_020a6aac_5
{
    unsigned char unknown_0_[8];
    Vector3i shipPosition_8_;
    unsigned char unknown_14_[0x20 - 0x14];
    short shipFacing_20_;
    unsigned char unknown_22_[0x2c - 0x22];
    unsigned short featureId_2c_;
    short landingFacing_2e_;
    Vector3i landingPosition_30_;
    unsigned char unknown_3c_[4];
    Vector3i oceanPosition_40_;
};
struct Struct_ov017_021d82fc_2
{
    unsigned char unknown_0_[0xe];
    unsigned char effectKind_e_;
};

struct Struct_020a6aac_6
{
    int parentObjectIndex_0_;
    unsigned char unknown_4_;
};

static inline Struct_020236dc_3* inline_020a6728(Zone3D* arg0) { return (Struct_020236dc_3*)(arg0->unk_276c + 8); }

// JPN: func_020a8850
// USA: PlaceShipOnZoneEntry_020a6aac
extern "C" ARM void PlaceShipOnZoneEntry_020a6aac(unsigned int* gameResources, int zoneId, int previousZoneId)
{
    GameState* gameState = GameState::GetInstance();
    Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
    LightingManager::GetInstance();
    void* wireless = func_0202ae18();
    func_0205ec34();
    Struct_020a6aac_2* camera = (Struct_020a6aac_2*)GetFollowCamera_020100f8((char*)gameState);
    Struct_020a6aac_3* ship = (Struct_020a6aac_3*)GetShip_0200ffc0((struct Struct_0200ffc0*)gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    Struct_020a6aac_4* zoneEntry = (Struct_020a6aac_4*)GetZoneEntry_0200fd0c(gameState);

    if ((unsigned int)(zoneId - 0x170c) <= 3) {
        camera->isSwaying_1f8_ = 1;
        camera->swaySpeed_200_ = 1.0f;
        camera->swayAmplitude_204_ = 0x1000;
    } else {
        camera->isSwaying_1f8_ = 0;
    }

    if (zoneId == 0x2710) {
        Struct_020a6aac_4* zoneEntry = (Struct_020a6aac_4*)GetZoneEntry_0200fd0c(gameState);
        int isLinerEvent = 0;
        if (zoneEntry->eventId_20_ == 0x25f1)
        {
            isLinerEvent = 1;
        }
        struct Struct_020a6aac_6 effectParams;
        effectParams.parentObjectIndex_0_ = -1;
        effectParams.unknown_4_ = 0;
        if (isLinerEvent) {
            effectParams.parentObjectIndex_0_ = 0xa0;
            func_020da77c(&data_ov017_021d82fc, 2, &effectParams);
        } else {
            effectParams.parentObjectIndex_0_ = 0xc9;
            func_020da77c(&data_ov017_021d82fc, 1, &effectParams);
        }
        SetCameraTargetObjectIndex_020a2770(camera, 0xc9);
        ship->obj3D_0_.DisableFlag(0x100);
        ship->obj3D_0_.MakeVisible();
        ship->isControllable_154_ = 1;
        ship->obj3D_0_.SetScale(0xa0, 0xa0, 0xa0);
        SetFlags04((GameResources*)gameResources, 0x10004);
        Struct_020236dc_3* shipState = inline_020a6728(zone);
        ship->obj3D_0_.position_ = shipState->shipPosition_0_;
        shipState = inline_020a6728(zone);
        ship->previousPosition_144_ = shipState->shipPosition_0_;
        int shipRotation = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipRotation_c_;
        SetObject3DRotation_0203db34((unsigned char*)ship, 0, shipRotation, 0);
        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && isLinerEvent == 0) {
            (*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_ = 1;
            QueueShipPositionPacket_ov017_021d1a18(1, -1, 1, 0);
        }
        if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
            ship->obj3D_0_.position_.x = 0x19000;
            ship->obj3D_0_.position_.y = 0x199;
            ship->obj3D_0_.position_.z = 0x38ccc;
            SetFacingInstantly_02033874((struct Struct_02033834*)ship, 0);
        }
    } else if (zoneId == 0x2774) {
        ship->isControllable_154_ = 0;
        ship->obj3D_0_.MakeVisible();
    } else if (zoneId >= 0x4e20 && zoneId <= 0x752f) {
        if (ship == 0)
        {
            return;
        }
        {
            ship->isControllable_154_ = 0;
            ship->obj3D_0_.SetScale(0x180, 0x180, 0x180);
            if (previousZoneId == 0x2710) {
                Struct_020a6aac_5* mooring = (Struct_020a6aac_5*)func_0201b678(zone, &(*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipPosition_0_);
                if (mooring != 0) {
                    Vector3i landingPosition = mooring->landingPosition_30_;
                    landingPosition.y = GetGroundHeight_02018fbc((Struct_020a6aac*)zone, &landingPosition);
                    if (zoneEntry->isDefaultPlacementSkipped_5_ == 0) {
                        currentLeader->obj3D_.position_ = landingPosition;
                        SetObject3DRotation_0203db34((unsigned char*)currentLeader, 0, mooring->landingFacing_2e_, 0);
                        PlacePartyOnZoneEntry_ov017_0219c598(&landingPosition.x, &mooring->landingFacing_2e_, 0);
                    }
                    (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_ = mooring->featureId_2c_;
                    (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_ = (unsigned short)zoneId;
                }
                SetCameraTargetObjectIndex_020a2770(camera, currentLeader->obj3D_.unknown_4_);
                ClearFlags04((GameResources*)gameResources, 0x10004);
                (*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_ = 0;
                short shipZoneId = (short)(*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_;
                short shipFeatureId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_;
                QueueShipPositionPacket_ov017_021d1a18(shipZoneId, shipFeatureId, 0, 0);
            } else if (previousZoneId == 0x170c) {
                short shipFeatureId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_;
                Struct_020a6aac_5* mooring = (Struct_020a6aac_5*)func_0201b754(zone, shipFeatureId);
                if (mooring != 0) {
                    Vector3i landingPosition = mooring->landingPosition_30_;
                    landingPosition.y = GetGroundHeight_02018fbc((Struct_020a6aac*)zone, &landingPosition);
                    if (zoneEntry->isDefaultPlacementSkipped_5_ == 0) {
                        currentLeader->obj3D_.position_ = landingPosition;
                        PlacePartyOnZoneEntry_ov017_0219c598(&landingPosition.x, &mooring->landingFacing_2e_, 0);
                    }
                }
                SetCameraTargetObjectIndex_020a2770(camera, currentLeader->obj3D_.unknown_4_);
                ClearFlags04((GameResources*)gameResources, 0x10004);
            }
            unsigned short shipZoneId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_;
            if (zoneId == shipZoneId) {
                short shipFeatureId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_;
                Struct_020a6aac_5* mooring = (Struct_020a6aac_5*)func_0201b754(zone, shipFeatureId);
                if (mooring != 0) {
                    ship->obj3D_0_.EnableFlag(0x100);
                    ship->obj3D_0_.position_ = mooring->shipPosition_8_;
                    ship->previousPosition_144_ = mooring->shipPosition_8_;
                    SetFacingInstantly_02033874((struct Struct_02033834*)ship, mooring->shipFacing_20_);
                    Vector3i oceanPosition = mooring->oceanPosition_40_;
                    (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipPosition_0_ = oceanPosition;
                }
                ship->obj3D_0_.MakeVisible();
            } else {
                ship->obj3D_0_.MakeHidden();
            }
        }
    } else if (zoneId == 0x170c) {
        if (previousZoneId == 0x2710) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            SetCameraTargetObjectIndex_020a2770(camera, currentLeader->obj3D_.unknown_4_);
            ClearFlags04((GameResources*)gameResources, 0x10004);
            ClearGameObjectByIndex_0200fd48(gameState, 0xc9);
            if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                if ((*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_ == 0) {
                    func_0201b8c8((struct Struct_02017a94*)zone, 0, 1, 0);
                } else {
                    func_0201b8c8((struct Struct_02017a94*)zone, 1, 0, 1);
                }
            } else {
                func_0201b8c8((struct Struct_02017a94*)zone, 1, 0, 1);
                (*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_ = 1;
                QueueShipPositionPacket_ov017_021d1a18(1, -1, 1, 0);
            }
        } else {
            if ((*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_ != 0) {
                func_0201b8c8((struct Struct_02017a94*)zone, 1, 0, 1);
                QueueShipPositionPacket_ov017_021d1a18(1, -1, 1, 0);
            } else {
                func_0201b8c8((struct Struct_02017a94*)zone, 0, 1, 0);
                short shipZoneId = (short)(*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_;
                short shipFeatureId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_;
                QueueShipPositionPacket_ov017_021d1a18(shipZoneId, shipFeatureId, 0, 0);
            }
        }
    } else if (zoneId == 0x76c) {
        Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
        if (previousZoneId == 0x2710) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            Vector3i landingPosition = data_020e909c;
            short landingFacing = 0x570;
            currentLeader->obj3D_.position_ = landingPosition;
            SetFacingInstantly_02033874((struct Struct_02033834*)currentLeader, landingFacing);
            PlacePartyOnZoneEntry_ov017_0219c598(&landingPosition.x, &landingFacing, 0);
            (*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_ = 0;
            QueueShipPositionPacket_ov017_021d1a18((short)zoneId, -1, 0, 0);
            (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_ = 0;
            (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_ = (unsigned short)zoneId;
            short leaderIndex = gameState->GetUnknownGameObject()->obj3D_.unknown_4_;
            SetCameraTargetObjectIndex_020a2770(camera, leaderIndex);
            ClearFlags04((GameResources*)gameResources, 0x10004);
            struct BMDJEntry_0201b600* shipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 4);
            if (shipEntry != 0)
            {
                SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)shipEntry, 0, 1);
            }
            struct BMDJEntry_0201b600* secondShipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 0x28);
            if (secondShipEntry != 0)
            {
                SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)secondShipEntry, 0, 1);
            }
        } else {
            unsigned short shipZoneId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_;
            if (shipZoneId == 0x76c) {
                struct BMDJEntry_0201b600* shipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 4);
                if (shipEntry != 0)
                {
                    SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)shipEntry, 0, 1);
                }
                struct BMDJEntry_0201b600* secondShipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 0x28);
                if (secondShipEntry != 0)
                {
                    SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)secondShipEntry, 0, 1);
                }
            } else {
                struct BMDJEntry_0201b600* shipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 4);
                if (shipEntry != 0)
                {
                    SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)shipEntry, 0, 0);
                }
                struct BMDJEntry_0201b600* secondShipEntry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)zone, 0, 0x28);
                if (secondShipEntry != 0)
                {
                    SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)secondShipEntry, 0, 0);
                }
            }
        }
        ClearGameObjectByIndex_0200fd48(gameState, 0xc9);
    } else {
        if (previousZoneId == 0x2710) {
            ClearFlags04((GameResources*)gameResources, 0x10004);
            ClearGameObjectByIndex_0200fd48(gameState, 0xc9);
            short leaderIndex = gameState->GetUnknownGameObject()->obj3D_.unknown_4_;
            SetCameraTargetObjectIndex_020a2770(camera, leaderIndex);
            short shipZoneId = (short)(*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipZoneId_12_;
            short shipFeatureId = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipFeatureId_10_;
            unsigned char isShipAtSea = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).isShipAtSea_14_;
            QueueShipPositionPacket_ov017_021d1a18(shipZoneId, shipFeatureId, isShipAtSea, 1);
            unsigned char effectKind = data_ov017_021d82fc.effectKind_e_;
            if (!(effectKind != 1 && effectKind != 2)) {
                UnloadVehicleEffects_020da244(&data_ov017_021d82fc);
            }
        }
    }

    Vector3i shipPosition = (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipPosition_0_;
    if (shipPosition.x == 0 && shipPosition.z == 0) {
        func_020a6aa4(&shipPosition, 0x19000, 0x199, 0x38ccc);
        (*(Struct_020236dc_3*)(zone->unk_276c + 8)).shipPosition_0_ = shipPosition;
    }
}
