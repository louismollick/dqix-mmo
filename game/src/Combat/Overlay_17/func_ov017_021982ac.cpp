#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021982ac_108 = 0x8c };
#else
enum { Enum_ov017_021982ac_108 = 0x6c };
#endif
#include "GameState/GameState.h"

struct Struct_020a2908;
struct Struct_020a28e0;

extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char* zoneFeatures, unsigned int type);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" int IsFollowCameraRecentering_020a2cc4(unsigned char* camera);
extern "C" void SetFollowCameraRecentering_020a2cd8(unsigned char* camera, int isRecentering);
extern "C" void func_020a2908(unsigned char* arg0, struct Struct_020a2908* arg1);
extern "C" void func_020a296c(unsigned char* arg0, struct Struct_020a2908* arg1);
extern "C" void DisableZoneCameraTurning_020a28d0(unsigned char* camera);
extern "C" void EnableZoneCameraTurning_020a28c4(unsigned char* camera);
extern "C" void func_020a28e0(struct Struct_020a28e0* arg0);
extern "C" void func_020a298c(unsigned char* arg0);

extern "C" void* GetZone3D_02012fe4(void);

struct Struct_ov017_021982ac_2 {
    char unknown_0_[0x2c];
    unsigned char cameraMode_2c_0_ : 7;
    unsigned char isTurningAllowed_2c_7_ : 1;
    char unknown_2d_[3];
    unsigned char cameraView_30_[0x2c];
    unsigned char unknown_5c_[0x14];
    struct Struct_ov017_021982ac_2* pNext_70_;
};

struct Struct_ov017_021982ac {
    unsigned int unknown_0_[3];
};

extern "C" int IsInsideZoneFeature_02094b9c(struct Struct_ov017_021982ac_2* feature, struct Struct_ov017_021982ac* position);
extern "C" void func_020a28dc(void* arg0, int arg1, void* arg2, void* arg3);

// USA: ApplyZoneCameraFeature_ov017_021982ac
extern "C" ARM void ApplyZoneCameraFeature_ov017_021982ac(void) {
    GameState* gameState = GameState::GetInstance();
    void* zone = GetZone3D_02012fe4();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    struct Struct_ov017_021982ac leaderPosition = *(struct Struct_ov017_021982ac*)((char*)currentLeader + 0x44);
    struct Struct_ov017_021982ac_2* cameraFeature;
    unsigned char* camera;
    int isViewOverridden;

    cameraFeature = (struct Struct_ov017_021982ac_2*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)zone + Enum_ov017_021982ac_108, 4);
    camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
    if (camera == 0) {
        return;
    }

    isViewOverridden = 0;
    while (cameraFeature != 0) {
        if (IsInsideZoneFeature_02094b9c(cameraFeature, &leaderPosition)) {
            int cameraMode = cameraFeature->cameraMode_2c_0_;
            if (cameraMode == 4) {
                if (IsFollowCameraRecentering_020a2cc4(camera)) {
                    SetFollowCameraRecentering_020a2cd8(camera, 0);
                }
                func_020a2908(camera, (struct Struct_020a2908*)cameraFeature->cameraView_30_);
                isViewOverridden = 1;
            } else if (cameraMode == 5) {
                func_020a296c(camera, (struct Struct_020a2908*)cameraFeature->cameraView_30_);
                isViewOverridden = 1;
            } else {
                func_020a28dc(camera, cameraMode, cameraFeature->cameraView_30_, cameraFeature->unknown_5c_);
            }
            if (!cameraFeature->isTurningAllowed_2c_7_) {
                DisableZoneCameraTurning_020a28d0(camera);
            }
            break;
        }
        cameraFeature = cameraFeature->pNext_70_;
    }

    if (cameraFeature == 0) {
        EnableZoneCameraTurning_020a28c4(camera);
        func_020a28e0((struct Struct_020a28e0*)camera);
    }
    if (!isViewOverridden) {
        func_020a298c(camera);
    }
}
