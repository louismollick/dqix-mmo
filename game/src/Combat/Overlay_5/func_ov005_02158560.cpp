#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

struct SoundEffectManager_02108760;

struct Struct_ov005_02153954 {
    char unknown_0_[LOW_REGION(0x3d22, 0x3daa)];
    unsigned char unknown_3daa_;
    char unknown_3dab_[0x3dbc - 0x3dab];
    unsigned char unknown_3dbc_;
    signed char unknown_3dbd_;
    unsigned char unknown_3dbe_;
    signed char unknown_3dbf_;
    char unknown_3dc0_[0x3dcc - 0x3dc0];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[0x3dfc - 0x3dd0];
    unsigned char unknown_3dfc_[8];
};

extern int gSoundEffectManager_02108760;

extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

// USA: SelectEquipMenuCategory_ov005_02158560
extern "C" ARM int SelectEquipMenuCategory_ov005_02158560(Struct_ov005_02153954* equipMenuUI, unsigned char categoryIndex, int isSilent) {
    if (categoryIndex == equipMenuUI->unknown_3dbc_)
        return 0;
    if (isSilent == 0)
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
    equipMenuUI->unknown_3dbe_ = equipMenuUI->unknown_3dbc_;
    equipMenuUI->unknown_3dbf_ = equipMenuUI->unknown_3dbd_;
    equipMenuUI->unknown_3dfc_[equipMenuUI->unknown_3dbc_] = equipMenuUI->unknown_3dbd_;
    equipMenuUI->unknown_3dbc_ = categoryIndex;
    equipMenuUI->unknown_3dbd_ = equipMenuUI->unknown_3dfc_[equipMenuUI->unknown_3dbc_];
    equipMenuUI->flags_3dcc_ |= 0x800 | 0x40;
    equipMenuUI->unknown_3daa_ = 0;
    return 1;
}
