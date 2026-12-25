#include <globaldefs.h>
#include "NitroSDK/VRAMAllocation.h"

void LockStagedTextureVRAMCopying();
extern "C" void MapVRAMBanksToTextureImage(int handle);
extern "C" void MapVRAMBanksToTexturePalette(int value);
extern "C" void MapVRAMBanksToMainBG(int v);
extern "C" void MapVRAMBanksToMainObj(int mode);
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void MapVRAMBanksToSubObj(int value);
void UpdateVRAMStagingVRAMBanks(void);
void UnlockStagedTextureVRAMCopying(void);

struct Struct_02097c18 {
    char unknown_0_[0x1e];
    unsigned char engineMask_1e_;
};

// USA: SwitchVRAMBanks_02097c18
extern "C" ARM void SwitchVRAMBanks_02097c18(struct Struct_02097c18* bankSwitch, unsigned char engineMask, unsigned int textureImageBanks, int texturePaletteBanks, int mainBGBanks, int mainOBJBanks, int subBGBanks, int subOBJBanks) {
    LockStagedTextureVRAMCopying();
    bankSwitch->engineMask_1e_ = engineMask;
    if (engineMask & 1) {
        unsigned int remainingBanks;
        unsigned short textureImageBankCount;

        MapVRAMBanksToTextureImage(textureImageBanks);
        MapVRAMBanksToTexturePalette(texturePaletteBanks);
        MapVRAMBanksToMainBG(mainBGBanks);
        MapVRAMBanksToMainObj(mainOBJBanks);

        remainingBanks = textureImageBanks;
        textureImageBankCount = 0;
        while (remainingBanks != 0) {
            textureImageBankCount = textureImageBankCount + 1;
            remainingBanks &= remainingBanks - 1;
        }
        InitializeTextureImageAllocation(textureImageBankCount, 1);
    }
    if (engineMask & 2) {
        MapVRAMBanksToSubBG(subBGBanks);
        MapVRAMBanksToSubObj(subOBJBanks);
    }
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
}
