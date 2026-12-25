#include <globaldefs.h>
#include "Resource/MessageSystem.h"

struct Struct_ov005_02153954 {
    #if defined(jpn)
    char unknown_0_[0x3d84];
#else
    char unknown1_0_[0x3e0c];
#endif
    unsigned short digitGlyphs_3e0c_[20][3];
};

extern "C" char data_ov005_0215ce05[];

extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" int GetMessageWindow_020421a0();
#if defined(jpn)
extern "C" unsigned short ConvertTextToMessageGlyphs_02045d14(MessageWindow_02021b84* arg0, const char* arg1, unsigned short* arg2, int);
#endif
extern "C" unsigned short ConvertTextToMessageGlyphs_02045d14(MessageWindow_02021b84* window, const char* text, unsigned short* glyphCodes, int font);
extern "C" void UpdateMessageWindowGraphics_020439b0(MessageWindow_02021b84* window, int arg1);

// USA: BuildEquipMenuDigitGlyphs_ov005_0215a960
extern "C" ARM void BuildEquipMenuDigitGlyphs_ov005_0215a960(Struct_ov005_02153954* equipMenuUI) {
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
#if !defined(jpn)
    messageWindow->messageFlags_195b_ &= ~0x80;
#endif
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 3; j++)
            equipMenuUI->digitGlyphs_3e0c_[i][j] = 0xffff;
#if defined(jpn)
        char digitText[3];
        digitText[2] = 0;
        if (i < 10) {
            digitText[0] = '\x82';
            digitText[1] = '\x4f';
        } else {
            digitText[0] = '\xea';
            digitText[1] = '\x40';
        }
        int digit = i % 10;
        digitText[1] += digit;
        ConvertTextToMessageGlyphs_02045d14(messageWindow, digitText, equipMenuUI->digitGlyphs_3e0c_[i], 8);
#else
        int digit = i % 10;
        char digitText[2];
        sprintf(digitText, data_ov005_0215ce05, digit);
        ConvertTextToMessageGlyphs_02045d14(messageWindow, digitText, equipMenuUI->digitGlyphs_3e0c_[i], 0);
#endif
        if (digit == 9) {
            UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
#if !defined(jpn)
            messageWindow->messageFlags_195b_ |= 0x80;
#endif
        }
    }
#if !defined(jpn)
    messageWindow->messageFlags_195b_ &= ~0x80;
#endif
}
