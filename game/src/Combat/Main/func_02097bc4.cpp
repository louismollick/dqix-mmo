#include <globaldefs.h>

extern "C" int DisableTextureImageVRAMBanks();
extern "C" int DisableTexturePaletteVRAMBanks();
extern "C" int DisableMainBGVRAMBanks();
extern "C" int DisableMainObjVRAMBanks();
extern "C" int DisableSubBGVRAMBanks();
extern "C" int DisableSubObjVRAMBanks();

struct Struct_020978fc {
    int textureImageBanks_0_;
    int texturePaletteBanks_4_;
    int mainBGBanks_8_;
    int mainOBJBanks_c_;
    int subBGBanks_10_;
    int subOBJBanks_14_;
    char unknown_18_[6];
    unsigned char engineMask_1e_;
};

// USA: DisableAndSaveVRAMBanks_02097bc4
extern "C" ARM void DisableAndSaveVRAMBanks_02097bc4(struct Struct_020978fc* bankSwitch, int engineMask) {
    bankSwitch->engineMask_1e_ = (unsigned char)engineMask;
    if (engineMask & 1) {
        bankSwitch->textureImageBanks_0_ = DisableTextureImageVRAMBanks();
        bankSwitch->texturePaletteBanks_4_ = DisableTexturePaletteVRAMBanks();
        bankSwitch->mainBGBanks_8_ = DisableMainBGVRAMBanks();
        bankSwitch->mainOBJBanks_c_ = DisableMainObjVRAMBanks();
    }
    if (engineMask & 2) {
        bankSwitch->subBGBanks_10_ = DisableSubBGVRAMBanks();
        bankSwitch->subOBJBanks_14_ = DisableSubObjVRAMBanks();
    }
}
