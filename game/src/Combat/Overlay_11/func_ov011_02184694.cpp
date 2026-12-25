#define R(j,u) (u)
#include <globaldefs.h>
#include "Resource/GameResources.h"


extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
struct GameResources;
void SetBrightness(GameResources*, int, int);
extern "C" void RunMenuScript_ov011_021848a8(void* menu);
struct Struct_ov011_02184694_2;
extern "C" void func_ov011_02184a84(struct Struct_ov011_02184694_2* arg0);
extern "C" void RunMenuMessageChoice_ov011_02184ae4(void* menu);
extern "C" void UpdateMenuObjects_ov023_021f68dc(void* objectList, void* menu);
int IsBrightnessTransitionActive(GameResources*);
extern "C" void func_ov011_02184770(void* arg0);

struct Menu_ov011_02184694 {
    char unknown_0_[0x1cc];
    unsigned char isFinished_1cc_;
    unsigned char isHostDisconnected_1cd_;
};

// USA: UpdateMenu_ov011_02184694
extern "C" ARM int UpdateMenu_ov011_02184694(Menu_ov011_02184694* menu) {
    int resources = (int)GetGameResources();
    func_0202ae18();
    if (menu->isHostDisconnected_1cd_ == 0) {
        int isHostDisconnected = IsLocalWirelessHostDisconnected_ov017_021959b4();
        if (isHostDisconnected) {
            menu->isHostDisconnected_1cd_ = 1;
            if (resources) {
                SetBrightness((GameResources*)resources, -16, 10);
            }
        }
        RunMenuScript_ov011_021848a8(menu);
        func_ov011_02184a84((struct Struct_ov011_02184694_2*)menu);
        RunMenuMessageChoice_ov011_02184ae4(menu);
        UpdateMenuObjects_ov023_021f68dc((char*)menu + 0x118, menu);
    } else if (resources != 0 && !IsBrightnessTransitionActive((GameResources*)resources)) {
        func_ov011_02184770(menu);
        menu->isFinished_1cc_ = 1;
    }
    return menu->isFinished_1cc_ == 0;
}
