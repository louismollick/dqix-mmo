#if defined(jpn)
#define R(j,u) (j)
#define data_ov015_02193d14 data_ov015_02194844
#define data_ov015_02193d2c data_ov015_0219485c
#define data_ov015_02193d38 data_ov015_02194868
#define data_ov027_021dd8e0 data_ov027_021de1a0
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov003_02158e94_2;
extern "C" int func_ov003_0215c300(struct Struct_ov003_02158e94_2* arg0, int arg1);
extern "C" void UpdateChurchFontLoad_ov003_02159464(void* church);
extern "C" void func_ov003_0215c510(void* arg0);

struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0 {
    unsigned char unknown_0_[0xc5];
    unsigned char unknown_c5_;
};
extern "C" struct TextWindow_0205d0e0* GetCursorTextWindow_0205d8c4(struct TextWindowManager_0205d81c* windowManager);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" int UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);

extern "C" void UpdateChurchMenuLoad_ov003_021594c4(void* church);
extern "C" void UpdateChurchGreeting_ov003_02159b20(void* church);
extern "C" void UpdateChurchServiceSelection_ov003_02159c04(void* church);
extern "C" void UpdateChurchConfession_ov003_02159d0c(void* church, int tickCount);
extern "C" void UpdateChurchDivination_ov003_0215a5b4(void* church);
extern "C" void UpdateChurchMemberService_ov003_0215a740(void* church, int unused, int firstStringIndex);
extern "C" void UpdateChurchFarewell_ov003_0215af00(void* church);
extern "C" void UpdateChurchPowerOffMessage_ov003_0215b1dc(void* church, int tickCount);
extern "C" void UpdateChurchBlessing_ov003_0215af9c(void* church);
extern "C" void func_ov003_0215b0e8(void* arg0);
extern "C" void RefreshChurchWindows_ov003_0215c0ec(void* church);

struct Struct_ov003_02158e94 {
    unsigned char unknown_0_[0xf4];
    unsigned char windowManager_f4_[0x4];
    unsigned char touchCursor_f8_[0x478];
    struct YesNoWindow_020e28dc* pYesNoWindow_570_;
    int ticks_574_;
    unsigned char unknown_578_[0xa];
    unsigned char cursorChange_582_;
    unsigned char unknown_583_[0x4];
    unsigned char visitType_587_;
    signed char state_588_;
    unsigned char unknown_589_[0x16];
    unsigned char flags_59f_;
};

// USA: UpdateChurch_ov003_02158e94
extern "C" ARM int UpdateChurch_ov003_02158e94(struct Struct_ov003_02158e94* church, int tickCount) {
    if (church->state_588_ == 11) {
        return 1;
    }

    church->ticks_574_ = tickCount;

    if (func_ov003_0215c300((struct Struct_ov003_02158e94_2*)church, tickCount) != 0) {
        return 0;
    }

    UpdateChurchFontLoad_ov003_02159464(church);

    if ((church->flags_59f_ & 8) && !(church->flags_59f_ & 0x10)) {
        func_ov003_0215c510(church);
        return 0;
    }

    if (church->pYesNoWindow_570_ != 0 && !IsYesNoWindowOpen_020e28dc(church->pYesNoWindow_570_) && church->state_588_ != 0 && church->visitType_587_ == 0) {
        struct TextWindow_0205d0e0* cursorWindow = GetCursorTextWindow_0205d8c4((struct TextWindowManager_0205d81c*)church->windowManager_f4_);
        if (cursorWindow != 0 && IsTextWindowReady_0204c7cc((unsigned char*)cursorWindow) != 0 && (cursorWindow->unknown_c5_ & 2) == 0) {
            SetMenuCursorTouchedIndex_0205bc24(church->touchCursor_f8_, -1);
        }
        church->cursorChange_582_ = UpdateTextWindowManager_0205d0e0(church->windowManager_f4_, tickCount);
    }

    switch (church->state_588_) {
    case 0:
        UpdateChurchMenuLoad_ov003_021594c4(church);
        break;
    case 1:
        UpdateChurchGreeting_ov003_02159b20(church);
        break;
    case 2:
        UpdateChurchServiceSelection_ov003_02159c04(church);
        break;
    case 3:
        UpdateChurchConfession_ov003_02159d0c(church, tickCount);
        break;
    case 4:
        UpdateChurchDivination_ov003_0215a5b4(church);
        break;
    case 5:
        UpdateChurchMemberService_ov003_0215a740(church, tickCount, 0x406);
        break;
    case 6:
        UpdateChurchMemberService_ov003_0215a740(church, tickCount, 0x410);
        break;
    case 7:
        UpdateChurchMemberService_ov003_0215a740(church, tickCount, 0x41a);
        break;
    case 8:
        UpdateChurchFarewell_ov003_0215af00(church);
        break;
    case 9:
        UpdateChurchPowerOffMessage_ov003_0215b1dc(church, tickCount);
        break;
    case 10:
        UpdateChurchBlessing_ov003_0215af9c(church);
        break;
    case 12:
        func_ov003_0215b0e8(church);
        break;
    }

    RefreshChurchWindows_ov003_0215c0ec(church);
    return 0;
}
