#pragma once

#include "Util/ElementIndexTable.h"
#include "World/Object3D.h"
#include "World/ZoneResourceInitialization.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Struct_02013018;
struct Struct_020130b0;
struct Struct_020130e0;
struct Struct_020177d4_3;

extern "C" void func_02013018(Struct_02013018 *arg0);
extern "C" void func_020130b0(Struct_020130b0 *arg0, Struct_020130b0 *arg1);
extern "C" void func_020130e0(Struct_020130e0 *arg0, Struct_020130e0 *arg1);
extern "C" int func_0201f1b0(Struct_020177d4_3 *arg0, int arg1);
extern "C" void func_0201310c(void *arg0);
extern "C" int IsBattleSceneRunning_ov017_021b8b54(void *battleManager);

struct Struct_020177d4_4 {
    short unknown_0_;
    short unknown_2_;
    short unknown_4_;
    unsigned short unknown_6_;
    Vector3i unknown_8_;
    char unknown_14_[0xc];
};

struct Struct_02015554 {
    unsigned short id_0_;
    unsigned short flags_2_;
    signed char alpha_4_0_ : 7;
    unsigned char unknown_4_7_ : 1;
    unsigned char unknown_5_[3];
    Vector3i position_8_;
    char unknown_14_[0xc];
    Struct_020177d4_4 *pPlacement_20_;
    Struct_02012ff0 *pResource_24_;
    Struct_02015554 *pParent_28_;
    Struct_02015554 *unknown_2c_;
    Struct_02015554 *unknown_30_;
    union {
        short targetRotation_34_;
        unsigned short unknown1_34_;
    };
    union {
        short rotationSpeed_36_;
        unsigned short unknown1_36_;
    };
    short currentRotation_38_;
    union {
        unsigned short unknown_3a_;
        short slideSpeed_3a_;
    };
    Vector3i slideTarget_3c_;
    Vector3i slideDirection_48_;
    Object3D *pObject3D_54_;
    char unknown_58_[0x18];
};

struct Struct_020177d4_2 {
    Struct_02014a24_2 unknown_0_;
    Struct_02015554 *unknown_44_;
    Vector3i unknown_48_;
};

extern "C" void *func_ov017_021b8478(void *arg0);
