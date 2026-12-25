#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetPartyTrickSlot_02039730(void* protagonist, int slotIndex);

// USA: LoadPartyTrickSlots_ov002_0215aa5c
extern "C" ARM void LoadPartyTrickSlots_ov002_0215aa5c(char* menu) {
    enum { Enum_ov002_0215aa5c_3196 = 0xc7c };
    GameObject* protagonist = GameState::GetInstance()->GetProtagonist();
    if (!protagonist) return;
    for (int i = 0; i < 7; i++) {
        signed char trick = (signed char)GetPartyTrickSlot_02039730(protagonist, i);
        *(signed char*)(menu + i + 0x1000 + Enum_ov002_0215aa5c_3196) = trick;
    }
}
