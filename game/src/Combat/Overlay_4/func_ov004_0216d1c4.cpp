#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void SetTitleIdleTimeoutEnabled_02012028(void* gameState, unsigned char isEnabled);
extern "C" void AddMenuTextLabel_ov004_0216afb0(void* menu, int id, int heapId, int windowId, int stringId, int x, int y, int fontSize, int isEnabled);
extern "C" int DrawTitleMenuWindow_ov004_0216b7bc(void* menu, int id, int characterDataOffset, int hasWideLineSpacing);
extern "C" void* SetActiveMenuGridAndClearCells_ov004_0216b1c4(void* menu, int gridId);
extern "C" int SetMenuGridFirstColumnCell_ov004_0216b2c8(void* menu, int gridId, int objectId, int row);
extern "C" int func_ov004_0216b338(void* arg0, int arg1, int arg2);
extern "C" void SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(void* menu, int objectId, int entryIdOrCallbackIndex, int isCallbackIndex);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern unsigned char data_ov004_02171034[];

// USA: func_ov004_0216d1c4
extern "C" ARM int func_ov004_0216d1c4(void* arg0) {
    SetTitleIdleTimeoutEnabled_02012028(GameState::GetInstance(), 0);
#if defined(jpn)
    int var0 = *(int*)&data_ov004_02171034[0x10];
#else
    int var0 = *(int*)&data_ov004_02171034[0xc];
#endif

    AddMenuTextLabel_ov004_0216afb0(arg0, 0x37, 2, 0xd4, 0x39, 0xa, 0xa, 0xc, 1);
    var0 = DrawTitleMenuWindow_ov004_0216b7bc(arg0, 0xd4, var0, 1);
    SetActiveMenuGridAndClearCells_ov004_0216b1c4(arg0, 0x12d);

    AddMenuTextLabel_ov004_0216afb0(arg0, 0x38, 2, 0xd3, 0x3d, 0xa, 0x6, 0xc, 1);
    AddMenuTextLabel_ov004_0216afb0(arg0, 0x39, 2, 0xd3, 0x3e, 0xa, 0x14, 0xc, 1);

    for (int var1 = 0; var1 < 2; var1++) {
        SetMenuGridFirstColumnCell_ov004_0216b2c8(arg0, 0x12d, var1 + 0x38, var1);
    }
    func_ov004_0216b338(arg0, 0x12d, 1);

    SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(arg0, 0x38, 0x97, 0);
    SetMenuObjectConfirmAndXCallbacks_ov004_0216b20c(arg0, 0x39, 0x64, 0);
    DrawTitleMenuWindow_ov004_0216b7bc(arg0, 0xd3, var0, 0);

    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 5, 0);
    return 0;
}
