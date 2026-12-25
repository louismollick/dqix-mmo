#include <globaldefs.h>
#include "Input/Input.h"

extern "C" char *GetMessageWindow_020421a0(void);
extern "C" char *GetZone3D_02012fe4(void);
extern "C" void OpenGuestMenu_ov003_0216fc58(void *guestList, int isInRoyalSuite, int entryIndex);
extern "C" void func_ov003_0216ff90(void *arg0);
extern "C" void func_ov003_0216fe74(void *arg0, int arg1, int arg2, int arg3);
extern "C" void func_ov003_02170960(void *arg0, int arg1, void *arg2);
#if defined(jpn)
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2 *, int, char *);
extern "C" void func_ov003_021701e4(void *arg0, int arg1);
#define REGION_NOTIFY(self, a, item) func_ov003_021701e4(self, a)
#else
#define REGION_NOTIFY(self, a, item) func_ov003_02170960(self, a, item)
#endif
extern "C" void func_ov003_02170898(void *arg0);
extern "C" void func_ov003_02170688(void *arg0);
extern "C" void func_02098630(void *arg0, void *arg1, int arg2, int arg3);
extern "C" int GetMessageChoice_020457e0(void *window);

struct Struct_ov003_0216efdc_2;
struct Struct_ov003_0216f474;
struct SoundEffectManager_02108760;
struct Struct_02098970;
struct Struct_02098970_2;
struct Struct_02098e70;
struct Struct_02098eac;
extern "C" Struct_ov003_0216f474 *func_ov003_0216f414(Struct_ov003_0216efdc_2 *arg0, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int func_02098970(Struct_02098970 *arg0, Struct_02098970_2 *arg1);
extern "C" void func_ov003_0216fb6c(char *arg0);
extern "C" int func_02098e70(Struct_02098e70 *arg0);
extern "C" int func_02098eac(Struct_02098eac *arg0);

extern int gSoundEffectManager_02108760;

struct Struct_ov003_0216f474 {
    unsigned char unknown_0_[0x16];
    unsigned char flags_16_;
};

struct Struct_ov003_0216f474_2 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
    char unknown_99c_[4];
    int messageState_9a0_;
};

struct Struct_ov003_0216f474_3 {
    char unknown_0_[0xc];
    unsigned int unknown_c_0_ : 4;
    unsigned int suiteNumber_c_4_ : 4;
    unsigned int unknown_d_0_ : 22;
    unsigned int isDrawnFromAppearance_f_6_ : 1;
    unsigned int unknown_f_7_ : 1;
    char unknown_10_[0xe8 - 0x10];
};

struct Struct_ov003_0216f474_4 {
    unsigned char page_0_;
    unsigned char state_1_;
    signed char step_2_;
    char unknown_3_;
    char unknown_4_[2];
    signed char cursorRow_6_;
    signed char touchedRow_7_;
    signed char menuCursorIndex_8_;
    signed char touchedMenuIndex_9_;
    signed char isRemovalConfirmed_a_;
    char unknown_b_;
    short touchedGroupId_c_;
    short pressedGroupId_e_;
    char unknown_10_[0x20 - 0x10];
    unsigned short flags_20_;
    char unknown_22_[0xd4 - 0x22];
    Struct_ov003_0216efdc_2 *pLayout_d4_;
    char unknown_d8_[0xf4 - 0xd8];
    Struct_ov003_0216f474_3 *pGuests_f4_[30];
    int hasMovedGuest_16c_;
};

#if defined(jpn)
enum { Enum_ov003_0216f474_2112 = 0x860 };
#else
enum { Enum_ov003_0216f474_2112 = 0x840 };
#endif

