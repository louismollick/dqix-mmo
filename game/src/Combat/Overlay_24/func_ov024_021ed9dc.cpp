#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" void* GetPartyMemberDataByIndex_ov000_02153710(void*, int);
extern "C" int func_02083be8(unsigned char* arg0);
struct Struct_ov024_021dced0_2;
extern "C" int IsSpellcastingBlocked_ov024_021dd010(struct Struct_ov024_021dced0_2* combatant);
extern "C" int IsReflecting_ov024_021eda60(GameObject* combatant);

struct Struct_ov024_021ed9dc { void* pBattle_0_; };

// USA: IsSpellcasterWithoutReflect_ov024_021ed9dc
extern "C" ARM int IsSpellcasterWithoutReflect_ov024_021ed9dc(struct Struct_ov024_021ed9dc* targetSelector, int combatantIndex) {
    void* memberData = GetPartyMemberDataByIndex_ov000_02153710(targetSelector->pBattle_0_, combatantIndex);
    if (!memberData) return 0;
    if (!func_02083be8((unsigned char*)memberData)) return 0;
    GameObject* combatant = GetCombatantByID((int)targetSelector->pBattle_0_, combatantIndex);
    if (!combatant) return 0;
    void* currentStats = combatant->currentStats_;
    if (*(unsigned short*)((char*)currentStats + 2) == 0) return 0;
    if (IsSpellcastingBlocked_ov024_021dd010((struct Struct_ov024_021dced0_2*)combatant)) return 0;
    return !IsReflecting_ov024_021eda60(combatant);
}
