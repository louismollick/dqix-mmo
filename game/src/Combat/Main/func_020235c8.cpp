#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020235c8_2497 = 0x915, Enum_020235c8_2711 = 0x9cb, Enum_020235c8_3276 = 0xa6c };
#else
enum { Enum_020235c8_2497 = 0x9c1, Enum_020235c8_2711 = 0xa97, Enum_020235c8_3276 = 0xccc };
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

extern "C" void* func_020d6c00(void);

struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);

extern "C" void func_02026ebc(void* arg0);
extern "C" void func_02027100(unsigned char* arg0);

extern "C" {
    void func_0202720c(void* arg0);
    void DrawWorldMap_02025f28(void* subScreenDisplay);
    void func_02024000(void* arg0);
    void DrawMapNamePlate_0202427c(void* subScreenDisplay);
    void DrawScrollingMinimap_02024518(void* subScreenDisplay);
    void DrawFixedMinimap_02024e78(void* subScreenDisplay);
    void DrawVerticallyCenteredMinimap_020251bc(void* subScreenDisplay);
    void DrawVerticallyScrollingMinimap_0202555c(void* subScreenDisplay);
    void DrawSideViewMinimap_02025b0c(void* subScreenDisplay);
    void func_020276dc(void* arg0);
    void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
}

struct Struct_020235c8 {
    char unknown_0_[Enum_020235c8_3276];
    unsigned int unknown_ccc_0_ : 1;
    signed int isPartyColorReloadRequested_ccc_1_ : 1;
    unsigned int unknown_ccc_2_ : 30;
};

struct Struct_0202343c_3 {
    char unknown_0_[0x14];
    int scrollMode_14_;
    char unknown_18_[Enum_020235c8_2497 - 0x18];
    unsigned char mode_9c1_;
    char unknown_9c2_[Enum_020235c8_2711 - (Enum_020235c8_2497 + 1)];
    unsigned char partyPanelFlags_a97_;
};

// USA: DrawMapDisplay_020235c8
extern "C" ARM void DrawMapDisplay_020235c8(struct Struct_0202343c_3* subScreenDisplay) {
    GameState* gameState = GameState::GetInstance();

    if (func_02046708((struct GlobalFlags_02012de8*)func_020d6c00(), 0x41)) {
        return;
    }

    unsigned char mode = subScreenDisplay->mode_9c1_;
    switch (mode) {
    case 1:
        func_0202720c(subScreenDisplay);
        break;
    case 4:
        DrawWorldMap_02025f28(subScreenDisplay);
        break;
    default:
        func_02024000(subScreenDisplay);
        DrawMapNamePlate_0202427c(subScreenDisplay);
        func_02026ebc(subScreenDisplay);
        switch (subScreenDisplay->scrollMode_14_) {
        case 0:
            DrawScrollingMinimap_02024518(subScreenDisplay);
            break;
        case 1:
            DrawFixedMinimap_02024e78(subScreenDisplay);
            break;
        case 2:
            DrawVerticallyCenteredMinimap_020251bc(subScreenDisplay);
            break;
        case 3:
            DrawVerticallyScrollingMinimap_0202555c(subScreenDisplay);
            break;
        case 4:
            DrawSideViewMinimap_02025b0c(subScreenDisplay);
            break;
        }
        break;
    }

    func_020276dc(subScreenDisplay);
    if (!(subScreenDisplay->partyPanelFlags_a97_ & 1)) {
        func_02027100((unsigned char*)subScreenDisplay);
    }

    if (((struct Struct_020235c8*)((char*)gameState + 0x5000))->isPartyColorReloadRequested_ccc_1_) {
        LoadPartyMemberColors_020dc7e8(6, 6 - 7);
        LoadPartyMemberColors_020dc7e8(7, 7 - 8);
    }
}
