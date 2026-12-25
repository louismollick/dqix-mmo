#include <globaldefs.h>

extern "C" void* func_ov004_02168aa0(void* arg0, int arg1);
extern "C" void SetMenuSpritePaletteIndex_ov023_021fb274(void* menuSprite, int paletteIndex);
struct Menu_ov004_02158dcc;
extern "C" void SetActiveMenuGrid_ov011_021849e0(struct Menu_ov004_02158dcc* menu, unsigned short gridId);
extern "C" void RefreshPalsList_ov004_0216920c(void* menu);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

#if defined(jpn)
struct Struct_ov004_0216986c { char unknown_0_[0x20]; unsigned char isPalsListShown_1a0_; };
#else
struct Struct_ov004_0216986c { char unknown_0_[0x1a0]; unsigned char isPalsListShown_1a0_; };
#endif
extern Struct_ov004_0216986c* gPalsMenu_ov004_02171030;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: func_ov004_0216986c
extern "C" ARM int func_ov004_0216986c(void* arg0) {
    void* var0 = func_ov004_02168aa0(arg0, 0x1e);
    if (!var0) {
        return 0;
    }
    SetMenuSpritePaletteIndex_ov023_021fb274(var0, 2);
    SetActiveMenuGrid_ov011_021849e0((struct Menu_ov004_02158dcc*)arg0, 0x64);
    RefreshPalsList_ov004_0216920c(arg0);
    QueueMenuScriptEntry_ov011_021848a0(arg0, 0x46);
    if (gPalsMenu_ov004_02171030->isPalsListShown_1a0_ == 0) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    }
    gPalsMenu_ov004_02171030->isPalsListShown_1a0_ = 1;
    return 0;
}
