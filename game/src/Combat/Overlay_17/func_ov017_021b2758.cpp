#include <globaldefs.h>
#include "Graphics/LightingManager.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"

#if defined(jpn)
enum { Enum_ov017_021b2758_261 = 0x125, Enum_ov017_021b2758_268 = 0x12c };
#else
enum { Enum_ov017_021b2758_261 = 0x105, Enum_ov017_021b2758_268 = 0x10c };
#endif

extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void QueueAllPartyMemberModelLoads_ov017_0218f758(void* gameResources);

struct Menu_ov011_021849bc;
extern "C" int TestMenuFieldUnloadFlags_ov011_021849bc(struct Menu_ov011_021849bc* menu, int flags);

struct Struct_ov017_021a3ef0_12;
extern "C" void func_ov017_021b2200(struct Struct_ov017_021a3ef0_12* arg0);

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void QueueZoneReload_ov017_0219bd1c(int, int, int, int);

struct Struct_ov017_021d83f0_8 { unsigned int unknown_0_; int pCurrentMenu_4_; };
extern Struct_ov017_021d83f0_8 data_ov017_021d83f0;

struct Struct_ov017_021b2758 { unsigned char unknown_0_[0x90]; int lightingIndexOverride_90_; unsigned char unknown_94_[4]; int timeOfDayIndex_98_; };

union Struct_ov017_021b2758_2 {
    unsigned int allFlags_0_;
    struct {
        unsigned int unknown_0_0_ : 1;
        unsigned int unknown_0_1_ : 1;
        unsigned int unknown_0_2_ : 1;
        unsigned int : 2;
        unsigned int unknown_0_5_ : 1;
        unsigned int : 26;
    } flagBits_0_;
};

struct Struct_ov017_021b2758_3 {
    unsigned char unknown_0_[0x38];
    Struct_ov017_021b2758_2 flags_38_;
    unsigned char unknown_3c_[2];
    unsigned char isCameraFlagKept_3e_;
    unsigned char unknown_3f_[1];
    int savedFlags_40_;
    int pCamera_44_;
    unsigned char isGuestZoneReload_48_;
};

// USA: CloseMenuAndRestoreField_ov017_021b2758
extern "C" ARM int CloseMenuAndRestoreField_ov017_021b2758(Struct_ov017_021b2758_3* menuTask) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    SetCamera_020100c4(gameState, menuTask->pCamera_44_);

    if (data_ov017_021d83f0.pCurrentMenu_4_ != 0) {
        if (TestMenuFieldUnloadFlags_ov011_021849bc((struct Menu_ov011_021849bc*)data_ov017_021d83f0.pCurrentMenu_4_, 1)) menuTask->flags_38_.flagBits_0_.unknown_0_0_ = 1;
        if (TestMenuFieldUnloadFlags_ov011_021849bc((struct Menu_ov011_021849bc*)data_ov017_021d83f0.pCurrentMenu_4_, 2)) menuTask->flags_38_.allFlags_0_ |= 2;
        if (TestMenuFieldUnloadFlags_ov011_021849bc((struct Menu_ov011_021849bc*)data_ov017_021d83f0.pCurrentMenu_4_, 4)) menuTask->flags_38_.allFlags_0_ |= 4;
        func_ov017_021b2200((struct Struct_ov017_021a3ef0_12*)menuTask);
        LoadFileTables_020a0c0c();
    }

    ClearFlags00(gameResources, 0x10);
    if (menuTask->flags_38_.flagBits_0_.unknown_0_0_) {
        GetZone3D_02012fe4();
        ClearFlags00(gameResources, 4);
        QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
        menuTask->flags_38_.allFlags_0_ &= ~2;
        void* zoneEntry = GetZoneEntry_0200fd0c(gameState);
        if (menuTask->isGuestZoneReload_48_ != 0) ((char*)zoneEntry)[0x67] = 1;
        return 5;
    }
    if (menuTask->flags_38_.flagBits_0_.unknown_0_1_) return 6;
    if (menuTask->flags_38_.flagBits_0_.unknown_0_2_) return 7;

    gameState->GetUnknownGameObject();
    int camera = GetFollowCamera_020100f8((char*)gameState);
    unsigned char* zone = (unsigned char*)GetZone3D_02012fe4();
    if (camera != 0) {
        ClearCameraFlags_020a28b0((unsigned char*)camera, 2);
        if (menuTask->isCameraFlagKept_3e_ != 0) {
            SetCameraFlags_020a28a0((unsigned char*)camera, 2);
        }
        EnableCameraTurning_020a27ac((void*)camera);
    }
    if (zone != 0) {
        zone[Enum_ov017_021b2758_261] &= ~1;
    }

    if (!menuTask->flags_38_.flagBits_0_.unknown_0_5_) {
        ClearFlags04(gameResources, 0x609fe);
        SetFlags04(gameResources, menuTask->savedFlags_40_);
    }

    Struct_ov017_021b2758* lightingManager = (Struct_ov017_021b2758*)LightingManager::GetInstance();
    int lightingIndexOverride = lightingManager->lightingIndexOverride_90_;
    int lightingIndex = lightingManager->timeOfDayIndex_98_;
    unsigned char* lightingInfo = zone + Enum_ov017_021b2758_268;
    if (lightingIndexOverride != 0) lightingIndex = lightingIndexOverride;
    unsigned short clearColor;
    if (*(int*)(lightingInfo + 0x304) == 1) {
        clearColor = *(unsigned short*)(lightingInfo + lightingIndex * 2 + 0x8c);
    } else {
        clearColor = *(unsigned short*)(lightingInfo + lightingIndex * 2 + 0x126);
    }
    Set3DClearColorAndDepth_020c5588(clearColor, 0x10, 0x7fff, 0, 0);
    QueueAllPartyMemberModelLoads_ov017_0218f758(gameResources);
    return 4;
}
