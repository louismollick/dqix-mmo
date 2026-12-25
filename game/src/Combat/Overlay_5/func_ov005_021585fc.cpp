#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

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
    char unknown_3dd0_[0x3df4 - 0x3dd0];
    unsigned char unknown_3df4_[8];
};

struct SoundEffectManager_02108760;

extern "C" char gSoundEffectManager_02108760[];

extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

// USA: ChangeEquipMenuPage_ov005_021585fc
extern "C" ARM int ChangeEquipMenuPage_ov005_021585fc(Struct_ov005_02153954* equipMenuUI, int pageStep) {
    unsigned char lastPage = equipMenuUI->unknown_3df4_[equipMenuUI->unknown_3dbc_] - 1;
    signed char currentPage = equipMenuUI->unknown_3dbd_;
    signed char newPage = currentPage + pageStep;
    if (newPage < 0)
        newPage = lastPage;
    if (newPage > lastPage)
        newPage = 0;
    int isPageChanged = 1;
    if (newPage == currentPage)
        isPageChanged = 0;
    if (isPageChanged) {
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
        if (pageStep < 0)
            equipMenuUI->flags_3dcc_ |= 0x20000;
        else
            equipMenuUI->flags_3dcc_ |= 0x40000;
        equipMenuUI->unknown_3dbe_ = equipMenuUI->unknown_3dbc_;
        equipMenuUI->unknown_3dbf_ = equipMenuUI->unknown_3dbd_;
        equipMenuUI->unknown_3dbd_ = newPage;
        equipMenuUI->flags_3dcc_ |= 0x40;
        equipMenuUI->unknown_3daa_ = 0;
    }
    return isPageChanged;
}
