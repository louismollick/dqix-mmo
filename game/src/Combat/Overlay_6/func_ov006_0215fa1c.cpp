#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_0215fa1c_20 = 0xc, Enum_ov006_0215fa1c_116 = 0x6c, Enum_ov006_0215fa1c_4 = 2 };
#else
enum { Enum_ov006_0215fa1c_20 = 0x14, Enum_ov006_0215fa1c_116 = 0x74, Enum_ov006_0215fa1c_4 = 4 };
#endif

struct MenuLayout_02080fa8;
struct MenuLayout_02081164;
struct Struct_ov006_0215fa1c {
    char unknown_0_[Enum_ov006_0215fa1c_20];
    MenuLayout_02080fa8* pMenuLayout_14_;
    char unknown_18_[Enum_ov006_0215fa1c_116-Enum_ov006_0215fa1c_20-4];
    int recipeBook_74_;
    char unknown_78_[0x366-Enum_ov006_0215fa1c_116-4];
    short recipeCategoryTextId_366_;
    char unknown_368_[0x38f-0x368];
    unsigned char state_38f_;
};
extern "C" void HideMenuLayoutWindowTexts_02080b54(void*, int);
extern "C" void ShowMenuLayoutText_02080b40(void*, int);
extern "C" void SetMenuLayoutTextStringId_0208103c(void*, int, int);
extern "C" void SetMenuLayoutTextValue_02080fa8(MenuLayout_02080fa8*, int, int);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164*, int, int);
extern "C" void func_020806d8(void*, int, int, int, int);
extern "C" int UpdateAlchenomiconCount_ov006_02154138(int*);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);

// USA: OpenAlchenomiconTitle_ov006_0215fa1c
extern "C" ARM void OpenAlchenomiconTitle_ov006_0215fa1c(Struct_ov006_0215fa1c* menu, int isCompletionShown) {
    MenuLayout_02080fa8* menuLayout = menu->pMenuLayout_14_;
    HideMenuLayoutWindowTexts_02080b54(menuLayout, 0xd);
    ShowMenuLayoutText_02080b40(menuLayout, 0x56);
    SetMenuLayoutTextStringId_0208103c(menu->pMenuLayout_14_, 0x56, 0x2b);
    if (menu->state_38f_ != 10 && menu->state_38f_ != 3) {
        int textStringId = 0x2c;
        if (!isCompletionShown) {
            switch (menu->recipeCategoryTextId_366_) {
            case 0x25: textStringId = 0x12; break;
            case 0x26: textStringId = 0x13; break;
            }
        }
        SetMenuLayoutTextStringId_0208103c(menuLayout, 0x57, textStringId);
        ShowMenuLayoutText_02080b40(menuLayout, 0x57);
        func_020806d8(menuLayout, 0xd, 0x57, 1, Enum_ov006_0215fa1c_4);
        if (isCompletionShown) {
            unsigned int madeRecipeCount = (unsigned short)UpdateAlchenomiconCount_ov006_02154138(&menu->recipeBook_74_);
            float completion = (float)madeRecipeCount / 448.0f;
            completion *= 10000.0f;
            int completionHundredths = (int)completion;
            int completionPercent = (completionHundredths - completionHundredths % 100) / 100;
            if (madeRecipeCount && completionPercent <= 0) completionPercent = 1;
            if (completionPercent > 100) completionPercent = 100;
            SetMenuLayoutTextValue_02080fa8(menuLayout, 0x58, completionPercent);
            ShowMenuLayoutText_02080b40(menuLayout, 0x58);
            SetMenuLayoutTextStringId_0208103c(menu->pMenuLayout_14_, 0x56, 0x2e);
        }
    }
    SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menuLayout, 0xd, 1);
    OpenMenuLayoutWindow_020813ec(menuLayout, 0xd);
}