// USA: UpdateGuestMenu_ov003_0216f474
extern "C" ARM void UpdateGuestMenu_ov003_0216f474(Struct_ov003_0216f474_4 *guestList) {
    char *zone;
    Struct_ov003_0216f474_2 *messageWindow;
    messageWindow    = (Struct_ov003_0216f474_2 *) GetMessageWindow_020421a0();
    zone      = GetZone3D_02012fe4();
    int step = guestList->step_2_;
    if (step == 0) {
        if (guestList->pLayout_d4_ != 0) {
            Struct_ov003_0216f474 *layoutGroup = func_ov003_0216f414(guestList->pLayout_d4_, 0x19);
            if (layoutGroup != 0) {
                layoutGroup->flags_16_ &= ~2;
            }
            layoutGroup = func_ov003_0216f414(guestList->pLayout_d4_, 0x1a);
            if (layoutGroup != 0) {
                layoutGroup->flags_16_ |= 2;
            }
        }
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
        Struct_ov003_0216f474_3 *menuGuest = guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_];
        if (menuGuest->suiteNumber_c_4_ == 9 || menuGuest->suiteNumber_c_4_ == 0xa) {
            OpenGuestMenu_ov003_0216fc58(guestList, 1, 0);
        } else {
            OpenGuestMenu_ov003_0216fc58(guestList, 0, 0);
        }
        guestList->step_2_ = 1;
    } else if (step == 1) {
        Struct_ov003_0216f474_3 *cursorGuest = guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_];
        if (g_keyManager.TestKeysPressed(0x80) != 0) {
            guestList->menuCursorIndex_8_ = guestList->menuCursorIndex_8_ + 1;
            if (guestList->menuCursorIndex_8_ > 2) {
                guestList->menuCursorIndex_8_ = 0;
            }
            guestList->touchedMenuIndex_9_ = -1;
        } else if (g_keyManager.TestKeysPressed(0x40) != 0) {
            guestList->menuCursorIndex_8_ = guestList->menuCursorIndex_8_ - 1;
            if (guestList->menuCursorIndex_8_ < 0) {
                guestList->menuCursorIndex_8_ = 2;
            }
            guestList->touchedMenuIndex_9_ = -1;
        }
        int pressedMenuIndex = -2;
        if (guestList->pressedGroupId_e_ <= 0x18) {
            if (guestList->pressedGroupId_e_ >= 0x16) {
                pressedMenuIndex = guestList->pressedGroupId_e_ - 0x16;
            }
        }
        if (g_keyManager.TestKeysPressed(2) != 0) {
            guestList->touchedRow_7_ = -1;
            func_ov003_0216ff90(guestList);
            guestList->state_1_  = 2;
            guestList->step_2_ = 0;
        } else {
            if (g_keyManager.TestKeysPressed(0x401) != 0 || pressedMenuIndex == guestList->touchedMenuIndex_9_) {
                switch (guestList->menuCursorIndex_8_) {
                    case 0:
                        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                        func_ov003_0216ff90(guestList);
                        guestList->step_2_ = 2;
                        break;
                    case 1:
                        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                        func_ov003_0216ff90(guestList);
                        guestList->step_2_ = 3;
                        break;
                    case 2:
                        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                        func_ov003_0216ff90(guestList);
                        guestList->touchedRow_7_  = -1;
                        guestList->state_1_  = 2;
                        guestList->step_2_ = 0;
                        break;
                }
            }
        }
        if (guestList->touchedGroupId_c_ <= 0x18 && guestList->touchedGroupId_c_ >= 0x16) {
            guestList->menuCursorIndex_8_ = guestList->touchedGroupId_c_ - 0x16;
            if (guestList->touchedMenuIndex_9_ != guestList->menuCursorIndex_8_) {
                guestList->touchedMenuIndex_9_ = guestList->menuCursorIndex_8_;
            }
        }
        if (cursorGuest->suiteNumber_c_4_ == 9 || cursorGuest->suiteNumber_c_4_ == 0xa) {
            func_ov003_0216fe74(guestList, 1, guestList->menuCursorIndex_8_, guestList->touchedMenuIndex_9_);
        } else {
            func_ov003_0216fe74(guestList, 0, guestList->menuCursorIndex_8_, guestList->touchedMenuIndex_9_);
        }
    } else if (step == 2) {
        Struct_ov003_0216f474_3 *movedGuest = guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_];
#if defined(jpn)
        SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, (char *) movedGuest);
