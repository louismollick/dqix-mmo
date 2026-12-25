#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" void* func_0205ec34(void);
extern "C" void* GetBGVRAMManager_0203b628(void);
extern "C" void* GetZone3D_02012fe4(void);

struct BGImage_02020fc4_3;
extern "C" void DrawBGImage_0203bcb8(struct BGImage_02020fc4_3* image, int x, int y);

struct Zone3D_0201bb78 { unsigned short currentZoneID_0_; };
extern "C" int HasVisitedZone_0201bb78(struct Zone3D_0201bb78* zone, unsigned int zoneId);

extern "C" void DrawMetatileAt_0202756c(void* subScreenDisplay, int positionX, int positionY, int metatileIndex,
        unsigned char destinationObjIndex, unsigned char priority, unsigned short palette, unsigned char rotScaleDataIndex, int scaleX, int scaleY);

extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void func_0202630c(void* arg0, int* arg1, int arg2);

extern "C" int abs(int arg0);
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, int c, int d);

extern int data_020fdc4c;

struct Struct_02025f28 {
    unsigned short zoneNumber_0_;
    unsigned char locationType_2_;
    char unknown_3_;
    int mapX_4_;
    int mapZ_8_;
};

struct Struct_ov026_021de6dc { int unknown_0_, unknown_4_, unknown_8_; };

struct Struct_02025f28_2 {
    char unknown_0_[0xc];
    unsigned char zoneType_c_0_ : 4;
    unsigned char unknown_c_4_ : 4;
};

