#include <globaldefs.h>

extern "C" {
void *_ZN9GameState11GetInstanceEv(void);
int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
void ResetKeyRepeat_0208203c(void *);
int IsAbbeyConfirmPressed_ov003_021550dc(void *);
void PlaySoundEffect_0205eaa0(void *, int, int);
int GetProtagonistObjectIndex_020100a8(void *);
int IsAbbeyMemberCursed_ov003_02155f88(void *, int);
void CloseMenuLayoutWindows_0207fe44(void *);
void *GetParty_02010828(void *);
int IsAbbeyCancelPressed_ov003_02155208(void *);
void func_ov003_02155580(void *, int);
int UpdateAbbeyYesNoChoice_ov003_02155618(void *);
int func_ov003_02155fc0(void *, int);
void func_ov003_02158334(void *);
}

extern char gSoundEffectManager_02108760[];

struct Struct_ov003_02156d40 {
#if defined(jpn)
    char unknown_0_[0x2a];
#else
    char unknown1_0_[0x36];
#endif
    short unknown_36_;
};

struct Struct_ov003_02156d40_2 {
    char unknown_0_[0xf7c];
    unsigned char unknown_f7c_;
};

struct Struct_ov003_02156d40_3 {
    char unknown_0_[8];
    void *pCursorTextId_8_;
    char unknown_c_[0xc];
    void *pMenuLayout_18_;
    char unknown_1c_[0x80 - 0x1c];
    char unknown_80_[0x80];
#if defined(jpn)
    char unknown_100_[0x1de - 0x100];
#else
    char unknown1_100_[0x1e2 - 0x100];
#endif
    short memberCursorTextId_1e2_;
    char unknown_1e4_[2];
    short windowId_1e6_;
    short currentTextId_1e8_;
    char unknown_1ea_[2];
    short messageIds_1ec_;
    char unknown_1ee_[4];
    unsigned char unknown_1f2_[5];
    char memberIndex_1f7_;
    unsigned char state_1f8_;
    unsigned char step_1f9_;
    char unknown_1fa_;
    unsigned char unknown_1fb_;
    unsigned int menuFlags_1fc_;
};

// USA: func_ov003_02156d40
extern "C" ARM void func_ov003_02156d40(struct Struct_ov003_02156d40_3 *arg0) {
    void *var0              = _ZN9GameState11GetInstanceEv();
    struct Struct_ov003_02156d40_2 *var1   = (struct Struct_ov003_02156d40_2 *) GetParty_02010828(var0);
    struct Struct_ov003_02156d40 *var2 = (struct Struct_ov003_02156d40 *) arg0->pMenuLayout_18_;
    if (arg0->step_1f9_ == 0) {
        func_ov003_02155580(arg0, 0);
        arg0->step_1f9_ = arg0->step_1f9_ + 1;
        return;
    }
    if (arg0->step_1f9_ == 1) {
        int var3 = UpdateAbbeyYesNoChoice_ov003_02155618(arg0);
        if (var3 != -1) {
            if (var3 == 1) {
                if (arg0->unknown_1fb_ == 0) {
                    arg0->memberIndex_1f7_  = GetProtagonistObjectIndex_020100a8(var0);
                    arg0->step_1f9_ = 0;
                    if (IsAbbeyMemberCursed_ov003_02155f88(arg0, arg0->memberIndex_1f7_)) {
                        arg0->messageIds_1ec_  = 8;
                        arg0->state_1f8_ = 7;
                        CloseMenuLayoutWindows_0207fe44(var2);
                        return;
                    }
                    arg0->menuFlags_1fc_ = arg0->menuFlags_1fc_ | 2;
                    arg0->messageIds_1ec_   = 9;
                    arg0->state_1f8_  = 3;
                    arg0->step_1f9_ = 0;
                } else {
                    arg0->memberIndex_1f7_  = arg0->unknown_1f2_[0];
                    arg0->messageIds_1ec_   = 6;
                    arg0->state_1f8_  = 2;
                    arg0->step_1f9_ = arg0->step_1f9_ + 1;
                }
            }
        } else {
            arg0->messageIds_1ec_  = 3;
            arg0->state_1f8_ = 7;
        }
        return;
    }
    if (arg0->step_1f9_ == 2) {
        arg0->windowId_1e6_ = 3;
        switch (var1->unknown_f7c_) {
            case 3: arg0->windowId_1e6_ = 4; break;
            case 4: arg0->windowId_1e6_ = 5; break;
        }
        if (arg0->memberCursorTextId_1e2_ < 0) {
            arg0->memberCursorTextId_1e2_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(var2, arg0->windowId_1e6_);
            arg0->currentTextId_1e8_ = arg0->memberCursorTextId_1e2_;
        }
        var2->unknown_36_ = arg0->memberCursorTextId_1e2_;
        func_ov003_02158334(arg0);
        ResetKeyRepeat_0208203c(arg0->unknown_80_);
        arg0->pCursorTextId_8_   = 0;
        arg0->step_1f9_ = arg0->step_1f9_ + 1;
        return;
    }
    if (arg0->step_1f9_ != 3) {
        return;
    }
    arg0->pCursorTextId_8_ = &arg0->memberCursorTextId_1e2_;
    if (IsAbbeyConfirmPressed_ov003_021550dc(arg0) != 0) {
        PlaySoundEffect_0205eaa0(gSoundEffectManager_02108760, 1, 0);
        ResetKeyRepeat_0208203c(arg0->unknown_80_);
        arg0->pCursorTextId_8_  = 0;
        short var4    = (short) (arg0->memberCursorTextId_1e2_ - GetMenuLayoutWindowFirstSelectableTextId_02080468(var2, arg0->windowId_1e6_));
        arg0->memberIndex_1f7_ = arg0->unknown_1f2_[var4];
        if (func_ov003_02155fc0(arg0, arg0->memberIndex_1f7_) != 0) {
            arg0->messageIds_1ec_  = 0x31;
            arg0->state_1f8_ = 7;
            CloseMenuLayoutWindows_0207fe44(var2);
            return;
        }
        if (IsAbbeyMemberCursed_ov003_02155f88(arg0, arg0->memberIndex_1f7_)) {
            arg0->messageIds_1ec_  = 8;
            arg0->state_1f8_ = 7;
            CloseMenuLayoutWindows_0207fe44(var2);
            return;
        }
        arg0->menuFlags_1fc_ = arg0->menuFlags_1fc_ | 2;
        arg0->messageIds_1ec_   = 9;
        arg0->state_1f8_  = 3;
        arg0->step_1f9_ = 0;
        CloseMenuLayoutWindows_0207fe44(var2);
        return;
    }
    if (IsAbbeyCancelPressed_ov003_02155208(arg0) == 0) {
        return;
    }
    arg0->pCursorTextId_8_  = 0;
    arg0->messageIds_1ec_  = 7;
    arg0->state_1f8_ = 7;
    CloseMenuLayoutWindows_0207fe44(var2);
}
