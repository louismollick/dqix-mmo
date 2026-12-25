#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x1e4
#else
#define REGION_OFFSET_0 0x1a4
#endif


struct Struct_ov000_02171968 { char unknown_0_[REGION_OFFSET_0]; int abilities_1a4_[0x93]; };

// USA: CountPanelAbilities_ov000_021719c0
extern "C" ARM short CountPanelAbilities_ov000_021719c0(struct Struct_ov000_02171968* panel) {
    short count = 0;
    int i;
    for (i = 0; i < 0x93; i++) {
        if (panel->abilities_1a4_[i] != 0) count++;
    }
    return count;
}
