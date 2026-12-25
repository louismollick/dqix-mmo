#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetMessageWindow_020421a0(void);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void SetTitleIdleTimeoutEnabled_02012028(void* gameState, unsigned char isEnabled);
struct SaveProgress_020a9ea4;
extern "C" void ResetSaveProgress_020a9ea4(struct SaveProgress_020a9ea4* progress);
extern "C" void AddMenuTextLabel_ov004_0216afb0(void* menu, int id, int heapId, int windowId, int stringId, int x, int y, int fontSize, int isEnabled);
extern "C" int SetMenuGridFirstColumnCell_ov004_0216b2c8(void* menu, int gridId, int objectId, int row);
extern "C" int DrawTitleMenuWindow_ov004_0216b7bc(void* menu, int id, int characterDataOffset, int hasWideLineSpacing);

struct Struct_ov004_02171034_3 {
#if defined(jpn)
#else
    unsigned char unknown_0_[2];
#endif
    unsigned char isReturningToTitle_2_;
#if defined(jpn)
    unsigned char unknown_1_[4];
#else
#endif
    unsigned char titleState_3_;
#if defined(jpn)
    unsigned char unknown_6_[6];
#else
    unsigned char unknown_4_[0xc];
#endif
    struct SaveProgress_020a9ea4* pSaveProgress_10_;
};
extern struct Struct_ov004_02171034_3 data_ov004_02171034;

// USA: func_ov004_0216d004
extern "C" ARM int func_ov004_0216d004(void* arg0) {
    char* var0 = (char*)GetMessageWindow_020421a0();
#if defined(jpn)
    var0[0x1000 + 0x7fb] = 0;
#else
    var0[0x1000 + 0x9ca] = 0;
#endif
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 5, 0);

    SetTitleIdleTimeoutEnabled_02012028((void*)GameState::GetInstance(), 0);
    ResetSaveProgress_020a9ea4(data_ov004_02171034.pSaveProgress_10_);
    data_ov004_02171034.isReturningToTitle_2_ = 1;

    if (data_ov004_02171034.titleState_3_ == 4) {
        AddMenuTextLabel_ov004_0216afb0(arg0, 0x38, 2, 0xd3, 0x3d, 0xc, 0x6, 0xc, 1);
        AddMenuTextLabel_ov004_0216afb0(arg0, 0x39, 2, 0xd3, 0x3e, 0xc, 0x14, 0xc, 1);
    } else {
        AddMenuTextLabel_ov004_0216afb0(arg0, 0x38, 2, 0xd3, 0x23, 0xa, 0x6, 0xa, 1);
        AddMenuTextLabel_ov004_0216afb0(arg0, 0x39, 2, 0xd3, 0x35, 0xa, 0x14, 0xa, 1);
    }

    for (int var1 = 0; var1 < 2; var1++) {
        SetMenuGridFirstColumnCell_ov004_0216b2c8(arg0, 0x12d, var1 + 0x38, var1);
    }
    DrawTitleMenuWindow_ov004_0216b7bc(arg0, 0xd3, 0x60, 0);
    return 0;
}
