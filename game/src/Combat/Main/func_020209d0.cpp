#include <globaldefs.h>

extern "C" void DisableSubObjVRAMBanks(void);
extern "C" int DisableSubBGVRAMBanks(void);
extern "C" void SetSubBGMode_020c3984(unsigned int bgMode);
extern "C" void MapVRAMBanksToSubObj(unsigned short value);
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void SetBG0SubControl_02020968(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
extern "C" void SetBG1SubControl_0202099c(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);

// USA: SetUpSubScreenBackgrounds_020209d0
extern "C" ARM void SetUpSubScreenBackgrounds_020209d0(void* subScreenDisplay) {
    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;

    DisableSubObjVRAMBanks();
    DisableSubBGVRAMBanks();
    SetSubBGMode_020c3984(0);

    *subDisplayControl = (*subDisplayControl & ~0x1f00) | 0x1300;
    MapVRAMBanksToSubObj(0x100);

    *subDisplayControl = (*subDisplayControl & 0xffcfffef) | 0x10;
    MapVRAMBanksToSubBG(0x80);

    SetBG0SubControl_02020968(0, 0, 0xe, 0, 0);
    SetBG1SubControl_0202099c(0, 0, 0xf, 0, 0);

    unsigned short* priorityControlRegister = (unsigned short*)0x4001008;
    priorityControlRegister[0] = (priorityControlRegister[0] & ~3) | 1;
    priorityControlRegister[1] = (priorityControlRegister[1] & ~3);
    priorityControlRegister[2] = (priorityControlRegister[2] & ~3) | 2;
    priorityControlRegister[3] = (priorityControlRegister[3] & ~3) | 3;
}
