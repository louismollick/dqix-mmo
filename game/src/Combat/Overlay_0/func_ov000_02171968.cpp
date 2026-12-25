#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x1e4
#define REGION_OFFSET_1 0xc4
#else
#define REGION_OFFSET_0 0x1a4
#define REGION_OFFSET_1 0x84
#endif


struct Struct_ov000_02171968 { char unknown_0_[REGION_OFFSET_0]; int abilities_1a4_[0x93]; };
extern "C" short CountPanelAbilities_ov000_021719c0(struct Struct_ov000_02171968* panel);

// USA: SetPanelAbility_ov000_02171968
extern "C" ARM void SetPanelAbility_ov000_02171968(struct Struct_ov000_02171968* panel, int abilityIndex, int ability) {
    if (abilityIndex < 0) return;
    if (abilityIndex >= 0x93) return;
    if (ability == 0) return;
    panel->abilities_1a4_[abilityIndex] = ability;
    *(short*)((char*)panel + REGION_OFFSET_1) = CountPanelAbilities_ov000_021719c0(panel);
}
