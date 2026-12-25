#include <globaldefs.h>

struct Struct_ov000_02175808 {
    char unknown_0_[8];
    unsigned short unknown_8_;
};
struct Struct_ov025_021e6340 {
    char unknown1_0_[0x6f04];
    unsigned short extraSoundEffectIndex_6f04_;
};
extern int gSoundEffectManager_02108760;
extern "C" Struct_ov025_021e6340* GetBattleScene_ov000_02160130();
extern "C" void PlayExtraSoundEffect_0205ebfc(void*, int, int);

// USA: RunBACTPlayExtraSoundEffectCommand_ov025_021e6340
extern "C" ARM int RunBACTPlayExtraSoundEffectCommand_ov025_021e6340(Struct_ov000_02175808* command) {
    Struct_ov025_021e6340* battleScene = GetBattleScene_ov000_02160130();
    battleScene->extraSoundEffectIndex_6f04_ = command->unknown_8_;
    PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, command->unknown_8_, 0);
    return 1;
}
