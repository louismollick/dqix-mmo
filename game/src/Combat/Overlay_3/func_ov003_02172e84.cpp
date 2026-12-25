#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "std_library_functions.h"
#include <globaldefs.h>
#include "Input/Input.h"
#include "Filesystem/FileIO.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct StringListEntry_02072a68;
struct StringList_02072a68_2 {
    StringListEntry_02072a68 *unknown_0_;
    short capacity_4_;
};
struct SpriteAnimationList_0205a330;

struct Struct_ov003_02172e84_8 {
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 4;
    unsigned int unknown_2_0_ : 5;
    unsigned int unknown_2_5_ : 4;
    unsigned int gender_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int unknown_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
    unsigned int unknown_4_0_ : 9;
    int unknown_5_1_ : 10;
    int titleId_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};

struct Struct_ov003_02172e84_9 {
    char unknown_0_[0x6c];
    Struct_ov003_02172e84_8 profile_6c_;
    char unknown_74_[0xe8 - 0x74];
};

static inline int inline_ov003_02172e84_2(Struct_ov003_02172e84_8 *arg0) { return arg0->titleId_6_3_; }
static inline Struct_ov003_02172e84_8 *inline_ov003_02172e84(Struct_ov003_02172e84_9 *arg0) { return &arg0->profile_6c_; }

struct Struct_ov003_02172e84 {
    unsigned char state_0_;
#if defined(jpn)
    char unknown_1_[0x35c - 1];
    Struct_ov003_02172e84_9 guests_35c_[3];
    unsigned char guestCount_614_;
    char unknown_615_[0x634 - 0x615];
#else
    char unknown1_1_[0x460 - 1];
    Struct_ov003_02172e84_9 guests_460_[3];
    unsigned char guestCount_718_;
    char unknown_719_[0x738 - 0x719];
#endif
    unsigned int suiteGuestBits_738_;
};

struct Struct_ov003_02172e84_2 {
    char unknown_0_[0x28];
    unsigned char legacyBossID_28_;
};

struct Struct_ov003_02172e84_3 {
#if defined(jpn)
    char unknown_0_[0x228];
    void *pSpriteSet_228_;
    int pMetatiles_22c_;
    SpriteAnimationList_0205a330 *pSpriteList_230_;
    char unknown_234_[0x868 - 0x234];
    int isOpen_868_;
    int unknown_86c_;
    int messageState_870_;
    char unknown_874_[0x17ee - 0x874];
    unsigned char isDismissDisabled_17ee_;
#else
    char unknown1_0_[0x2d8];
    void *pSpriteSet_2d8_;
    int pMetatiles_2dc_;
    SpriteAnimationList_0205a330 *pSpriteList_2e0_;
    char unknown_2e4_[0x998 - 0x2e4];
    int isOpen_998_;
    int unknown_99c_;
    int messageState_9a0_;
    char unknown_9a4_[0x19be - 0x9a4];
    unsigned char isDismissDisabled_19be_;
#endif
};

struct Struct_ov003_02172e84_4 {
    unsigned char unknown_0_[0xb48];
    unsigned int suiteGuestBits_b48_;
    unsigned int suiteGuestEventBits_b4c_;
};

struct Struct_ov003_02172e84_5 {
    unsigned char unknown_0_[0x1000];
    Struct_ov003_02172e84_4 unknown_1000_;
};

struct Struct_ov003_02172e84_6 {
#if defined(jpn)
    unsigned char unknown_0_[0x860];
#else
    unsigned char unknown1_0_[0x840];
#endif
    Struct_ov003_02172e84_5 questersRest_840_;
};

static inline bool inline_ov003_02172e84_3(Struct_ov003_02172e84 *arg0) { return arg0->state_0_ == 8 || arg0->state_0_ == 9; }

