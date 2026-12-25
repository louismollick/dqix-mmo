#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

extern "C" void DrawItemInfoPanelRecipeFrame_ov023_021dd404(void* panel);
extern "C" void DrawItemInfoPanelIngredients_ov023_021dd344(void* panel);
extern "C" void func_ov023_021dcd78(void* arg0);

struct Struct_ov006_021570fc {
    unsigned char unknown_0_[LOW_REGION(0x1054, 0x1258)];
    unsigned short flags_1258_;
};

// USA: SetKrakPotRecipeShown_ov006_021570fc
extern "C" ARM int SetKrakPotRecipeShown_ov006_021570fc(struct Struct_ov006_021570fc* krakPotMainScreen, int isRecipeShown) {
    int isAlreadyShown = (krakPotMainScreen->flags_1258_ & 0x800) != 0;
    if (isRecipeShown) {
        krakPotMainScreen->flags_1258_ |= 0x800;
    } else {
        krakPotMainScreen->flags_1258_ &= ~0x800;
    }
    if (!isAlreadyShown && isRecipeShown) {
        DrawItemInfoPanelRecipeFrame_ov023_021dd404((char*)krakPotMainScreen + LOW_REGION(0x164, 0x2e4) + 0x800);
        DrawItemInfoPanelIngredients_ov023_021dd344((char*)krakPotMainScreen + LOW_REGION(0x164, 0x2e4) + 0x800);
    }
    if (isAlreadyShown && !isRecipeShown) {
        func_ov023_021dcd78((char*)krakPotMainScreen + LOW_REGION(0x164, 0x2e4) + 0x800);
    }
    return isAlreadyShown;
}
