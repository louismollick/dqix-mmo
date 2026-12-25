#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2 {
    char unknown_0_[0x98];
    void* pBGLayers_98_;
    void* pTextWindows_9c_;
    char unknown_a0_[0x12];
    unsigned char bgLayerCount_b2_;
    unsigned char unknown_b3_;
    unsigned char textWindowCount_b4_;
};
struct Struct_0205c570;
struct StringListEntry_02072a68 { short id_0_; void* pText_4_; };
struct StringList_02072a68_2 { StringListEntry_02072a68* unknown_0_; short capacity_4_; };
struct SoundEffectManager_02108760;
struct ProfileMenu_ov012_02186a7c;
struct Struct_ov012_02186c1c_3 {
    char unknown_0_[4];
    unsigned int unknown_4_0_ : 9;
    int unknown_5_1_ : 10;
    unsigned int unknown_6_3_ : 13;
};
struct Struct_01ff8b48_9 {
    char unknown_0_[0x569c];
    Struct_ov012_02186c1c_3 unknown_569c_;
};
struct Struct_ov012_02185ab8 {
    char unknown_0_[0xac];
    TextWindowManager_0205de24_2 unknown_ac_;
    char unknown_164_[0x133c - 0x164];
    StringList_02072a68_2 unknown_133c_;
    char unknown_1344_[0x1370 - 0x1344];
    unsigned char unknown_1370_;
    unsigned char unknown_1371_;
    char unknown_1372_[0x13a0 - 0x1372];
    unsigned char unknown_13a0_;
    char unknown_13a1_[0x13c4 - 0x13a1];
    unsigned short unknown_13c4_0_ : 5;
    unsigned short unknown_13c4_5_ : 11;
    char unknown_13c6_[0x13d8 - 0x13c6];
    int unknown_13d8_;
    char unknown_13dc_[0x1440 - 0x13dc];
    char unknown_1440_[0x40];
};

static inline Struct_ov012_02186c1c_3* inline_ov012_02186c1c_2(GameState* arg0) {
    Struct_01ff8b48_9* var0 = (Struct_01ff8b48_9*)arg0;
    return &var0->unknown_569c_;
}
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2*, unsigned char, unsigned char);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void OpenProfileLocationCategoryWindow_ov012_021898bc(char*);
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(ProfileMenu_ov012_02186a7c*);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(Struct_ov012_02185ab8*);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(Struct_ov012_02185ab8*);
extern "C" void func_ov012_0218adac(Struct_ov012_02185ab8*, int, int, int);
extern "C" void CloseProfileChoiceWindows_ov012_0218930c(Struct_ov012_02185ab8*, int);

// USA: func_ov012_02186c1c
extern "C" ARM void func_ov012_02186c1c(Struct_ov012_02185ab8* arg0) {
    if (arg0->unknown_1370_ == 0) {
        arg0->unknown_13a0_ = 0;
        int var5 = inline_ov012_02186c1c_2(GameState::GetInstance())->unknown_5_1_;
        int var6;
        if (var5 < 100) var6 = 2;
        else if (var5 < 200) var6 = 0;
        else if (var5 == 300) var6 = 3;
        else if (var5 < 300) var6 = 1;
        else {
            var6 = 0;
            switch (var5) {
            case 310:
                var6 = 0;
                break;
            }
        }
        arg0->unknown_13d8_ = var6;
        SetNextTextWindowBGLayer_0205de24(&arg0->unknown_ac_, 0, 3);
        ConfigureProfileMenuCursors_ov023_021e6e60(arg0);
        OpenProfileLocationCategoryWindow_ov012_021898bc((char*)arg0);
        arg0->unknown_1370_++;
        return;
    }
    if (arg0->unknown_1370_ != 1) return;
    arg0->unknown_13a0_ = 1;
    arg0->unknown_13d8_ = GetCursorIndex_0205d794((Struct_0205c570*)&arg0->unknown_ac_);
    if (IsProfileMenuConfirmPressed_ov023_021e6de4(arg0)) {
        int var7 = 1;
        switch (arg0->unknown_13d8_) {
        case 0:
            arg0->unknown_1371_ = 3;
            arg0->unknown_1370_ = 0;
            break;
        case 1:
            arg0->unknown_1371_ = 4;
            arg0->unknown_1370_ = 0;
            break;
        case 2:
            if (arg0->unknown_13c4_0_) {
                arg0->unknown_1371_ = 5;
                arg0->unknown_1370_ = 0;
            } else var7 = 0;
            break;
        case 3: {
            GameState* var8 = GameState::GetInstance();
            const char* var9 = (const char*)FindStringInList_02072a68(&arg0->unknown_133c_, 0x6d);
            inline_ov012_02186c1c_2(var8)->unknown_5_1_ = 300;
            memset(arg0->unknown_1440_, 0, sizeof(arg0->unknown_1440_));
            int var10 = strlen(var9);
            memcpy(arg0->unknown_1440_, var9, var10);
            func_ov012_0218adac(arg0, 0, -1, 0);
            CloseProfileChoiceWindows_ov012_0218930c(arg0, var7);
            break;
        }
        }
        if (!var7) return;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    } else {
        if (!IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)arg0)) return;
        CloseProfileChoiceWindows_ov012_0218930c(arg0, 1);
    }
}
