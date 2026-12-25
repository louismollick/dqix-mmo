#include <globaldefs.h>
#include "Resource/Brightness.h"

struct Struct_ov004_02164670;
extern "C" int GetMessageWindow_020421a0(void);
extern char* gTreasureMapScreen_ov004_02171010;
struct Struct_ov004_021652e8 {
#if defined(jpn)
    unsigned char unknown_0_[0x19f4];
#else
    unsigned char unknown1_0_[0x18f4];
#endif
    unsigned char mapCount_18f4_;
    unsigned char unknown_18f5_;
    short unknown_18f6_;
    short unknown_18f8_;
    unsigned char unknown_18fa_[2];
    unsigned char isInfoTextHidden_18fc_;
};
extern "C" void SetTreasureMapInfoTextShown_02026420(unsigned char* display, unsigned char isShown);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" int UpdateTreasureMapInfoTextLabels_ov004_021651c8(void* menu);

#if defined(jpn)
enum { Enum_ov004_021652e8_2456 = 0x868, Enum_ov004_021652e8_1744 = 0x4c0 };
// USA: ToggleTreasureMapInfoText_ov004_021652e8
extern "C" ARM int func_ov004_02165b78(void* menu) {
#else
enum { Enum_ov004_021652e8_2456 = 0x998, Enum_ov004_021652e8_1744 = 0x6d0 };
// USA: ToggleTreasureMapInfoText_ov004_021652e8
extern "C" ARM int ToggleTreasureMapInfoText_ov004_021652e8(void* menu) {
#endif
    struct Struct_ov004_02164670* gameResources = (struct Struct_ov004_02164670*)GetGameResources();
    if (!IsBrightnessZero((GameResources*)gameResources, false) || !IsBrightnessZero((GameResources*)gameResources, true)) return 0;
    if (*(void**)((char*)GetMessageWindow_020421a0() + Enum_ov004_021652e8_2456) != NULL) return 0;

    {
        Struct_ov004_021652e8* screen = (Struct_ov004_021652e8*)gTreasureMapScreen_ov004_02171010;
        unsigned char var2 = screen->mapCount_18f4_;
        if (var2 == 0) return 0;

        unsigned char* infoTextHiddenFlag = &screen->isInfoTextHidden_18fc_;
        var2 = screen->isInfoTextHidden_18fc_;
        if (var2 == 0) {
            *infoTextHiddenFlag = 1;
        } else if (var2 == 1) {
            *infoTextHiddenFlag = 0;
        }

        unsigned char* display = *(unsigned char**)((char*)GetGameResources() + 0x3000 + Enum_ov004_021652e8_1744);
        unsigned char isInfoTextHidden = ((Struct_ov004_021652e8*)gTreasureMapScreen_ov004_02171010)->isInfoTextHidden_18fc_;
        if (isInfoTextHidden == 1) {
            SetTreasureMapInfoTextShown_02026420(display, 0);
        } else if (isInfoTextHidden == 0) {
            SetTreasureMapInfoTextShown_02026420(display, 1);
        }

        UpdateTreasureMapInfoTextLabels_ov004_021651c8(menu);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        return 0;
    }
}