#if defined(jpn)
struct Struct_ov003_02172e84_7 {
    unsigned char isFinishButtonPressed_0_;
    unsigned char isNewSuiteGuest_1_;
    char unknown_2_[0x40];
    char guestTitle_42_[0x80];
    unsigned char suiteGuestCount_c2_;
    char unknown_c3_[0xc8 - 0xc3];
    unsigned char isFinishing_c8_;
    unsigned char hasNewGuest_c9_;
    char unknown_ca_[0xcc - 0xca];
    Struct_ov003_02172e84 *unknown_cc_;
    unsigned char unknown_d0_;
    unsigned char shownGuestCount_d1_;
    char unknown_d2_[0xd4 - 0xd2];
    char unknown_d4_[0xe8 - 0xd4];
    unsigned char state_e8_;
    unsigned char subScreenState_e9_;
    unsigned char step_ea_;
    char unknown_eb_[0x134 - 0xeb];
    int pMetatiles_134_;
    SpriteAnimationList_0205a330 *pSpriteList_138_;
    char spriteSet_13c_[0x1cc - 0x13c];
    int pAllocator_1cc_;
    char unknown_1d0_[0x1dc - 0x1d0];
    StringList_02072a68_2 titleStringList_1dc_;
    StringList_02072a68_2 stringList_1e4_;
    char legacyBossMapGift_1ec_[0x319 - 0x1ec];
    unsigned char legacyBossID_319_;
    char unknown_31a_[0x34c - 0x31a];
    void *pScrollingBackground_34c_;
    unsigned char hasLegacyBossMap_350_;
};
#else
struct Struct_ov003_02172e84_7 {
    unsigned char isFinishButtonPressed_0_;
    unsigned char isNewSuiteGuest_1_;
    short unknown_2_;
    char guestName_4_[0x40];
    char guestTitle_44_[0x80];
    unsigned char suiteGuestCount_c4_;
    char unknown_c5_[0xca - 0xc5];
    unsigned char unknown_ca_;
    unsigned char hasNewGuest_cb_;
    char unknown_cc_[0xd0 - 0xcc];
    Struct_ov003_02172e84 *unknown_d0_;
    unsigned char unknown_d4_;
    unsigned char shownGuestCount_d5_;
    char unknown_d6_[0xd8 - 0xd6];
    char scrollingBackground_d8_[0xec - 0xd8];
    unsigned char state_ec_;
    unsigned char subScreenState_ed_;
    unsigned char step_ee_;
    char unknown_ef_[0x128 - 0xef];
    int pMetatiles_128_;
    SpriteAnimationList_0205a330 *pSpriteList_12c_;
    char spriteSet_130_[0x1c0 - 0x130];
    int pAllocator_1c0_;
    char unknown_1c4_[0x1d0 - 0x1c4];
    StringList_02072a68_2 unknown_1d0_;
    StringList_02072a68_2 stringList_1d8_;
    char legacyBossMapGift_1e0_[0x30d - 0x1e0];
    unsigned char legacyBossID_30d_;
    char unknown_30e_[0x340 - 0x30e];
    void *pScrollingBackground_340_;
    unsigned char hasLegacyBossMap_344_;
};
#endif

extern "C" Struct_ov003_02172e84_3 *GetMessageWindow_020421a0();
extern "C" const char *FindStringInList_02072a68(StringList_02072a68_2 *stringList, int stringId);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov003_02172e84_3 *window, const char *text, int arg2);
extern char data_ov003_0217eb9b[];
extern char gStringFormat_ov003_jpn_0217ebff[];
extern char gProfileTitlePathFormat_ov003_jpn_0217ec02[];
extern char data_ov003_0217ec1d[];
#else
extern "C" void StartMessage_0204500c(Struct_ov003_02172e84_3 *window, const char *text, int arg2, int arg3);
#endif
extern "C" Struct_ov003_02172e84_6 *GetZone3D_02012fe4(void);
extern "C" void __clear(void *arg0, int arg1);
extern "C" void func_02042764(Struct_ov003_02172e84_9 *arg0, char *arg1, int arg2);
extern "C" void func_ov003_0217bd38(void *arg0, int arg1);
extern "C" unsigned char func_ov017_021b1fa8(void *arg0);
extern "C" void *func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void StopLocalWireless_0202b0f4(void *wireless);
extern "C" int func_ov003_021734dc(int arg0, int arg1, int arg2);
extern "C" int GetMessageChoice_020457e0(Struct_ov003_02172e84_3 *window);
extern "C" int func_ov003_02172570(unsigned char *arg0, void *arg1);

