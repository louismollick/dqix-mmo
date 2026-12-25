#include <globaldefs.h>

struct MenuLayout_0207fdf0_2;
struct SoundEffectManager_02108760;
struct KeyRepeat_02081f20_2;

extern "C" void CloseMenuLayoutWindowsExcept_0207fdf0(struct MenuLayout_0207fdf0_2* menuLayout, int windowId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int func_ov003_02175f90(void* arg0);
extern "C" void ShowShopSellFirstItems_ov003_02177938(void* shop);
extern "C" void CloseShopItemInfoPanel_ov003_021749c0(char* shop);
extern "C" int IsShopConfirmPressed_ov003_021765b4(void* shop);
extern "C" int IsShopCancelPressed_ov003_021766e8(void* shop);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: func_ov003_0217b214
#if defined(jpn)
extern "C" ARM void func_ov003_0217b214(char* arg0) {
    void* var0 = *(void**)(arg0 + 0x818);
    int var1 = *(unsigned char*)(arg0 + 0xf00 + 0xbb);

    if (var1 == 0) {
        *(short*)(arg0 + 0xf00 + 0x90) = 0;
        *(short*)(arg0 + 0xf00 + 0x92) = 0;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var0, 0);
        (*(unsigned char*)(arg0 + 0xf00 + 0xbb))++;
        return;
    }

    if (var1 == 1) {
        OpenMenuLayoutWindow_020813ec(var0, 0x15);
        *(short*)(arg0 + 0xf00 + 0x7a) = 0x1d;
        if (*(short*)(arg0 + 0xf00 + 0x8e) < 0) {
            *(short*)(arg0 + 0xf00 + 0x8e) = GetMenuLayoutWindowFirstSelectableTextId_02080468(var0, *(short*)(arg0 + 0xf00 + 0x7a));
        }
        *(short*)((char*)var0 + 0x2a) = *(short*)(arg0 + 0xf00 + 0x8e);
        SetMenuLayoutWindowPalette_02080c68(var0, *(short*)(arg0 + 0xf00 + 0x7a), 0);
        OpenMenuLayoutWindow_020813ec(var0, *(short*)(arg0 + 0xf00 + 0x7a));
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(arg0 + 0x808));
        *(void**)(arg0 + 0xf74) = 0;
        (*(unsigned char*)(arg0 + 0xf00 + 0xbb))++;
        ShowShopSellFirstItems_ov003_02177938(arg0);
        CloseShopItemInfoPanel_ov003_021749c0(arg0);
        return;
    }

    if (var1 == 2) {
        *(void**)(arg0 + 0xf74) = arg0 + 0xf00 + 0x8e;
        ShowShopSellFirstItems_ov003_02177938(arg0);
        SetMenuLayoutWindowPalette_02080c68(var0, 0x15, 1);
        if (IsShopConfirmPressed_ov003_021765b4(arg0)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(arg0 + 0x808));
            *(void**)(arg0 + 0xf74) = 0;
            if (func_ov003_02175f90(arg0) == 0) {
                *(short*)(arg0 + 0xf00 + 0xb2) = 0x24;
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var0, 0);
                *(unsigned char*)(arg0 + 0xf00 + 0xbb) = 0;
                *(unsigned short*)(arg0 + 0xf00 + 0xc2) |= 0x20;
                return;
            }
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var0, 0);
            *(unsigned char*)(arg0 + 0xf00 + 0xba) = 8;
            *(unsigned char*)(arg0 + 0xf00 + 0xbb) = 0;
            SetMenuLayoutWindowPalette_02080c68(var0, *(short*)(arg0 + 0xf00 + 0x7a), 1);
            *(short*)(arg0 + 0xf00 + 0x78) = *(short*)(arg0 + 0xf00 + 0x7a);
            *(short*)(arg0 + 0xf00 + 0x8a) = -1;
            *(short*)(arg0 + 0xf00 + 0xb6) = 1;
            return;
        }
        if (IsShopCancelPressed_ov003_021766e8(arg0)) {
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var0, 0);
            *(unsigned char*)(arg0 + 0xf00 + 0xba) = 3;
            *(unsigned char*)(arg0 + 0xf00 + 0xbb) = 0;
        }
    }
}
#else
extern "C" ARM void func_ov003_0217b214(char* arg0) {
    void* var2 = *(void**)(arg0 + 0x89c);
    int var3 = *(unsigned char*)(arg0 + 0x1000 + 0x3f);

    if (var3 == 0) {
        *(short*)(arg0 + 0x1000 + 0x14) = 0;
        *(short*)(arg0 + 0x1000 + 0x16) = 0;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var2, 0);
        (*(unsigned char*)(arg0 + 0x1000 + 0x3f))++;
        return;
    }

    if (var3 == 1) {
        OpenMenuLayoutWindow_020813ec(var2, 0x15);
        *(short*)(arg0 + 0xf00 + 0xfe) = 0x1d;
        if (*(short*)(arg0 + 0x1000 + 0x12) < 0) {
            *(short*)(arg0 + 0x1000 + 0x12) = GetMenuLayoutWindowFirstSelectableTextId_02080468(var2, *(short*)(arg0 + 0xf00 + 0xfe));
        }
        *(short*)((char*)var2 + 0x36) = *(short*)(arg0 + 0x1000 + 0x12);
        SetMenuLayoutWindowPalette_02080c68(var2, *(short*)(arg0 + 0xf00 + 0xfe), 0);
        OpenMenuLayoutWindow_020813ec(var2, *(short*)(arg0 + 0xf00 + 0xfe));
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(arg0 + 0x88c));
        *(void**)(arg0 + 0xff8) = 0;
        (*(unsigned char*)(arg0 + 0x1000 + 0x3f))++;
        ShowShopSellFirstItems_ov003_02177938(arg0);
        CloseShopItemInfoPanel_ov003_021749c0(arg0);
        return;
    }

    if (var3 == 2) {
        *(void**)(arg0 + 0xff8) = arg0 + 0x1000 + 0x12;
        ShowShopSellFirstItems_ov003_02177938(arg0);
        SetMenuLayoutWindowPalette_02080c68(var2, 0x15, 1);
        if (IsShopConfirmPressed_ov003_021765b4(arg0)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(arg0 + 0x88c));
            *(void**)(arg0 + 0xff8) = 0;
            if (func_ov003_02175f90(arg0) == 0) {
                *(short*)(arg0 + 0x1000 + 0x36) = 0x24;
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var2, 0);
                *(unsigned char*)(arg0 + 0x1000 + 0x3f) = 0;
                *(unsigned short*)(arg0 + 0x1000 + 0x46) |= 0x20;
                return;
            }
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var2, 0);
            *(unsigned char*)(arg0 + 0x1000 + 0x3e) = 8;
            *(unsigned char*)(arg0 + 0x1000 + 0x3f) = 0;
            SetMenuLayoutWindowPalette_02080c68(var2, *(short*)(arg0 + 0xf00 + 0xfe), 1);
            *(short*)(arg0 + 0xf00 + 0xfc) = *(short*)(arg0 + 0xf00 + 0xfe);
            *(short*)(arg0 + 0x1000 + 0xe) = -1;
            *(short*)(arg0 + 0x1000 + 0x3a) = 1;
            return;
        }
        if (IsShopCancelPressed_ov003_021766e8(arg0)) {
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)var2, 0);
            *(unsigned char*)(arg0 + 0x1000 + 0x3e) = 3;
            *(unsigned char*)(arg0 + 0x1000 + 0x3f) = 0;
            *(void**)(arg0 + 0xff8) = 0;
        }
    }
}
#endif
