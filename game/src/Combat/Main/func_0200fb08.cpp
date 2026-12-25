#include <globaldefs.h>

extern "C" void GetUserSettings_020c99c8(void* buffer);

struct Struct_02000c9c_8 { unsigned char unknown_0_[5]; unsigned char language_5_; };

// USA: func_0200fb08
// EUR: func_0200fb08
extern "C" ARM unsigned char func_0200fb08(Struct_02000c9c_8* gameState) {
    unsigned char userSettings[0x54];
    GetUserSettings_020c99c8(userSettings);
    // The USA ROM also contains the German and Italian resources.
    unsigned char language = userSettings[0];
    gameState->language_5_ = language >= 1 && language <= 5 ? language : 1;
    return gameState->language_5_;
}
