#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

struct ZoneFeatures_0201e830;

struct Struct_ov004_021589e8 {
    unsigned int year_0_0_ : 12;
    unsigned int month_1_4_ : 4;
    unsigned int day_2_0_ : 5;
    unsigned int hour_2_5_ : 5;
    unsigned int minute_3_2_ : 6;
};

struct Struct_ov004_0216ea74_4 {
    unsigned int savedFlags00_0_;
    unsigned int savedFlags04_4_;
    unsigned int savedFlags08_8_;
    unsigned short savedClearColor_c_;
    unsigned char questCodeText_e_[0x20];
    unsigned char uploadState_2e_[6];
    signed char userInfoStatus_34_;
    Struct_ov004_021589e8 openDateTime_38_;
    unsigned char columnHeights_3c_[0xc];
    unsigned int placedObjectCount_48_;
};

struct Struct_ov004_02171048 { char unknown_0_[4]; struct Struct_ov004_0216ea74_4* pScreen_4_; };
extern Struct_ov004_02171048 data_ov004_02171048;

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsDateTimeBefore_ov017_021b2090(Struct_ov004_021589e8 dateTime, Struct_ov004_021589e8 otherDateTime);
extern "C" int GetZoneClearColor_0201e830(struct ZoneFeatures_0201e830* zoneFeatures);
extern "C" void Set3DClearColorAndDepth_020c5588(int, int, int, int, int);
extern "C" void func_020c54a4(int, unsigned int, unsigned int, unsigned short);
extern "C" int GetCurrentDate_020cf0fc(int);
extern "C" int GetCurrentTime_020cf1a8(int);

struct Struct_ov004_0216ea74 {
    unsigned char unknown_0_[4];
    SafeAllocator allocator_4_;
};

static inline ZoneFeatures_0201e830* inline_ov004_0216ea74(Zone3D* arg0) {
    return (ZoneFeatures_0201e830*)&arg0->substruct_6c_;
}

struct Struct_ov004_0216ea74_2 {
    unsigned char unknown_0_[0x44];
    Struct_ov004_021589e8 nextUploadDateTime_44_;
    unsigned char unknown_48_[8];
    unsigned int uploadFlags_50_;
};

struct Struct_ov004_0216ea74_3 {
#if defined(jpn)
    unsigned char unknown_0_[0x6120];
#else
    unsigned char unknown1_0_[0x6380];
#endif
    Struct_ov004_0216ea74_2 wifiSaveBlock_6380_;
};

// USA: OpenAdventureLogUploadScreen_ov004_0216ea74
extern "C" ARM int OpenAdventureLogUploadScreen_ov004_0216ea74(SafeAllocator* menu) {
    GameState* gameState = GameState::GetInstance();
    data_ov004_02171048.pScreen_4_ = 0;
    Struct_ov004_0216ea74* heap = (Struct_ov004_0216ea74*)func_ov011_021845f8(menu, 0);
    if (!heap) return 0;
    SafeAllocator* allocator = &heap->allocator_4_;
    struct Struct_ov004_0216ea74_4* screen = (struct Struct_ov004_0216ea74_4*)allocator->Allocate(sizeof(Struct_ov004_0216ea74_4));
    data_ov004_02171048.pScreen_4_ = screen;
    if (!screen) return 0;

    screen->savedFlags00_0_ = 0;
    screen->savedFlags04_4_ = 0;
    screen->savedFlags08_8_ = 0;
    screen->savedClearColor_c_ = 0x3def;
    memset(screen->questCodeText_e_, 0, 0x20);
    screen->uploadState_2e_[0] = 0;
    screen->uploadState_2e_[1] = 0;
    screen->uploadState_2e_[2] = 0;
    screen->uploadState_2e_[3] = 0;
    screen->uploadState_2e_[4] = 0;
    screen->uploadState_2e_[5] = 0;
    screen->userInfoStatus_34_ = -1;
    memset(screen->columnHeights_3c_, 0, 0xc);
    screen->placedObjectCount_48_ = 0;

    Zone3D* zone3D = (Zone3D*)GetZone3D_02012fe4();
    if (!zone3D) return 0;
    ZoneFeatures_0201e830* zoneFeatures = inline_ov004_0216ea74(zone3D);
    if (!zoneFeatures) return 0;
    data_ov004_02171048.pScreen_4_->savedClearColor_c_ = GetZoneClearColor_0201e830(zoneFeatures);

    GameResources* gameResources = GetGameResources();
    data_ov004_02171048.pScreen_4_->savedFlags00_0_ = GetFlags00(gameResources);
    data_ov004_02171048.pScreen_4_->savedFlags04_4_ = GetFlags04(gameResources);
    data_ov004_02171048.pScreen_4_->savedFlags08_8_ = GetFlags08(gameResources);
    SetFlags00(gameResources, 4);
    SetFlags04(gameResources, 0x8de);

    Set3DClearColorAndDepth_020c5588(0, 0x1f, 0x7fff, 0, 0);
    func_020c54a4(0, 0, 0, 0);

    int date[4];
    int time[3];
    GetCurrentDate_020cf0fc((int)date);
    GetCurrentTime_020cf1a8((int)time);

    data_ov004_02171048.pScreen_4_->openDateTime_38_.year_0_0_ = date[0] + 0x7d0;
    data_ov004_02171048.pScreen_4_->openDateTime_38_.month_1_4_ = date[1];
    data_ov004_02171048.pScreen_4_->openDateTime_38_.day_2_0_ = date[2];
    data_ov004_02171048.pScreen_4_->openDateTime_38_.hour_2_5_ = time[0];
    data_ov004_02171048.pScreen_4_->openDateTime_38_.minute_3_2_ = time[1];

    Struct_ov004_0216ea74_2* wifiSaveBlock = &((Struct_ov004_0216ea74_3*)gameState)->wifiSaveBlock_6380_;
    if (wifiSaveBlock->uploadFlags_50_ & 1) {
        if (IsDateTimeBefore_ov017_021b2090(wifiSaveBlock->nextUploadDateTime_44_, data_ov004_02171048.pScreen_4_->openDateTime_38_) != 0) {
            data_ov004_02171048.pScreen_4_->uploadState_2e_[2] = 1;
        }
    }
    return 0;
}
