#include <globaldefs.h>
#include "Resource/MessageSystem.h"

extern "C" int GetMessageWindow_020421a0();
struct Church_ov003_02159250 {
    char unknown_0_[0x5b1];
    unsigned char textSoundType_5b1_;
    unsigned char hasTextSound_5b2_;
};

// USA: StartChurchMessage_ov003_02159250
extern "C" ARM void StartChurchMessage_ov003_02159250(Church_ov003_02159250* church, const char* text) {
    if (text == 0) return;
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
#if defined(jpn)
    StartMessage_0204500c(messageWindow, text, 0);
#else
    StartMessage_0204500c(messageWindow, text, 0, 0xe3);
#endif
    messageWindow->hasTextSound_19b2_ = church->hasTextSound_5b2_;
    messageWindow->textSoundType_99c_ = church->textSoundType_5b1_;
}