// USA: DrawWorldMap_02025f28
extern "C" ARM void DrawWorldMap_02025f28(unsigned char* subScreenDisplay) {
#if defined(jpn)
    enum { Enum_02025f28_2713 = 0x9cd, Enum_02025f28_2716 = 0x9d0, Enum_02025f28_68 = 0x64, Enum_02025f28_72 = 0x68, Enum_02025f28_10100 = 0x27b4, Enum_02025f28_12 = 0x8 };
#else
    enum { Enum_02025f28_2713 = 0xa99, Enum_02025f28_2716 = 0xa9c, Enum_02025f28_68 = 0x44, Enum_02025f28_72 = 0x48, Enum_02025f28_10100 = 0x2774, Enum_02025f28_12 = 0xc };
#endif
    GameState* gameState = GameState::GetInstance();
    unsigned char* flagManager = (unsigned char*)func_0205ec34();
    GetBGVRAMManager_0203b628();
    void* zone = GetZone3D_02012fe4();
    unsigned short zoneId = *(unsigned short*)zone;
    GameObject* currentLeader;
    int i;
    int priorityOrIsShipShown;
    void* zoneRecord = *(void**)((char*)zone + 8);
    currentLeader = gameState->GetUnknownGameObject();
    gameState->GetProtagonist();
    struct Struct_ov026_021de6dc leaderPosition = *(struct Struct_ov026_021de6dc*)((char*)currentLeader + 0x44);

    if (*(unsigned char*)(subScreenDisplay + 0x55c) != 0) {
        *(unsigned char*)(subScreenDisplay + 0x55c) = 0;
        DrawBGImage_0203bcb8((struct BGImage_02020fc4_3*)(*(char**)(subScreenDisplay + 0x20) + 8), 0, 0);
    }

    priorityOrIsShipShown = 1;
    for (i = 0; i < *(unsigned char*)(subScreenDisplay + Enum_02025f28_2713); i++) {
        if (HasVisitedZone_0201bb78((struct Zone3D_0201bb78*)zone, (unsigned short)((*(struct Struct_02025f28**)(subScreenDisplay + Enum_02025f28_2716))[i].zoneNumber_0_ * 100)) == 0) continue;
        struct Struct_02025f28* location = &(*(struct Struct_02025f28**)(subScreenDisplay + Enum_02025f28_2716))[i];
        int locationMapX = location->mapX_4_;
        int locationMapZ = location->mapZ_8_;
        if ((*(struct Struct_02025f28**)(subScreenDisplay + Enum_02025f28_2716))[i].locationType_2_ == 1) {
            DrawMetatileAt_0202756c(subScreenDisplay, locationMapX + 0x7d000, locationMapZ + 0x5d000, 0x18,
                (i + 0x55) & 0xff, priorityOrIsShipShown, 0xff, 0xff, 0x1000, 0x1000);
        } else if ((*(struct Struct_02025f28**)(subScreenDisplay + Enum_02025f28_2716))[i].locationType_2_ == 2) {
            DrawMetatileAt_0202756c(subScreenDisplay, locationMapX + 0x7d000, locationMapZ + 0x5d000, 0x17,
                (i + 0x55) & 0xff, 0, 0xff, 0xff, 0x1000, 0x1000);
        }
    }

    i = 1;
    priorityOrIsShipShown = i;
    if (zoneId == 10000 || func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x2b) == 0) priorityOrIsShipShown = 0;
    int leaderMapPosition[3];
    if (zoneId == 10000 || zoneId == 10100) {
        leaderMapPosition[0] = leaderPosition.unknown_0_ + 0x80000;
        leaderMapPosition[2] = leaderPosition.unknown_8_ + 0x60000;
    } else if (((struct Struct_02025f28_2*)zoneRecord)->zoneType_c_0_ == 0) {
        leaderMapPosition[0] = fix32_Divide((fix32_t)(leaderPosition.unknown_0_ + *(int*)((char*)zone + Enum_02025f28_68)), (fix32_t)(0x6000)) + 0x80000;
        leaderMapPosition[2] = fix32_Divide((fix32_t)(leaderPosition.unknown_8_ + *(int*)((char*)zone + Enum_02025f28_72)), (fix32_t)(0x6000)) + 0x60000;
    } else if (*(int*)((char*)zone + Enum_02025f28_68) != 0 && *(int*)((char*)zone + Enum_02025f28_72) != 0) {
        leaderMapPosition[0] = *(int*)((char*)zone + Enum_02025f28_68) + 0x80000;
        leaderMapPosition[2] = *(int*)((char*)zone + Enum_02025f28_72) + 0x60000;
    } else {
        i = 0;
    }

    if (priorityOrIsShipShown) {
        struct Struct_ov026_021de6dc shipMapPosition = *(struct Struct_ov026_021de6dc*)((char*)zone + Enum_02025f28_10100);
        shipMapPosition.unknown_0_ += 0x80000;
        shipMapPosition.unknown_8_ += 0x60000;
        func_0202630c(subScreenDisplay, (int*)&shipMapPosition, 0x7000);
        shipMapPosition.unknown_0_ -= 0x4000;
        shipMapPosition.unknown_8_ -= 0x4000;
        DrawMetatileAt_0202756c(subScreenDisplay, shipMapPosition.unknown_0_, shipMapPosition.unknown_8_, 0x19, 0x54, 0, 0xff, 0xff, 0x1000, 0x1000);
    }

    int timerOrBlendWeight = (*(unsigned int*)((char*)&data_020fdc4c + Enum_02025f28_12) + gameState->GetEffectiveDeltaTime()) % 0x560u;
    *(unsigned int*)((char*)&data_020fdc4c + Enum_02025f28_12) = timerOrBlendWeight;
    timerOrBlendWeight = abs((timerOrBlendWeight - 0x2b0) / 0x2b) * 0x4b / 100 + 5;
    if (timerOrBlendWeight > 0x10) timerOrBlendWeight = 0x10;
    int remainingBlendWeight = 0x10 - timerOrBlendWeight;
    ColorEffect_ConfigureAlphaBlend((unsigned int*)0x04001050, 0, 3, timerOrBlendWeight, remainingBlendWeight);

    func_0202630c(subScreenDisplay, leaderMapPosition, 0x5000);
    leaderMapPosition[0] -= 0x4000;
    leaderMapPosition[2] -= 0x4000;

    if (i) {
        short leaderObjectIndex = currentLeader->obj3D_.unknown_4_;
        unsigned char destinationObjIndex = (unsigned char)(leaderObjectIndex + 0x44);
        unsigned short palette = (unsigned short)(leaderObjectIndex + 4);
        DrawMetatileAt_0202756c(subScreenDisplay, leaderMapPosition[0], leaderMapPosition[2], 5, destinationObjIndex, 0, palette, 0xff, 0x1000, 0x1000);
    }
}
