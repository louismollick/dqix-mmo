#include <globaldefs.h>
#define IS_JPN 0


extern "C" int GetMessageWindow_020421a0(void);
extern "C" int ConvertTextToMessageGlyphs_02045d14(void* window, int text, void* glyphCodes, int font);
extern "C" int func_02046170(void* arg0, void* arg1, int arg2, int arg3);

// USA: AddChoiceListEntry_0205cb74
#pragma optimize_for_size off
extern "C" ARM void AddChoiceListEntry_0205cb74(char* choiceList, int text) {
    if (text == 0) return;

    void* messageWindow = (void*)GetMessageWindow_020421a0();

    *(unsigned short*)(choiceList + (IS_JPN ? 0x1b0 : 0x220) + *(unsigned char*)(choiceList + (IS_JPN ? 0x1c2 : 0x232)) * 2) = *(unsigned short*)(choiceList + (IS_JPN ? 0x1c0 : 0x230));

    int glyphCount = ConvertTextToMessageGlyphs_02045d14(messageWindow, text, (unsigned short*)(choiceList + 0x120) + *(unsigned short*)(choiceList + (IS_JPN ? 0x1c0 : 0x230)), 1);
    *(unsigned short*)(choiceList + (IS_JPN ? 0x1c0 : 0x230)) = *(unsigned short*)(choiceList + (IS_JPN ? 0x1c0 : 0x230)) + glyphCount;

    int textWidth = func_02046170(messageWindow, (unsigned short*)(choiceList + 0x120) + *(unsigned short*)(choiceList + (IS_JPN ? 0x1b0 : 0x220) + *(unsigned char*)(choiceList + (IS_JPN ? 0x1c2 : 0x232)) * 2), 0x100, 1);

    if (*(int*)(choiceList + 0xd0) < textWidth) {
        *(int*)(choiceList + 0xd0) = textWidth;
    }

    *(unsigned char*)(choiceList + (IS_JPN ? 0x1c2 : 0x232)) = *(unsigned char*)(choiceList + (IS_JPN ? 0x1c2 : 0x232)) + 1;

    if (*(int*)(choiceList + 0xdc) >= 8) {
        *(int*)(choiceList + 0xdc) = 7;
    } else {
        *(unsigned short*)(choiceList + 0x100 + *(int*)(choiceList + 0xdc) * 2) = textWidth;
        *(unsigned short*)(choiceList + 0x110 + *(int*)(choiceList + 0xdc) * 2) = 0xc;
    }

    *(int*)(choiceList + 0xdc) = *(int*)(choiceList + 0xdc) + 1;
}
