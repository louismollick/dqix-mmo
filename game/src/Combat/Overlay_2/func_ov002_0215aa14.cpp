#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void func_0203970c(void* arg0, int arg1, int arg2);

#if defined(jpn)
#define SUB_BASE_0215aa14 0x1b00
struct Struct_ov002_0215aa14 { char unknown_0_[0x40]; signed char trick_7c_; };
#else
#define SUB_BASE_0215aa14 0x1c00
struct Struct_ov002_0215aa14 { char unknown_0_[0x7c]; signed char trick_7c_; };
#endif

// USA: SavePartyTrickSlots_ov002_0215aa14
extern "C" ARM void SavePartyTrickSlots_ov002_0215aa14(char* menu) {
    GameObject* protagonist = GameState::GetInstance()->GetProtagonist();
    if (!protagonist) return;
    for (int i = 0; i < 7; i++) {
        struct Struct_ov002_0215aa14* trickSlot = (struct Struct_ov002_0215aa14*)(menu + i + SUB_BASE_0215aa14);
        func_0203970c(protagonist, i, trickSlot->trick_7c_);
    }
}
