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

struct Struct_02097b34 {
    unsigned int textureImageBanks_0_;
    int texturePaletteBanks_4_;
    int mainBGBanks_8_;
    int mainOBJBanks_c_;
    int subBGBanks_10_;
    int subOBJBanks_14_;
    char unknown_18_[0x1e - 0x18];
    unsigned char engineMask_1e_;
};

// USA: RestoreVRAMBanks_02097b34
extern "C" ARM void RestoreVRAMBanks_02097b34(struct Struct_02097b34* bankSwitch) {
    LockStagedTextureVRAMCopying();
    if (bankSwitch->engineMask_1e_ & 1) {
        unsigned int remainingBanks;
        unsigned short textureImageBankCount;

        MapVRAMBanksToTextureImage(bankSwitch->textureImageBanks_0_);
        MapVRAMBanksToTexturePalette(bankSwitch->texturePaletteBanks_4_);
        MapVRAMBanksToMainBG(bankSwitch->mainBGBanks_8_);
        MapVRAMBanksToMainObj(bankSwitch->mainOBJBanks_c_);

        remainingBanks = bankSwitch->textureImageBanks_0_;
        textureImageBankCount = 0;
        while (remainingBanks != 0) {
            textureImageBankCount = textureImageBankCount + 1;
            remainingBanks &= remainingBanks - 1;
        }
        InitializeTextureImageAllocation(textureImageBankCount, 1);
    }
    if (bankSwitch->engineMask_1e_ & 2) {
        MapVRAMBanksToSubBG(bankSwitch->subBGBanks_10_);
        MapVRAMBanksToSubObj(bankSwitch->subOBJBanks_14_);
    }
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
}
