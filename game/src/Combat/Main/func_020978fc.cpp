#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_020978fc;
extern "C" void DisableAndSaveVRAMBanks_02097bc4(struct Struct_020978fc* bankSwitch, int engineMask);

extern "C" void SwitchVRAMBanks_02097c18(void* bankSwitch, int engineMask, int textureImageBanks, int texturePaletteBanks, int mainBGBanks, int mainOBJBanks, int subBGBanks, int subOBJBanks);

struct Struct_021098e0 {
    unsigned char* pLayoutId_0_;
    void* pBankSwitch_4_;
};
extern struct Struct_021098e0 gVRAMBankScriptContext_021098e0;

// USA: RunSwitchVRAMBanksCommand_020978fc
extern "C" ARM int RunSwitchVRAMBanksCommand_020978fc(struct Struct_0201c1c8* params) {
    char* paramsBytes = (char*)params;
    int layoutId = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x0)))->ToInt();
    if (*gVRAMBankScriptContext_021098e0.pLayoutId_0_ != (layoutId & 0xff)) {
        return 1;
    }
    {
        int engineMask = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x8)))->ToInt() & 0xff;
        int textureImageBanks = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x10)))->ToInt();
        int texturePaletteBanks = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x18)))->ToInt();
        int mainBGBanks = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x20)))->ToInt();
        int mainOBJBanks = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x28)))->ToInt();
        int subBGBanks = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x30)))->ToInt();
        int subOBJBanks = ((Script::Parameter*)((struct Struct_0201c1c8*)(paramsBytes + 0x38)))->ToInt();
        DisableAndSaveVRAMBanks_02097bc4((struct Struct_020978fc*)gVRAMBankScriptContext_021098e0.pBankSwitch_4_, engineMask);
        SwitchVRAMBanks_02097c18(gVRAMBankScriptContext_021098e0.pBankSwitch_4_, engineMask, textureImageBanks, texturePaletteBanks, mainBGBanks, mainOBJBanks, subBGBanks, subOBJBanks);
    }
    return 1;
}
