#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" void* GetFollowCamera_020100f8(char* gameState);
struct Struct_0200ffd0;
extern "C" void* GetStarflight_0200ffd0(struct Struct_0200ffd0* gameState);
extern "C" void* GetZoneEntry_0200fd0c(GameState*);
extern "C" void func_020da77c(void* arg0, int arg1, void* arg2);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void SetCameraTargetObjectIndex_020a2770(void* camera, short targetObjectIndex);
extern "C" void SetStarflightStop_ov017_021d1c2c(unsigned char starflightStop, unsigned short arg1);
extern "C" int func_0201b868(void* arg0, int arg1);
struct Struct_020acecc_7;
extern "C" void func_020ad1f0(struct Struct_020acecc_7* arg0, int arg1, int arg2, int arg3);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" void UnloadVehicleEffects_020da244(void* vehicleEffects);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
extern "C" unsigned char GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int GetGroundHeight_02018fbc(void* zone, Vector3i* position);
extern "C" void PlacePartyOnZoneEntry_ov017_0219c598(int* requestedPosition, short* requestedFacing, int isForced);

struct Struct_020acecc
{
    unsigned short starflightStop_0_;
    unsigned short unknown_2_;
    Vector3i starflightPosition_4_;
    int starflightFacing_10_;
    int boardingX_14_;
    int boardingZ_18_;
};

struct Struct_020acecc_2
{
#if defined(jpn)
    unsigned char unknown_0_[0x27f4];
#else
    unsigned char unknown1_0_[0x27b4];
#endif
    Struct_020acecc starflightState_27b4_;
};

struct Struct_020acecc_3
{
    unsigned char unknown_0_[8];
    Vector3i position_8_;
    unsigned char unknown_14_[0x20 - 0x14];
    short facing_20_;
};

struct Struct_020acecc_4
{
    unsigned char unknown_0_[0x61];
    unsigned char isStarflightArrival_61_;
};

struct Struct_020acecc_5
{
    Object3D obj3D_0_;
    unsigned char unknown_ac_[0x13c - 0xac];
    int flightPhase_13c_;
    unsigned char unknown_140_[0x19c - 0x140];
    unsigned char isControllable_19c_;
};

struct Struct_ov017_021d82fc_4
{
    unsigned char unknown_0_[0xe];
    unsigned char effectKind_e_;
};

struct Struct_020acecc_6
{
    int parentObjectIndex_0_;
    unsigned char unknown_4_;
};

extern "C" void func_020ad1f8(Struct_020acecc_2* arg0, int arg1, int arg2);
extern "C" Struct_020acecc_3* func_0201b78c(Struct_020acecc_2* arg0, Vector3i* arg1);
extern "C" void func_020adfa8(Struct_020acecc_5* arg0);

extern Struct_ov017_021d82fc_4 data_ov017_021d82fc;
extern int gSoundEffectManager_02108760;

// USA: PlaceStarflightOnZoneEntry_020acecc
extern "C" ARM void PlaceStarflightOnZoneEntry_020acecc(unsigned int* gameResources, int zoneId, int previousZoneId)
{
    GameState* gameState = GameState::GetInstance();
    Struct_020acecc_2* zone = (Struct_020acecc_2*)GetZone3D_02012fe4();
    func_0202ae18();
    void* camera = GetFollowCamera_020100f8((char*)gameState);
    Struct_020acecc_5* starflight = (Struct_020acecc_5*)GetStarflight_0200ffd0((struct Struct_0200ffd0*)gameState);
    Struct_020acecc_4* zoneEntry = (Struct_020acecc_4*)GetZoneEntry_0200fd0c(gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    gameState->GetPartyMemberByIndex(0);
    func_020ad1f8(zone, zoneId, previousZoneId);

    if (zoneEntry->isStarflightArrival_61_ != 0) {
        Struct_020acecc_3* landingFeature = func_0201b78c(zone, &zone->starflightState_27b4_.starflightPosition_4_);
        if (landingFeature != 0) {
            Vector3i landingPosition = landingFeature->position_8_;
            landingPosition.y = GetGroundHeight_02018fbc(zone, &landingPosition);
            currentLeader->obj3D_.position_ = landingPosition;
            PlacePartyOnZoneEntry_ov017_0219c598(&landingPosition.x, &landingFeature->facing_20_, 0);
        }
    }

    if (zoneId == 0x2774) {
        Struct_020acecc_6 effectParams;
        effectParams.parentObjectIndex_0_ = -1;
        effectParams.unknown_4_ = 0;
        effectParams.parentObjectIndex_0_ = starflight->obj3D_0_.unknown_4_;
        func_020da77c(&data_ov017_021d82fc, 3, &effectParams);
        LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0xa0, 0xa0);
        SetCameraTargetObjectIndex_020a2770(camera, 0xca);
        starflight->isControllable_19c_ = 1;
        starflight->flightPhase_13c_ = 0;
        SetStarflightStop_ov017_021d1c2c(0, 1);
        if (func_0201b868(zone, previousZoneId) != 0) {
            Vector3i starflightPosition;
            func_020ad1f0((struct Struct_020acecc_7*)&starflightPosition, 0, 0, 0);
            starflightPosition.x = zone->starflightState_27b4_.boardingX_14_;
            starflightPosition.z = zone->starflightState_27b4_.boardingZ_18_;
            if (previousZoneId >= 0x4e20 && previousZoneId <= 0x752f) {
                starflightPosition.x = fix32_Divide(starflightPosition.x, 0x6000);
                starflightPosition.y = fix32_Divide(starflightPosition.y, 0x6000);
                starflightPosition.z = fix32_Divide(starflightPosition.z, 0x6000);
            }
            starflight->obj3D_0_.position_ = starflightPosition;
            SetFacingInstantly_02033874((struct Struct_02033834*)starflight, 0x3244);
            func_020adfa8(starflight);
        } else {
            starflight->obj3D_0_.position_ = zone->starflightState_27b4_.starflightPosition_4_;
            SetFacingInstantly_02033874((struct Struct_02033834*)starflight, zone->starflightState_27b4_.starflightFacing_10_);
            func_020adfa8(starflight);
        }
        SetFlags04((GameResources*)gameResources, 0x10044);
        ClearFlags04((GameResources*)gameResources, 0x40000);
    } else if (zoneId >= 0x4e20 && zoneId <= 0x752f && previousZoneId == 0x2774) {
        SetStarflightStop_ov017_021d1c2c(zone->starflightState_27b4_.starflightStop_0_, (unsigned char)zone->starflightState_27b4_.unknown_2_);
        short leaderIndex = gameState->GetUnknownGameObject()->obj3D_.unknown_4_;
        SetCameraTargetObjectIndex_020a2770(camera, leaderIndex);
        ClearFlags04((GameResources*)gameResources, 0x10044);
        SetFlags04((GameResources*)gameResources, 0x40000);
    } else if (zoneId != 0x2774 && previousZoneId == 0x2774) {
        if (data_ov017_021d82fc.effectKind_e_ == 3) {
            UnloadVehicleEffects_020da244(&data_ov017_021d82fc);
        }
        UnloadExtraSoundSet_0205ebec(&gSoundEffectManager_02108760);
        SetStarflightStop_ov017_021d1c2c(zone->starflightState_27b4_.starflightStop_0_, (unsigned char)zone->starflightState_27b4_.unknown_2_);
        SetCameraTargetObjectIndex_020a2770(camera, GetProtagonistObjectIndex_020100a8(gameState));
        ClearFlags04((GameResources*)gameResources, 0x10044);
        SetFlags04((GameResources*)gameResources, 0x40000);
    }
}
