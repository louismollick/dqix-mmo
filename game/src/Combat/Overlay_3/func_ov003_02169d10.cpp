#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define PANEL_SHIFT 4
extern "C" void AppendFontSizeTag_02041d9c(char*, int);
#define data_ov003_02180159 data_ov003_0217e8e8
#else
#define PANEL_SHIFT 0
#endif
struct Struct_0201099c_3;

struct Struct_ov003_02169d10
{
    char unknown_0_[0x64];
    char stringList_64_[0x4ee - PANEL_SHIFT - 0x64];
    signed char digitCursorIndex_4ee_;
    signed char digits_4ef_[7];
    char unknown_4f6_[0x5a6 - 0x4f6];
    unsigned char isUpArrowPressed_5a6_;
    unsigned char isDownArrowPressed_5a7_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void func_02041ed8(char* arg0, int arg1, int arg2, int arg3);
extern "C" void func_02041f24(char* arg0, int arg1, int arg2, int arg3);
extern "C" void AppendFontSizeTag_02041d9c(char* buffer, int fontSize);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendXPositionTag_02041a28(char* buffer, int x);

extern "C" const char gUpTriangleTag_ov003_02180137[];
extern "C" const char gDownTriangleTag_ov003_02180145[];
extern "C" const char gDecimalFormat_ov003_02180156[];
extern "C" const char data_ov003_02180159[];

// USA: BuildBankAmountText_ov003_02169d10
extern "C" ARM void BuildBankAmountText_ov003_02169d10(Struct_ov003_02169d10* bank, char* buffer, int hasFrame)
{
    if (buffer == 0)
        return;

    char digitText[2];
    __clear(digitText, 2);
    int digitCursorIndex = bank->digitCursorIndex_4ee_;
#if !defined(jpn)
    AppendPositionTag_02041a90(buffer, digitCursorIndex * 8 + 0x23, 5);
    if (bank->isUpArrowPressed_5a6_)
        AppendTextColorTag_02041e70(buffer, 0xd);
    else
        AppendTextColorTag_02041e70(buffer, 0xf);
    AppendText_02042058(buffer, gUpTriangleTag_ov003_02180137);
    AppendPositionTag_02041a90(buffer, digitCursorIndex * 8 + 0x23, 0x1b);
    if (bank->isDownArrowPressed_5a7_)
        AppendTextColorTag_02041e70(buffer, 0xd);
    else
        AppendTextColorTag_02041e70(buffer, 0xf);
    AppendText_02042058(buffer, gDownTriangleTag_ov003_02180145);
    AppendTextColorTag_02041e70(buffer, 0xf);
 #endif
    if (hasFrame)
        AppendFrameTag_02041c08(buffer, digitCursorIndex, 3, 0xb, 3, 0xa);
    func_02041ed8(buffer, digitCursorIndex, bank->isUpArrowPressed_5a6_, 2);
    func_02041f24(buffer, digitCursorIndex, bank->isDownArrowPressed_5a7_, 2);
    AppendFontSizeTag_02041d9c(buffer, 0xc);
    for (int i = 0; i < 7; i++)
    {
        memset(digitText, 0, 2);
        sprintf(digitText, gDecimalFormat_ov003_02180156, bank->digits_4ef_[i]);
#if !defined(jpn)
        AppendPositionTag_02041a90(buffer, i * 8 + 0x24, 0x10);
#endif
        if (i < 4)
            AppendMenuEntry_02041b70(buffer, i, digitText);
        else
            AppendText_02042058(buffer, data_ov003_02180159);
    }
#if !defined(jpn)
    AppendXPositionTag_02041a28(buffer, 0x5c);
#endif
    AppendText_02042058(buffer, ((StringList*)((Struct_0201099c_3*)bank->stringList_64_))->GetString(0x66));
}
