#include "Input/Input.h"
#include "Resource/StringList.h"
#include "std_library_functions.h"

#include <globaldefs.h>
#include <GameState/GameState.h>

struct KeyMenuCursor_0205bef8;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bb84;
struct MenuCursor_0205bacc;
struct SoundEffectManager_02108760;
extern "C" void InitKeyMenuCursor_0205bef8(KeyMenuCursor_0205bef8*);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68*, int, int, int);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc*, int);
extern "C" int GetMenuCursorItemCount_0205bafc(void*);
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);

struct Struct_02000c9c_93 {
    char unknown_0_[0x24];
    unsigned short unknown_24_;
    char unknown_26_[0x2e];
    unsigned char unknown_54_;
    unsigned char unknown_55_;
    char unknown_56_[9];
    unsigned char unknown_5f_;
};
struct Struct_ov009_02188ee8 {
    int unknown_0_, unknown_4_, unknown_8_, unknown_c_, unknown_10_, unknown_14_, unknown_18_, unknown_1c_;
    char unknown_20_[0x18];
    unsigned short unknown_38_;
    char unknown_3a_[2];
    unsigned char unknown_3c_, unknown_3d_;
    char unknown_3e_[2];
};
struct Struct_ov009_02188ee8_2 { void* unknown_0_; char unknown_4_[0x14]; int unknown_18_; unsigned short unknown_1c_; };
struct Struct_ov009_02187b34 {
    short equippedItems_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_, widthScale_18_, heightScale_1a_;
};
struct Struct_ov005_0215840c_2 { char unknown_0_[0x488]; Struct_ov009_02187b34 appearance_488_; };
struct Struct_ov009_02188ee8_3 { char unknown_0_[0x800]; Struct_ov009_02188ee8 unknown_800_; };
struct Struct_ov009_021842a0_2 {
    char unknown_0_[0xbc];
    void* unknown_bc_;
    Struct_ov009_02188ee8_2* pKeyboard_c0_;
    char unknown_c4_[0x3ec - 0xc4];
    Struct_ov009_02188ee8_3 unknown_3ec_;
    char unknown_c2c_[0x20];
    short cursorX_c4c_, cursorY_c4e_, cursorWidth_c50_, cursorHeight_c52_, unknown_c54_, unknown_c56_;
    signed char step_c58_;
    char unknown_c59_[0xd88 - 0xc59];
    Struct_ov005_0215840c_2* pMemberData_d88_;
    int unknown_d8c_;
    char unknown_d90_[0xc];
    unsigned int flags_d9c_;
    signed char unknown_da0_[3];
    unsigned char gender_da3_;
    unsigned char unknown_da4_[2], unknown_da6_[2], unknown_da8_[2], unknown_daa_[2], unknown_dac_[2], unknown_dae_[2];
    char unknown_db0_[5];
    unsigned char keyboardEvent_db5_;
};
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" int func_ov009_02189854(Struct_ov009_021842a0_2*, int, int);
extern "C" void SetMenuCursorIndex_0205bb04(Struct_ov009_02188ee8*, int);
extern "C" int UpdateKeyMenuCursor_0205bf58(Struct_ov009_02188ee8*, unsigned int);
extern "C" void ConfigureStepCursor_ov009_02188c2c(Struct_ov009_021842a0_2*);
extern "C" void SetCursorRectToItem_ov009_02188e70(Struct_ov009_021842a0_2*, int);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(Struct_ov009_021842a0_2*, int);
extern "C" int func_ov009_02188b14(Struct_ov009_021842a0_2*, int, int);

#define RESET_NAVIGATION(columns, rows, total, selected) \
    Struct_ov009_02188ee8_3* controls = &arg0->unknown_3ec_; \
    InitKeyMenuCursor_0205bef8((KeyMenuCursor_0205bef8*)&controls->unknown_800_); \
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&controls->unknown_800_, columns, rows, 1); \
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)&controls->unknown_800_, total); \
    controls->unknown_800_.unknown_4_ = 1; \
    SetMenuCursorIndex_0205bb04(&controls->unknown_800_, selected); \
    controls->unknown_800_.unknown_3d_ = 0

#define TAB_CURSOR(selected) \
    arg0->cursorX_c4c_ = ((selected) << 4) + 0x78; \
    arg0->cursorY_c4e_ = 8; \
    arg0->cursorWidth_c50_ = 16; \
    arg0->cursorHeight_c52_ = 16

static inline unsigned char inline_ov009_02188ee8(Struct_ov009_021842a0_2* arg0) { return arg0->unknown_daa_[arg0->gender_da3_]; }
static inline unsigned char inline_ov009_02188ee8_2(Struct_ov009_021842a0_2* arg0) { return arg0->unknown_da8_[arg0->gender_da3_]; }
static inline unsigned char inline_ov009_02188ee8_3(Struct_ov009_021842a0_2* arg0) { return arg0->unknown_dae_[arg0->gender_da3_]; }

