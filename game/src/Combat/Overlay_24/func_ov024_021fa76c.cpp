#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02010088;
extern "C" int IsDead_02010088(struct Struct_02010088* object);

extern "C" int HasLeftBattle_ov024_021e6798(GameObject* combatant);

struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);

extern "C" int IsAsleep_020882f8(unsigned char* currentStats);

struct Struct_ov024_021da670_8;
extern "C" int IsInactive_ov024_021da9c8(struct Struct_ov024_021da670_8* combatant);

struct Struct_ov024_021de124;
extern "C" int IsConfused_ov024_021de25c(struct Struct_ov024_021de124* combatant);

struct Struct_021fa76c {
    char unknown_0_[0x138];
    unsigned char* pCurrentStats_138_;
};

// USA: IsAbleToAct_ov024_021fa76c
extern "C" ARM int IsAbleToAct_ov024_021fa76c(struct Struct_021fa76c* combatant) {
    if (IsDead_02010088((struct Struct_02010088*)combatant)) return 0;
    if (HasLeftBattle_ov024_021e6798((GameObject*)combatant)) return 0;
    if (IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)combatant)) return 0;
    if (IsAsleep_020882f8(combatant->pCurrentStats_138_)) return 0;
    if (IsInactive_ov024_021da9c8((struct Struct_ov024_021da670_8*)combatant)) return 0;
    return !IsConfused_ov024_021de25c((struct Struct_ov024_021de124*)combatant);
}
