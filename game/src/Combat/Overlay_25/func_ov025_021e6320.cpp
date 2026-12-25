#include <globaldefs.h>

extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);

extern char gSoundEffectManager_02108760;

struct Struct_ov025_021e6320 { char unknown_0_[8]; unsigned short soundSetToLoad_8_; unsigned short soundSet_a_; };

// USA: RunBACTLoadExtraSoundSetCommand_ov025_021e6320
extern "C" ARM int RunBACTLoadExtraSoundSetCommand_ov025_021e6320(struct Struct_ov025_021e6320* command) {
    LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, command->soundSetToLoad_8_, command->soundSet_a_);
    return 1;
}
