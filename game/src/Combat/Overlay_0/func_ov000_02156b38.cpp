#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_020886b0;
struct Struct_020886f8;
struct Struct_02088740;
struct Struct_02088788;
struct Struct_020887d0;

struct Struct_02000c9c_28 {
    char unknown_0_[0x3e];
    unsigned char unknown_3e_[21];
};

extern "C" int func_ov000_02156c94(GameObject* arg0);
extern "C" int func_ov000_02156cac(GameObject* arg0);
extern "C" int HasFireFource_020886b0(struct Struct_020886b0* stats);
extern "C" int HasFrostFource_020886f8(struct Struct_020886f8* stats);
extern "C" int HasGaleFource_02088740(struct Struct_02088740* stats);
extern "C" int HasFunerealFource_02088788(struct Struct_02088788* stats);
extern "C" int HasLifeFource_020887d0(struct Struct_020887d0* stats);

static inline unsigned char* inline_ov000_02156b38(ModifiableCombatStats* arg0) {
    return ((struct Struct_02000c9c_28*)arg0)->unknown_3e_;
}

// USA: GetAttributeSusceptibility_ov000_02156b38
extern "C" ARM float GetAttributeSusceptibility_ov000_02156b38(void* battle, int combatantIndex, int attribute) {
    float fireFourceModifier, frostFourceModifier, galeFourceModifier, funerealFourceModifier, lifeFourceModifier;
    float modifier;
    GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if (combatant == NULL) {
        return 1.0f;
    }

    modifier = 0.0f;
    if (func_ov000_02156c94(combatant)) {
        modifier = -25.0f;
    } else if (func_ov000_02156cac(combatant)) {
        modifier = 25.0f;
    }

    fireFourceModifier = 0.0f;
    if (HasFireFource_020886b0((struct Struct_020886b0*)combatant->currentStats_)) {
        fireFourceModifier = -50.0f;
    }
    frostFourceModifier = 0.0f;
    if (HasFrostFource_020886f8((struct Struct_020886f8*)combatant->currentStats_)) {
        frostFourceModifier = -50.0f;
    }
    galeFourceModifier = 0.0f;
    if (HasGaleFource_02088740((struct Struct_02088740*)combatant->currentStats_)) {
        galeFourceModifier = -50.0f;
    }
    funerealFourceModifier = 0.0f;
    if (HasFunerealFource_02088788((struct Struct_02088788*)combatant->currentStats_)) {
        funerealFourceModifier = -50.0f;
    }
    lifeFourceModifier = 0.0f;
    if (HasLifeFource_020887d0((struct Struct_020887d0*)combatant->currentStats_)) {
        lifeFourceModifier = -50.0f;
    }

    unsigned char attributeIndex = attribute - 1;
    if (attribute < 1 || attribute > 21) {
        return 1.0f;
    }
    if (attribute == 8) {
        modifier = 0.0f;
    } else if (attribute >= 1 && attribute <= 7) {
        float fourceModifiers[7] = {fireFourceModifier, frostFourceModifier, galeFourceModifier, galeFourceModifier, funerealFourceModifier, funerealFourceModifier, lifeFourceModifier};
        modifier = fourceModifiers[attributeIndex];
    }

    float susceptibility = inline_ov000_02156b38(combatant->currentStats_)[attributeIndex];
    susceptibility += modifier;
    if (susceptibility < 0.0f) {
        susceptibility = 0.0f;
    }
    return susceptibility / 100.0f;
}
