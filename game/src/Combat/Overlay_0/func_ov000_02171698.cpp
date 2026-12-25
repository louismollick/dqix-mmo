#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0xdc
#else
#define REGION_OFFSET_0 0x9c
#endif


struct Struct_ov000_02171640 { char unknown_0_[REGION_OFFSET_0]; int spells_9c_[0x42]; };

// USA: CountPanelSpells_ov000_02171698
extern "C" ARM signed char CountPanelSpells_ov000_02171698(struct Struct_ov000_02171640* panel) {
    signed char count = 0;
    int i;
    for (i = 0; i < 0x42; i++) {
        if (panel->spells_9c_[i] != 0) count++;
    }
    return count;
}