extern char gStringFormat_ov003_02180a49[];
extern char gProfileTitlePathFormat_ov003_02180a4c[];
extern char gProfileTitleFileNameFormat_ov003_02180a63[];

// USA: UpdateCanvassingWait_ov003_02172e84
#if defined(jpn)
extern "C" ARM void UpdateCanvassingWait_ov003_02172e84(Struct_ov003_02172e84_7 *canvassingScreen) {
    GameResources *var0 = GetGameResources();
    Struct_ov003_02172e84_3 *var1 = GetMessageWindow_020421a0();
    Struct_ov003_02172e84_2 *var2 = (Struct_ov003_02172e84_2 *) var0->unknown_ptr_array_3afc[19];
    if (canvassingScreen->step_ea_ == 0) {
        if (IsMainBrightnessTransitionActive(var0) == 0) {
            StartMessage_0204500c(var1, data_ov003_0217eb9b, 0);
            var1->isDismissDisabled_17ee_ = 1;
            var1->isOpen_868_ = 1;
            canvassingScreen->step_ea_ = 1;
        }
    } else if (canvassingScreen->step_ea_ == 1) {
        Struct_ov003_02172e84_6 *var3 = GetZone3D_02012fe4();
        Struct_ov003_02172e84_5 *var4 = &var3->questersRest_840_;
        unsigned char var5 = canvassingScreen->unknown_cc_->guestCount_614_;
        unsigned int var6 = canvassingScreen->unknown_cc_->suiteGuestBits_738_ & ~1;
        var6 &= var6 ^ var4->unknown_1000_.suiteGuestBits_b48_;
        if (var2->legacyBossID_28_ != 0) {
            if (!inline_ov003_02172e84_3(canvassingScreen->unknown_cc_)) {
                canvassingScreen->hasLegacyBossMap_350_ = 1;
            }
        }
        if (var6 != 0 && canvassingScreen->unknown_d0_ < 3) {
            canvassingScreen->unknown_d0_++;
            canvassingScreen->hasNewGuest_c9_ = 1;
            canvassingScreen->isNewSuiteGuest_1_ = 1;
            int var7;
            for (var7 = 1; var7 < 24; var7++) {
                if (var6 & (1 << var7)) break;
            }
            var4->unknown_1000_.suiteGuestBits_b48_ |= 1 << var7;
            var4->unknown_1000_.suiteGuestEventBits_b4c_ |= 1 << var7;
            sprintf(canvassingScreen->unknown_2_, gStringFormat_ov003_jpn_0217ebff, FindStringInList_02072a68(&canvassingScreen->stringList_1e4_, (short) var7));
            canvassingScreen->suiteGuestCount_c2_++;
            canvassingScreen->step_ea_ = 99;
        } else if (canvassingScreen->shownGuestCount_d1_ != var5 && canvassingScreen->unknown_d0_ < 3) {
            Struct_ov003_02172e84_9 *var8 = &canvassingScreen->unknown_cc_->guests_35c_[canvassingScreen->shownGuestCount_d1_];
            canvassingScreen->shownGuestCount_d1_++;
            canvassingScreen->hasNewGuest_c9_ = 1;
            canvassingScreen->unknown_d0_++;
            sprintf(canvassingScreen->unknown_2_, gStringFormat_ov003_jpn_0217ebff, var8);
            int var9 = inline_ov003_02172e84_2(inline_ov003_02172e84(var8));
            if (var9 < 700) {
                GetStringFromNAT(canvassingScreen->guestTitle_42_, gProfileTitlePathFormat_ov003_jpn_0217ec02, (short) var9, var8->profile_6c_.gender_3_1_, 1);
            } else {
                sprintf(canvassingScreen->guestTitle_42_, gStringFormat_ov003_jpn_0217ebff,
                        FindStringInList_02072a68(&canvassingScreen->titleStringList_1dc_, (short) (var8->profile_6c_.titleId_6_3_ + 20000)));
            }
            canvassingScreen->step_ea_ = 99;
        } else if (canvassingScreen->hasLegacyBossMap_350_ != 0 && !((*(unsigned short *) 0x27fffa8 & 0x8000) >> 15)) {
            canvassingScreen->pScrollingBackground_34c_ = canvassingScreen->unknown_d4_;
            func_ov003_0217bd38(canvassingScreen->legacyBossMapGift_1ec_, canvassingScreen->pAllocator_1cc_);
            canvassingScreen->legacyBossID_319_ = func_ov017_021b1fa8(var2);
            canvassingScreen->state_e8_ = 5;
            canvassingScreen->step_ea_ = 0;
        } else {
            int var10 = g_touchInput.pressX_;
            int var11 = g_touchInput.pressY_;
            int var12;
            int var13;
            g_touchInput.GetTouchPoint(&var12, &var13);
            if (func_ov003_021734dc((int) canvassingScreen, var10, var11) && func_ov003_021734dc((int) canvassingScreen, var12, var13)) {
                canvassingScreen->isFinishButtonPressed_0_ = 1;
                if (g_touchInput.released_ != 0) {
                    canvassingScreen->step_ea_ = 2;
                }
            } else if (g_keyManager.TestKeysPressed(2)) {
                canvassingScreen->isFinishButtonPressed_0_ = 1;
                canvassingScreen->step_ea_ = 2;
            } else {
                canvassingScreen->isFinishButtonPressed_0_ = 0;
            }
        }
    } else if (canvassingScreen->step_ea_ == 2) {
        StartMessage_0204500c(var1, data_ov003_0217ec1d, 0);
        var1->isOpen_868_ = 1;
        canvassingScreen->step_ea_ = 3;
    } else if (canvassingScreen->step_ea_ == 3) {
        GameState *var14 = GameState::GetInstance();
        var1->pSpriteSet_228_ = canvassingScreen->spriteSet_13c_;
        var1->pMetatiles_22c_ = canvassingScreen->pMetatiles_134_;
        var1->pSpriteList_230_ = canvassingScreen->pSpriteList_138_;
        canvassingScreen->isFinishButtonPressed_0_ = 0;
        SpriteAnimationList_0205a330 *var15 = var1->pSpriteList_230_;
        ((OBJSpriteSet::List*)(var15))->UpdateAll(var14->GetTickCount() >> 2);
        if (var1->messageState_870_ == 0) {
            var1->isOpen_868_ = 1;
            if (GetMessageChoice_020457e0(var1) == 0) {
                canvassingScreen->isFinishing_c8_ = 1;
                canvassingScreen->step_ea_ = 4;
            } else {
                canvassingScreen->step_ea_ = 0;
            }
        }
    } else if (canvassingScreen->step_ea_ == 4) {
        if (canvassingScreen->isFinishing_c8_ != 0 && !inline_ov003_02172e84_3(canvassingScreen->unknown_cc_)) {
            canvassingScreen->state_e8_ = 4;
            canvassingScreen->step_ea_ = 0;
            canvassingScreen->unknown_cc_->state_0_ = 10;
        } else if (inline_ov003_02172e84_3(canvassingScreen->unknown_cc_)) {
            func_ov003_02172570((unsigned char *) canvassingScreen->unknown_cc_, 0);
        }
    } else if (canvassingScreen->step_ea_ == 99) {
        if (canvassingScreen->subScreenState_e9_ == 2) {
            canvassingScreen->step_ea_ = 1;
        }
    }
}
#else
extern "C" ARM void UpdateCanvassingWait_ov003_02172e84(Struct_ov003_02172e84_7 *canvassingScreen) {
    GameResources *gameResources = GetGameResources();
    Struct_ov003_02172e84_3 *messageWindow = GetMessageWindow_020421a0();
    Struct_ov003_02172e84_2 *wirelessTask = (Struct_ov003_02172e84_2 *) gameResources->unknown_ptr_array_3afc[19];
    if (canvassingScreen->step_ee_ == 0) {
        if (IsMainBrightnessTransitionActive(gameResources) == 0) {
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68(&canvassingScreen->stringList_1d8_, 100), 0, 0xe3);
            messageWindow->isDismissDisabled_19be_ = 1;
            messageWindow->isOpen_998_ = 1;
            canvassingScreen->step_ee_ = 1;
        }
    } else if (canvassingScreen->step_ee_ == 1) {
        Struct_ov003_02172e84_6 *zone3D = GetZone3D_02012fe4();
        Struct_ov003_02172e84_5 *questersRest = &zone3D->questersRest_840_;
        unsigned char guestCount = canvassingScreen->unknown_d0_->guestCount_718_;
        unsigned int newSuiteGuestBits = canvassingScreen->unknown_d0_->suiteGuestBits_738_ & ~1;
        newSuiteGuestBits &= newSuiteGuestBits ^ questersRest->unknown_1000_.suiteGuestBits_b48_;
        if (wirelessTask->legacyBossID_28_ != 0) {
            if (!inline_ov003_02172e84_3(canvassingScreen->unknown_d0_)) {
                canvassingScreen->hasLegacyBossMap_344_ = 1;
            }
        }
        if (newSuiteGuestBits != 0 && canvassingScreen->unknown_d4_ < 3) {
            canvassingScreen->unknown_d4_++;
            canvassingScreen->hasNewGuest_cb_ = 1;
            canvassingScreen->isNewSuiteGuest_1_ = 1;
            int suiteGuestIndex;
            for (suiteGuestIndex = 1; suiteGuestIndex < 24; suiteGuestIndex++) {
                if (newSuiteGuestBits & (1 << suiteGuestIndex)) break;
            }
            questersRest->unknown_1000_.suiteGuestBits_b48_ |= 1 << suiteGuestIndex;
            questersRest->unknown_1000_.suiteGuestEventBits_b4c_ |= 1 << suiteGuestIndex;
            sprintf(canvassingScreen->guestName_4_, gStringFormat_ov003_02180a49, FindStringInList_02072a68(&canvassingScreen->stringList_1d8_, (short) suiteGuestIndex));
            canvassingScreen->unknown_2_ = suiteGuestIndex;
            canvassingScreen->suiteGuestCount_c4_++;
            canvassingScreen->step_ee_ = 99;
        } else if (canvassingScreen->shownGuestCount_d5_ != guestCount && canvassingScreen->unknown_d4_ < 3) {
            Struct_ov003_02172e84_9 *guest = &canvassingScreen->unknown_d0_->guests_460_[canvassingScreen->shownGuestCount_d5_];
            canvassingScreen->shownGuestCount_d5_++;
            canvassingScreen->hasNewGuest_cb_ = 1;
            canvassingScreen->unknown_d4_++;
            char name[0x30];
            __clear(name, sizeof(name));
            func_02042764(guest, name, 1);
            sprintf(canvassingScreen->guestName_4_, gStringFormat_ov003_02180a49, name);
            if (inline_ov003_02172e84_2(inline_ov003_02172e84(guest)) < 700) {
                BackgroundLoader::AddLockGlobal();
                unsigned int titleFileSize = 0;
                char archivePath[0x40];
                char titleFileName[0x20];
                __clear(archivePath, sizeof(archivePath));
                __clear(titleFileName, sizeof(titleFileName));
                sprintf(archivePath, gProfileTitlePathFormat_ov003_02180a4c, guest->profile_6c_.gender_3_1_);
                sprintf(titleFileName, gProfileTitleFileNameFormat_ov003_02180a63, guest->profile_6c_.gender_3_1_);
                void *titleFile = ExtractFileFromGP2((const char*)(archivePath), (const char*)(titleFileName), (unsigned int*)(&titleFileSize));
                if (titleFile != 0) {
                    GetStringFromNAT((char*)(canvassingScreen->guestTitle_44_), (void*)(titleFile), titleFileSize, (short) guest->profile_6c_.titleId_6_3_);
                }
                BackgroundLoader::RemoveLockGlobal();
            } else {
                sprintf(canvassingScreen->guestTitle_44_, gStringFormat_ov003_02180a49,
                        FindStringInList_02072a68(&canvassingScreen->unknown_1d0_, (short) (guest->profile_6c_.titleId_6_3_ + 20000)));
            }
            canvassingScreen->step_ee_ = 99;
        } else if (canvassingScreen->hasLegacyBossMap_344_ != 0 && !((*(unsigned short *) 0x27fffa8 & 0x8000) >> 15)) {
            canvassingScreen->pScrollingBackground_340_ = canvassingScreen->scrollingBackground_d8_;
            func_ov003_0217bd38(canvassingScreen->legacyBossMapGift_1e0_, canvassingScreen->pAllocator_1c0_);
            canvassingScreen->legacyBossID_30d_ = func_ov017_021b1fa8(wirelessTask);
            canvassingScreen->unknown_d0_->state_0_ = 10;
            void *wireless = func_0202ae18();
            if (IsLocalWirelessOn_0202b7d8((int *) wireless)) {
                StopLocalWireless_0202b0f4(wireless);
            }
            canvassingScreen->state_ec_ = 5;
            canvassingScreen->step_ee_ = 0;
        } else {
            int pressX = g_touchInput.pressX_;
            int pressY = g_touchInput.pressY_;
            int touchX;
            int touchY;
            g_touchInput.GetTouchPoint(&touchX, &touchY);
            if (func_ov003_021734dc((int) canvassingScreen, pressX, pressY) && func_ov003_021734dc((int) canvassingScreen, touchX, touchY)) {
                canvassingScreen->isFinishButtonPressed_0_ = 1;
                if (g_touchInput.released_ != 0) {
                    canvassingScreen->step_ee_ = 2;
                }
            } else if (g_keyManager.TestKeysPressed(2)) {
                canvassingScreen->isFinishButtonPressed_0_ = 1;
                canvassingScreen->step_ee_ = 2;
            } else {
                canvassingScreen->isFinishButtonPressed_0_ = 0;
            }
        }
    } else if (canvassingScreen->step_ee_ == 2) {
        StartMessage_0204500c(messageWindow, FindStringInList_02072a68(&canvassingScreen->stringList_1d8_, 101), 0, 0xe3);
        messageWindow->isOpen_998_ = 1;
        canvassingScreen->step_ee_ = 3;
    } else if (canvassingScreen->step_ee_ == 3) {
        GameState *gameState = GameState::GetInstance();
        messageWindow->pSpriteSet_2d8_ = canvassingScreen->spriteSet_130_;
        messageWindow->pMetatiles_2dc_ = canvassingScreen->pMetatiles_128_;
        messageWindow->pSpriteList_2e0_ = canvassingScreen->pSpriteList_12c_;
        canvassingScreen->isFinishButtonPressed_0_ = 0;
        SpriteAnimationList_0205a330 *spriteList = messageWindow->pSpriteList_2e0_;
        ((OBJSpriteSet::List*)(spriteList))->UpdateAll(gameState->GetTickCount() >> 2);
        if (messageWindow->messageState_9a0_ == 0) {
            messageWindow->isOpen_998_ = 1;
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                canvassingScreen->unknown_ca_ = 1;
                canvassingScreen->step_ee_ = 4;
            } else {
                canvassingScreen->step_ee_ = 0;
            }
        }
    } else if (canvassingScreen->step_ee_ == 4) {
        if (canvassingScreen->unknown_ca_ != 0 && !inline_ov003_02172e84_3(canvassingScreen->unknown_d0_)) {
            canvassingScreen->state_ec_ = 4;
            canvassingScreen->step_ee_ = 0;
            canvassingScreen->unknown_d0_->state_0_ = 10;
        } else if (inline_ov003_02172e84_3(canvassingScreen->unknown_d0_)) {
            func_ov003_02172570((unsigned char *) canvassingScreen->unknown_d0_, 0);
        }
    } else if (canvassingScreen->step_ee_ == 99) {
        if (canvassingScreen->subScreenState_ed_ == 2) {
            canvassingScreen->step_ee_ = 1;
        }
    }
}
#endif
