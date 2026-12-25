#if defined(jpn)
#define R(j,u) (j)
#define data_ov006_0215ffb4 data_ov006_02161318
#define data_ov006_0215ffc0 data_ov006_0216131b
#define data_ov006_0215ffc4 data_ov006_02161328
#define data_ov006_0215ffca data_ov006_02161336
#define data_ov006_0215ffe2 data_ov006_0216132e
#define data_ov006_0215fff4 data_ov006_02161346
#define func_ov006_021547c8 func_ov006_02155f30
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

struct MenuLayout_0207fdcc_2;
struct SoundEffectManager_02108760;

struct Struct_ov006_02154614 {
    char unknown_0_[R(0x1054, 0x1258)];
    unsigned short flags_1258_;
};

struct KrakPotMenu_ov006_02157a60 {
    char unknown_0_[R(8, 0x10)];
    Struct_ov006_02154614* unknown_10_;
    MenuLayout_0207fdcc_2* unknown_14_;
    char unknown_18_[0x2c];
    short* pCursorTextId_44_;
    char unknown_48_[0xb8];
    char unknown_100_[R(0x286, 0x27e)];
    short messageId_37e_;
    char unknown_380_[0xc];
    unsigned char unknown_38c_[3];
    unsigned char state_38f_;
    unsigned char step_390_;
    unsigned char unknown_391_;
    unsigned char messageStep_392_;
    unsigned char touchRepeatTimer_393_;
    unsigned short unknown_394_;
};

extern "C" short FindTouchedLayoutGroup_ov023_021e29d0(void* layout);
extern "C" void DrawIngredientListPage_ov006_0215f4dc(KrakPotMenu_ov006_02157a60* menu);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void SetKrakPotRecipeShown_ov006_021570fc(Struct_ov006_02154614* krakPotMainScreen, int isRecipeShown);
extern "C" unsigned char PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateKrakPotIngredientListButtons_ov006_021595b4
extern "C" ARM int UpdateKrakPotIngredientListButtons_ov006_021595b4(KrakPotMenu_ov006_02157a60* menu) {
    short touchedGroupId = FindTouchedLayoutGroup_ov023_021e29d0(menu->unknown_100_);
    int isAlchemisePressed = touchedGroupId == 0x78 ? 1 : 0;
    int isHideIngredientsTouched = touchedGroupId == 0x25 ? 1 : 0;
    if (menu->unknown_38c_[0] > 1 || menu->unknown_38c_[1] >= 1) {
        isAlchemisePressed = (isAlchemisePressed | g_keyManager.TestKeysPressed(0x400)) ? 1 : 0;
        if (isAlchemisePressed) {
            menu->pCursorTextId_44_ = 0;
            menu->state_38f_ = 7;
            menu->step_390_ = 6;
            DrawIngredientListPage_ov006_0215f4dc(menu);
            SetMenuLayoutWindowCursorMark_02081ea4(menu->unknown_14_, 0x10, 1);
            menu->unknown_394_ &= ~0x10;
            menu->unknown_394_ |= 0x20;
            menu->messageId_37e_ = 0xa;
            menu->messageStep_392_ = 0;
            return 1;
        }
    }
    if (isAlchemisePressed)
        return 1;
    if (menu->unknown_394_ & 0x10) {
        if (g_keyManager.TestKeysPressed(0x300) || isHideIngredientsTouched) {
            Struct_ov006_02154614* krakPotMainScreen = menu->unknown_10_;
            SetKrakPotRecipeShown_ov006_021570fc(krakPotMainScreen, (krakPotMainScreen->flags_1258_ & 0x800) ? 0 : 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            return 1;
        }
    }
    return 0;
}
