#include <globaldefs.h>
#include "Resource/MessageSystem.h"

struct Struct_ov005_02153954 {
    char unknown1_0_[0x3e0c];
    unsigned short digitGlyphs_3e0c_[20][3];
};

extern "C" char data_ov005_0215ce05[];

extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" int GetMessageWindow_020421a0();
extern "C" unsigned short ConvertTextToMessageGlyphs_02045d14(MessageWindow_02021b84* window, const char* text, unsigned short* glyphCodes, int font);
extern "C" void UpdateMessageWindowGraphics_020439b0(MessageWindow_02021b84* window, int arg1);

// USA: BuildEquipMenuDigitGlyphs_ov005_0215a960
extern "C" ARM void BuildEquipMenuDigitGlyphs_ov005_0215a960(Struct_ov005_02153954* equipMenuUI) {
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    messageWindow->messageFlags_195b_ &= ~0x80;
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 3; j++)
            equipMenuUI->digitGlyphs_3e0c_[i][j] = 0xffff;
        int digit = i % 10;
        char digitText[2];
        sprintf(digitText, data_ov005_0215ce05, digit);
        ConvertTextToMessageGlyphs_02045d14(messageWindow, digitText, equipMenuUI->digitGlyphs_3e0c_[i], 0);
        if (digit == 9) {
            UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
            messageWindow->messageFlags_195b_ |= 0x80;
        }
    }
    messageWindow->messageFlags_195b_ &= ~0x80;
}
