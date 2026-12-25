#include <globaldefs.h>

extern "C" {
    void* GetCurrentMenu_ov017_021b2164(void);
    void MapVRAMBanksToSubBG(void* p);
}

struct Struct_ov011_021880f0 {
    char unknown_0_[0x1d8];
    void* savedSubBGVRAMBanks_1d8_;
};

// USA: RestoreSavedSubBGVRAMBanks_ov011_021880f0
extern "C" ARM int RestoreSavedSubBGVRAMBanks_ov011_021880f0(void) {
    Struct_ov011_021880f0* menu = (Struct_ov011_021880f0*)GetCurrentMenu_ov017_021b2164();
    MapVRAMBanksToSubBG(menu->savedSubBGVRAMBanks_1d8_);
    return 1;
}
