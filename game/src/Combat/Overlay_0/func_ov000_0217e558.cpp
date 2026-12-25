#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

struct Struct_0205c570 { unsigned char unknown_0_[0x7cc]; };
struct TextWindowManager_0205def8 { unsigned char unknown_0_[0x7cc]; };
struct TextWindowManager_0205d81c { unsigned char unknown_0_[0x7cc]; };
struct Struct_ov000_021735d0_3;
struct SoundEffectManager_02108760 { unsigned char unknown_0_[0xd0]; };
#if defined(jpn)
struct Struct_ov000_0217e558_2 { unsigned char unknown_0_[0x7902]; signed char unknown_7712_; };
#else
struct Struct_ov000_0217e558_2 { unsigned char unknown_0_[0x7712]; signed char unknown_7712_; };
#endif
struct Struct_ov000_0217e558_3 { unsigned char unknown_0_[0xf78]; signed char unknown_f78_[4]; unsigned char unknown_f7c_; };
struct Struct_ov000_0217e558_4 { int unknown_0_; unsigned int unknown_4_0_ : 12; unsigned int unknown_5_4_ : 20; unsigned int unknown_8_; };
struct Struct_ov000_0217e558_5 {
    unsigned char unknown_0_[0x10];
    signed char unknown_10_[8];
    signed char windowStackTop_18_;
    unsigned char unknown_19_[4];
    signed char enemyTargetSlot_1d_;
    unsigned char unknown_1e_[8];
    unsigned short actionId_26_;
    unsigned char unknown_28_[6];
    signed char targetMemberIndex_2e_;
    signed char inline_ov000_0217e558() const { return enemyTargetSlot_1d_; }
    signed char inline_ov000_0217e558_2() const { return targetMemberIndex_2e_; }
    int inline_ov000_0217e558_3(int arg0) { return enemyTargetSlot_1d_ = arg0; }
    int inline_ov000_0217e558_4(int arg0) { return targetMemberIndex_2e_ = arg0; }
};
struct Struct_ov000_0217e558 {
    unsigned char unknown_0_[0x10];
    union {
        short unknown_10_[8];
        struct { unsigned char unknown1_10_[0xc]; unsigned char unknown_1c_; };
    };
    unsigned char unknown_20_[0x188 - 0x20];
    union { Struct_0205c570 unknown_0_; TextWindowManager_0205def8 unknown1_0_; TextWindowManager_0205d81c unknown2_0_; } unknown_188_;
    unsigned char unknown_954_[2];
    unsigned char unknown_956_;
#if defined(jpn)
    unsigned char unknown_957_[0x1f98 - 0x957];
#else
    unsigned char unknown1_957_[0x1d60 - 0x957];
#endif
    signed char unknown_1d60_[8];
    signed char unknown_1d68_;
    unsigned char unknown_1d69_[4];
    signed char unknown_1d6d_;
    unsigned char unknown_1d6e_[4];
    unsigned short unknown_1d72_;
    unsigned char unknown_1d74_[5];
    unsigned char unknown_1d79_;
};
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" GameResources* GetResources_0200fb8c(int*);
extern "C" Struct_ov000_0217e558_2* func_ov017_021b8468(void*);
extern "C" int IsBattleMenuConfirmPressed_ov000_0217c594(Struct_ov000_0217e558*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" Struct_ov000_0217e558_5* FindPartyMemberPanel_ov000_02161318(Struct_ov000_0217e558*, int);
extern "C" void RefreshPartyMemberPanelCommandText_ov000_02170db0(Struct_ov000_0217e558_5*);

extern "C" Struct_ov000_0217e558_4* FindActionData_02079e2c(char*, int);
extern "C" void func_ov000_02175b54(Struct_ov000_0217e558*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(Struct_ov000_0217e558*, int, int, int, int, int);
extern "C" int GetSelectedMemberPanel_ov000_0217f8c0(Struct_ov000_021735d0_3*);
extern "C" void OpenPanelMenu_ov000_02176634(Struct_ov000_0217e558*, int, int, int, int);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern int data_ov000_02184294[3];
#if defined(jpn)
#define G02184294(i) data_ov000_02184294[(i) + 1]
#define PTR3718(d) (*(void**)((char*)(d) + 0x3508))
#else
#define G02184294(i) data_ov000_02184294[i]
#define PTR3718(d) ((d)->unknown_ptr_3718)
#endif

// USA: func_ov000_0217e558
extern "C" ARM void func_ov000_0217e558(Struct_ov000_0217e558* arg0, int arg1, int arg2) {
    arg0->unknown_1d72_ |= 0x100;
    arg0->unknown_1d6d_ = GetCursorIndex_0205d794(&arg0->unknown_188_.unknown_0_);
    SetTextWindowVisible_0205def8(&arg0->unknown_188_.unknown1_0_, 1, 0x18);
    SetTextWindowPalette_0205deb4(&arg0->unknown_188_.unknown2_0_, 0x18, 0);
    GameState* var0 = GameState::GetInstance();
    GameResources* var1 = GetResources_0200fb8c((int*)var0);
    if (func_ov017_021b8468(PTR3718(var1))->unknown_7712_ != -1 || !IsBattleMenuConfirmPressed_ov000_0217c594(arg0, 5)) return;
    arg0->unknown_956_ = 0;
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    if ((unsigned short)arg0->unknown_10_[arg0->unknown_1d6d_] == 0) {
        arg0->unknown_1d68_++;
        arg0->unknown_1d60_[arg0->unknown_1d68_] = 100;
        Struct_ov000_0217e558_3* var2 = (Struct_ov000_0217e558_3*)GetParty_02010828(var0);
        unsigned char var3 = var2->unknown_f7c_;
        for (unsigned char var4 = 0; var4 < var3; var4++) {
            Struct_ov000_0217e558_5* var5 = FindPartyMemberPanel_ov000_02161318(arg0, var2->unknown_f78_[var4]);
            if (var5) {
                var5->inline_ov000_0217e558_3(var5->inline_ov000_0217e558());
                var5->actionId_26_ = 0;
                var5->inline_ov000_0217e558_4(var5->inline_ov000_0217e558_2());
                var5->unknown_10_[var5->windowStackTop_18_] = 100;
                RefreshPartyMemberPanelCommandText_ov000_02170db0(var5);
            }
        }
    } else {
        ActionTables_02108e10* var6 = GetActionTables_020797dc();
        if (!var6) return;
        Struct_ov000_0217e558_4* var7 = FindActionData_02079e2c((char*)var6, arg0->unknown_10_[arg0->unknown_1d6d_]);
        if (!var7) return;
        func_ov000_02175b54(arg0);
        GameState* var8 = GameState::GetInstance();
        Struct_ov000_0217e558_3* var9 = (Struct_ov000_0217e558_3*)GetParty_02010828(var8);
        Struct_ov000_0217e558_5* var10 = FindPartyMemberPanel_ov000_02161318(arg0, GetProtagonistObjectIndex_020100a8(var8));
        if (!var10) return;
        switch (arg0->unknown_1d60_[arg0->unknown_1d68_]) {
        case 14: arg0->unknown_1d60_[arg0->unknown_1d68_] = 25; arg0->unknown_1d79_ = 0; break;
        case 18:
        case 19: arg0->unknown_1d60_[arg0->unknown_1d68_] = 100; break;
        }
        signed char var11 = -1;
        int var12 = var11;
        unsigned int var13 = (var7->unknown_8_ << 22) >> 30;
        if (var13 == 1) var11 = var10->enemyTargetSlot_1d_;
        if (var13 == 2) var12 = var10->targetMemberIndex_2e_;
        unsigned char var14 = var9->unknown_f7c_;
        for (unsigned char var15 = 0; var15 < var14; var15++) {
            Struct_ov000_0217e558_5* var16 = FindPartyMemberPanel_ov000_02161318(arg0, var9->unknown_f78_[var15]);
            if (var16) {
                var16->enemyTargetSlot_1d_ = var11;
                var16->actionId_26_ = var7->unknown_4_0_;
                var16->targetMemberIndex_2e_ = var12;
                var16->unknown_10_[var16->windowStackTop_18_] = arg0->unknown_1d60_[arg0->unknown_1d68_];
                RefreshPartyMemberPanelCommandText_ov000_02170db0(var16);
            }
        }
    }
    if (arg0->unknown_1d60_[arg0->unknown_1d68_] != 25) return;
    RebuildBattleMenuWindowText_ov000_02176e3c(arg0, 0, 23, G02184294(1), G02184294(0), 1);
    arg0->unknown_1c_ = 0;
    int var17 = GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)arg0);
    OpenPanelMenu_ov000_02176634(arg0, var17, 25, arg1, arg2);
}
