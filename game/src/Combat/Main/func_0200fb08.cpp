#include <globaldefs.h>

extern "C" void GetUserSettings_020c99c8(void* buffer);

struct Struct_02000c9c_8 { unsigned char unknown_0_[5]; unsigned char language_5_; };

// USA: func_0200fb08
// EUR: func_0200fb08
extern "C" ARM unsigned char func_0200fb08(Struct_02000c9c_8* gameState) {
    unsigned char userSettings[0x54];
    unsigned char language;
    GetUserSettings_020c99c8(userSettings);
    language = userSettings[0];
    gameState->language_5_ = language;
    if (language != 2 && language != 5) gameState->language_5_ = 1;
    return gameState->language_5_;
}