// USA: func_ov009_02188ee8
extern "C" ARM int func_ov009_02188ee8(Struct_ov009_021842a0_2* arg0) {
    arg0->flags_d9c_ &= ~0x60;
    int var15 = -1;
    int var16 = -1;
    int var17, var18;
    g_touchInput.GetTouchPoint(&var17, &var18);
    int var19 = 0;
    if (g_touchInput.pressed_) {
        var19 = 1;
        var16 = func_ov009_02189854(arg0, var17, var18);
        arg0->unknown_d8c_ = var16;
        if ((unsigned int)(var16 + 3) <= 1) {
            if (var16 == -2) arg0->flags_d9c_ |= 0x20;
            else if (var16 == -3) arg0->flags_d9c_ |= 0x40;
            var15 = var16;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        } else if (var16 >= 101 && var16 <= 108) {
            var15 = var16;
            if (var16 - 100 <= arg0->unknown_da0_[arg0->gender_da3_] && var16 - 100 != arg0->step_c58_)
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        } else if (var16 >= 0) {
            SetMenuCursorIndex_0205bb04(&arg0->unknown_3ec_.unknown_800_, var16);
            if (arg0->step_c58_ == 8) {
                if (arg0->flags_d9c_ & 0x200000) {
                    arg0->flags_d9c_ &= ~0x200000;
                    var15 = -2;
                }
                arg0->flags_d9c_ |= 0x100;
            }
            arg0->unknown_c54_ = arg0->cursorX_c4c_;
            arg0->unknown_c56_ = arg0->cursorY_c4e_;
        }
    } else if (g_touchInput.isRepeatValid_ && g_touchInput.currentReading_.isHeld) var19 = 1;
    else if (g_touchInput.released_) var19 = 1;
    if (!var19) {
        unsigned int var20 = GameState::GetInstance()->GetTickCount();
        if (!var20) var20 = 1;
        int var21 = arg0->unknown_3ec_.unknown_800_.unknown_1c_;
        if (UpdateKeyMenuCursor_0205bf58(&arg0->unknown_3ec_.unknown_800_, var20)) var16 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->unknown_3ec_.unknown_800_);
        if (arg0->step_c58_ == 8) {
            int var22 = arg0->unknown_3ec_.unknown_800_.unknown_c_;
            int var23 = GetMenuCursorItemCount_0205bafc(&arg0->unknown_3ec_.unknown_800_);
            if (var22 == 1 && var23 == 8) {
                if (var16 >= arg0->unknown_da0_[arg0->gender_da3_]) {
                    SetMenuCursorIndex_0205bb04(&arg0->unknown_3ec_.unknown_800_, arg0->unknown_da0_[arg0->gender_da3_] - 1);
                    var16 = arg0->unknown_da0_[arg0->gender_da3_] - 1;
                }
                if (g_keyManager.TestKeysPressed(0x80)) {
                    RESET_NAVIGATION(11, 6, 66, 0);
                    arg0->flags_d9c_ |= 0x2000;
                    if (arg0->unknown_bc_) arg0->pKeyboard_c0_->unknown_0_ = arg0->unknown_bc_;
                    arg0->pKeyboard_c0_->unknown_18_ = 0;
                    arg0->pKeyboard_c0_->unknown_1c_ = 0;
                    return -1;
                }
                if (var16 >= 0) { TAB_CURSOR(var16); }
                if (g_keyManager.TestKeysPressed(1)) {
                    var15 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->unknown_3ec_.unknown_800_) + 101;
                    if (var15 - 100 <= arg0->unknown_da0_[arg0->gender_da3_] && var15 - 100 != arg0->step_c58_)
                        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                }
                return var15;
            }
            if (!arg0->keyboardEvent_db5_ && g_keyManager.TestKeysPressed(0x40)) {
                arg0->unknown_bc_ = arg0->pKeyboard_c0_->unknown_0_;
                arg0->pKeyboard_c0_->unknown_0_ = 0;
                RESET_NAVIGATION(8, 1, 8, arg0->step_c58_ - 1);
                controls->unknown_800_.unknown_3c_ = 0;
                TAB_CURSOR(arg0->step_c58_ - 1);
            }
        } else if (arg0->step_c58_ != 8) {
            int var24 = arg0->unknown_3ec_.unknown_800_.unknown_c_;
            int var25 = GetMenuCursorItemCount_0205bafc(&arg0->unknown_3ec_.unknown_800_);
            if (var24 == 1 && var25 == 8) {
                if (var16 >= arg0->unknown_da0_[arg0->gender_da3_]) {
                    SetMenuCursorIndex_0205bb04(&arg0->unknown_3ec_.unknown_800_, arg0->unknown_da0_[arg0->gender_da3_] - 1);
                    var16 = arg0->unknown_da0_[arg0->gender_da3_] - 1;
                }
                if (g_keyManager.TestKeysPressed(0x80)) {
                    ConfigureStepCursor_ov009_02188c2c(arg0);
                    arg0->flags_d9c_ |= 0x2000;
                    SetCursorRectToItem_ov009_02188e70(arg0, GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->unknown_3ec_.unknown_800_));
                    return -1;
                }
                if (var16 >= 0) { TAB_CURSOR(var16); }
                if (g_keyManager.TestKeysPressed(1)) {
                    var15 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->unknown_3ec_.unknown_800_) + 101;
                    if (var15 - 100 <= arg0->unknown_da0_[arg0->gender_da3_] && var15 - 100 != arg0->step_c58_)
                        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                } else if (g_keyManager.TestKeysPressed(2)) var15 = -3;
                if (var15 == 108) SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&arg0->unknown_3ec_.unknown_800_, 11, 6, 0);
                return var15;
            }
            if (g_keyManager.TestKeysPressed(0x40) && var21 == 0) {
                RESET_NAVIGATION(8, 1, 8, arg0->step_c58_ - 1);
                controls->unknown_800_.unknown_3c_ = 0;
                TAB_CURSOR(arg0->step_c58_ - 1);
                arg0->flags_d9c_ |= 0x2000;
                return -1;
            }
            if (g_keyManager.TestKeysPressed(1)) {
                var15 = -2;
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            } else if (g_keyManager.TestKeysPressed(2)) var15 = -3;
        }
    }
    arg0->flags_d9c_ &= ~0x10;
    if (var16 >= 0 && !(var16 >= 101 && var16 <= 108)) {
        unsigned char* var26 = &arg0->gender_da3_;
        switch (arg0->step_c58_) {
        case 8: break;
        case 1: { if (*var26 != var16) arg0->flags_d9c_ |= 0x10; *var26 = var16; break; }
        case 2: { unsigned char* var27 = arg0->unknown_da4_; int var28 = arg0->gender_da3_; unsigned char var29 = var27[var28]; if (var29 != var16) arg0->flags_d9c_ |= 0x10; var27[var28] = var16; break; }
        case 3: { unsigned char* var30 = arg0->unknown_dac_; int var31 = arg0->gender_da3_; unsigned char var32 = var30[var31]; if (var32 != var16) arg0->flags_d9c_ |= 0x10; var30[var31] = var16; break; }
        case 4: { unsigned char* var33 = arg0->unknown_dae_; int var34 = arg0->gender_da3_; unsigned char var35 = var33[var34]; if (var35 != var16) arg0->flags_d9c_ |= 0x10; var33[var34] = var16; break; }
        case 5: { unsigned char* var36 = arg0->unknown_da6_; int var37 = arg0->gender_da3_; unsigned char var38 = var36[var37]; if (var38 != var16) arg0->flags_d9c_ |= 0x10; var36[var37] = var16; break; }
        case 6: { unsigned char* var39 = arg0->unknown_daa_; int var40 = arg0->gender_da3_; unsigned char var41 = var39[var40]; if (var41 != var16) arg0->flags_d9c_ |= 0x10; var39[var40] = var16; break; }
        case 7: { unsigned char* var42 = arg0->unknown_da8_; int var43 = arg0->gender_da3_; unsigned char var44 = var42[var43]; if (var44 != var16) arg0->flags_d9c_ |= 0x10; var42[var43] = var16; break; }
        }
    }
    if (arg0->flags_d9c_ & 0x10) {
        if (arg0->step_c58_ != 8 || !var19) PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 2, 0);
        ApplyCompanionCreationPick_ov009_02188944(arg0, var16);
        if (arg0->step_c58_ == 1) {
            Struct_ov009_02187b34* var45 = &arg0->pMemberData_d88_->appearance_488_;
            arg0->flags_d9c_ |= 0x60000;
            unsigned char var46 = inline_ov009_02188ee8(arg0);
            var45->skinColor_14_1_ = var46;
            unsigned char var47 = inline_ov009_02188ee8_2(arg0);
            var45->eyeColor_14_4_ = var47;
            unsigned char var48 = inline_ov009_02188ee8_3(arg0);
            var45->hairColor_15_0_ = var48;
            var45->equippedItems_0_[2] = func_ov009_02188b14(arg0, 5, arg0->unknown_da6_[arg0->gender_da3_]) + 0x233c;
            var45->equippedItems_0_[3] = func_ov009_02188b14(arg0, 3, arg0->unknown_dac_[arg0->gender_da3_]) + 0x2328;
        }
        if (!var19) SetCursorRectToItem_ov009_02188e70(arg0, var16);
        arg0->flags_d9c_ |= 0x6100;
    }
    if (var15 == 108 && var15 - 100 <= arg0->unknown_da0_[arg0->gender_da3_] && var15 - 100 != arg0->step_c58_)
        SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&arg0->unknown_3ec_.unknown_800_, 11, 6, 0);
    return var15;
}

