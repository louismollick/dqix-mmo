#include <globaldefs.h>
#include "Resource/MessageSystem.h"

extern "C" int GetMessageWindow_020421a0();
struct Struct_ov003_0215cab0 {
#if defined(jpn)
    char unknown_0_[0x406];
#else
    char unknown1_0_[0x3ee];
#endif
    unsigned char textSoundType_3ee_;
    unsigned char hasTextSound_3ef_;
};

// USA: StartInnMessage_ov003_0215cab0
extern "C" ARM void StartInnMessage_ov003_0215cab0(Struct_ov003_0215cab0* inn, const char* text) {
    if (text == 0) return;
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
#if defined(jpn)
    StartMessage_0204500c(messageWindow, text, 0);
#else
    StartMessage_0204500c(messageWindow, text, 0, 0xe3);
#endif
    messageWindow->hasTextSound_19b2_ = inn->hasTextSound_3ef_;
    messageWindow->textSoundType_99c_ = inn->textSoundType_3ee_;
}
