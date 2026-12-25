#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif
#if defined(jpn)
#define func_020e0f74 func_020e2b6c
#endif

#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;
struct NoticeQueue_0202343c;
struct NoticeQueue_0202343c_2;
struct Struct_0202343c_3;
struct Struct_0202343c_4;

extern "C" void *func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8 *arg0, unsigned int arg1);
extern "C" int *GetNoticeQueue_020936f8();
extern "C" int func_0209497c(NoticeQueue_0202343c *arg0, int arg1);
extern "C" int func_020949bc(NoticeQueue_0202343c_2 *arg0, int arg1);
extern "C" void MoveQueuedNoticesToHeld_02093a58(char *noticeQueueBytes);
extern "C" void MoveHeldNoticesToQueue_02093a98(char *noticeQueueBytes);
extern "C" int DrawTreasureMapInfo_020e0a78(void *display);
extern "C" void func_020e0f74(void *arg0);
extern "C" void UpdatePartyMemberPanels_02026f34(void *display);
extern "C" void DrawMapDisplay_020235c8(Struct_0202343c_3 *subScreenDisplay);
extern "C" void func_02027438(Struct_0202343c_4 *arg0);

struct SubScreenDisplay_0202343c_5 {
    unsigned char unknown_0_[IS_JPN ? 0x6b8 : 0x764];
    unsigned char isTreasureMapInfoVisible_764_;
    unsigned char unknown_765_[0x778 - 0x765];
    unsigned char isTreasureMapInfoRedrawPending_778_;
    unsigned char unknown_779_[0x9c2 - 0x779];
    signed char step_9c2_;
    unsigned char isLoading_9c3_;
    unsigned char isSubScreenFadeInPending_9c4_;
    unsigned char unknown_9c5_;
    unsigned char isSubScreenFadeInHeld_9c6_;
    unsigned char unknown_9c7_;
    unsigned char subScreenFadeInDelay_9c8_;
};

// USA: DrawSubScreenDisplay_0202343c
extern "C" ARM void DrawSubScreenDisplay_0202343c(void *display) {
    SubScreenDisplay_0202343c_5 *subScreenDisplay = static_cast<SubScreenDisplay_0202343c_5 *>(display);
    if (func_02046708(static_cast<GlobalFlags_02012de8 *>(func_020d6c00()), 0x41)) return;

    GameResources *gameResources = GetGameResources();
    int *noticeQueue                = GetNoticeQueue_020936f8();
    if (subScreenDisplay->isLoading_9c3_ || subScreenDisplay->step_9c2_ <= 0) {
        if (func_0209497c(reinterpret_cast<NoticeQueue_0202343c *>(noticeQueue), 4)) {
            MoveQueuedNoticesToHeld_02093a58(reinterpret_cast<char *>(noticeQueue));
        }
        return;
    }
    if (func_020949bc(reinterpret_cast<NoticeQueue_0202343c_2 *>(noticeQueue), 4)) {
        MoveHeldNoticesToQueue_02093a98(reinterpret_cast<char *>(noticeQueue));
    }
    if (subScreenDisplay->isTreasureMapInfoVisible_764_) {
        if (subScreenDisplay->isTreasureMapInfoRedrawPending_778_) {
            DrawTreasureMapInfo_020e0a78(display);
            subScreenDisplay->isTreasureMapInfoRedrawPending_778_ = 0;
        }
        func_020e0f74(display);
    } else {
        UpdatePartyMemberPanels_02026f34(display);
        DrawMapDisplay_020235c8(static_cast<Struct_0202343c_3 *>(display));
    }
    if (func_0209497c(reinterpret_cast<NoticeQueue_0202343c *>(noticeQueue), 4)) {
        subScreenDisplay->isSubScreenFadeInHeld_9c6_          = 0;
        subScreenDisplay->unknown_9c7_          = 0;
        subScreenDisplay->isSubScreenFadeInPending_9c4_ = 1;
        subScreenDisplay->subScreenFadeInDelay_9c8_   = 0;
    }
    if (IsBrightnessWithinValidRange((GameResources*)gameResources, false) && IsBrightnessOutsideValidRange((GameResources*)gameResources, true)) {
        if (subScreenDisplay->isSubScreenFadeInHeld_9c6_ || subScreenDisplay->unknown_9c7_) return;
        if (!subScreenDisplay->isSubScreenFadeInPending_9c4_) return;
        if (subScreenDisplay->subScreenFadeInDelay_9c8_) {
            subScreenDisplay->subScreenFadeInDelay_9c8_--;
            return;
        }
        func_02027438(static_cast<Struct_0202343c_4 *>(display));
        SetSubBrightness(gameResources, 0, 25);
        subScreenDisplay->isSubScreenFadeInPending_9c4_ = 0;
    } else {
        if (IsBrightnessZero((GameResources*)gameResources, true)) subScreenDisplay->isSubScreenFadeInPending_9c4_ = 0;
    }
}
