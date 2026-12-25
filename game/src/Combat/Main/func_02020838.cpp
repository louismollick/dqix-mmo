#include <globaldefs.h>
#include "Combat/MapDisplay.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

extern "C" Zone3D* GetZone3D_02012fe4(void);
extern "C" void DisableSubObjVRAMBanks(void);
extern "C" int DisableSubBGVRAMBanks(void);
extern "C" void SetSubBGMode_020c3984(unsigned int bgMode);
extern "C" void MapVRAMBanksToSubObj(unsigned short value);
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void SetBG0SubControl_02020968(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
extern "C" void SetBG1SubControl_0202099c(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);

// USA: func_02020838
extern "C" ARM void func_02020838(Struct_02020554* arg0) {
    volatile unsigned int* var0 = (volatile unsigned int*)0x4001000;
    Zone3D_StructPtr_8* var1 = GetZone3D_02012fe4()->pUnknownStruct_8_;

    DisableSubBGVRAMBanks();
    DisableSubObjVRAMBanks();
    SetSubBGMode_020c3984(0);
    MapVRAMBanksToSubBG(0x80);

    if (var1->unknown_c_low_ == 0) {
        *var0 = (*var0 & ~0x1f00) | 0x1100;
        SetBG0SubControl_02020968(0, 0, 0xf, 0, 0);
        SetBG1SubControl_0202099c(0, 0, 0x10, 0, 0);
    } else {
        *var0 = (*var0 & ~0x1f00) | 0x1300;
        SetBG0SubControl_02020968(1, 0, 0xe, 0, 0);
        SetBG1SubControl_0202099c(0, 0, 0xd, 0, 0);
    }

    MapVRAMBanksToSubObj(0x100);

    *var0 = (*var0 & 0xffcfffef) | 0x10;

    unsigned short* var2 = (unsigned short*)0x4001008;
    var2[0] = (var2[0] & ~3) | 1;
    var2[1] = (var2[1] & ~3) | 2;
    var2[2] = (var2[2] & ~3);
    var2[3] = (var2[3] & ~3) | 3;
}