#endif
        if (movedGuest->suiteNumber_c_4_ == 9 || movedGuest->suiteNumber_c_4_ == 0xa) {
            REGION_NOTIFY(guestList, 0x25, movedGuest);
            messageWindow->isOpen_998_   = 1;
            Struct_ov003_0216f474_3 guestCopy = *movedGuest;
            func_02098970((Struct_02098970 *) (zone + Enum_ov003_0216f474_2112), (Struct_02098970_2 *) movedGuest);
            func_ov003_02170898(guestList);
            func_ov003_02170688(guestList);
            func_ov003_0216fb6c(zone + Enum_ov003_0216f474_2112);
            func_02098630(zone + Enum_ov003_0216f474_2112, &guestCopy, 0, 0);
            func_ov003_0216fb6c(zone + Enum_ov003_0216f474_2112);
            func_ov003_02170898(guestList);
            func_ov003_02170688(guestList);
            guestList->hasMovedGuest_16c_ = 1;
            guestList->flags_20_ |= 8;
            guestList->step_2_ = 0x64;
        } else {
            int firstRoyalSuiteGuestCount = func_02098e70((Struct_02098e70 *) (zone + Enum_ov003_0216f474_2112));
            int secondRoyalSuiteGuestCount = func_02098eac((Struct_02098eac *) (zone + Enum_ov003_0216f474_2112));
            if (firstRoyalSuiteGuestCount + secondRoyalSuiteGuestCount >= 6) {
                REGION_NOTIFY(guestList, 0x21, movedGuest);
                messageWindow->isOpen_998_ = 1;
                guestList->step_2_    = 0x64;
            } else {
                REGION_NOTIFY(guestList, 0x23, movedGuest);
                messageWindow->isOpen_998_ = 1;
                if (secondRoyalSuiteGuestCount > firstRoyalSuiteGuestCount) {
                    movedGuest->suiteNumber_c_4_ = 9;
                } else {
                    movedGuest->suiteNumber_c_4_ = 0xa;
                }
                movedGuest->isDrawnFromAppearance_f_6_ = 1;
                func_ov003_02170898(guestList);
                func_ov003_02170688(guestList);
                guestList->hasMovedGuest_16c_ = 1;
                guestList->flags_20_ |= 8;
                guestList->step_2_ = 0x64;
            }
        }
    } else if (step == 3) {
#if defined(jpn)
        SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, (char *) guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_]);
        func_ov003_021701e4(guestList, 0x26);
#else
        func_ov003_02170960(guestList, 0x26, guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_]);
#endif
        messageWindow->isOpen_998_ = 1;
        guestList->step_2_    = 0x65;
    } else if (step == 4) {
        if (guestList->flags_20_ & 2) {
            guestList->step_2_ = 5;
        }
    } else if (step == 5) {
        Struct_ov003_0216f474_3 *leavingGuest = guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_];
        if (guestList->pLayout_d4_ != 0) {
            Struct_ov003_0216f474 *leavingLayoutGroup = func_ov003_0216f414(guestList->pLayout_d4_, 0x19);
            if (leavingLayoutGroup != 0) {
                leavingLayoutGroup->flags_16_ &= ~2;
            }
            leavingLayoutGroup = func_ov003_0216f414(guestList->pLayout_d4_, 0x1a);
            if (leavingLayoutGroup != 0) {
                leavingLayoutGroup->flags_16_ &= ~2;
            }
            leavingLayoutGroup = func_ov003_0216f414(guestList->pLayout_d4_, 0x1b);
            if (leavingLayoutGroup != 0) {
                leavingLayoutGroup->flags_16_ |= 2;
            }
        }
        if ((guestList->flags_20_ & 0x10) == 0) {
            if (guestList->isRemovalConfirmed_a_ != 0) {
                REGION_NOTIFY(guestList, 0x27, leavingGuest);
                if (func_02098970((Struct_02098970 *) (zone + Enum_ov003_0216f474_2112), (Struct_02098970_2 *) leavingGuest) != 0) {
                    func_ov003_02170898(guestList);
                    func_ov003_02170688(guestList);
                }
                guestList->flags_20_ |= 8;
                guestList->step_2_ = 0x65;
            } else {
                REGION_NOTIFY(guestList, 0x28, leavingGuest);
                guestList->step_2_ = 0x64;
            }
        }
    } else if (step == 0x64) {
        if (messageWindow->messageState_9a0_ == 0 && messageWindow->isOpen_998_ == 0) {
            if (guestList->flags_20_ & 8) {
                guestList->touchedRow_7_ = -1;
                guestList->flags_20_ &= ~8;
                guestList->state_1_  = 2;
                guestList->step_2_ = 0;
            } else {
                guestList->touchedRow_7_  = -1;
                guestList->state_1_  = 2;
                guestList->step_2_ = 0;
            }
        }
    } else if (step == 0x65) {
        if (messageWindow->messageState_9a0_ != 0 || messageWindow->isOpen_998_ != 0) {
            return;
        }
        {
            Struct_ov003_0216f474_3 *dismissedGuest = guestList->pGuests_f4_[(guestList->page_0_ - 1) * 8 + guestList->cursorRow_6_];
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                if (func_02098970((Struct_02098970 *) (zone + Enum_ov003_0216f474_2112), (Struct_02098970_2 *) dismissedGuest) != 0) {
                    func_ov003_02170898(guestList);
                    func_ov003_02170688(guestList);
                }
                guestList->flags_20_ |= 8;
            }
            if (guestList->flags_20_ & 8) {
                guestList->touchedRow_7_ = -1;
                guestList->flags_20_ &= ~8;
                guestList->state_1_  = 2;
                guestList->step_2_ = 0;
            } else {
                guestList->touchedRow_7_  = -1;
                guestList->state_1_  = 2;
                guestList->step_2_ = 0;
            }
        }
    }
}
