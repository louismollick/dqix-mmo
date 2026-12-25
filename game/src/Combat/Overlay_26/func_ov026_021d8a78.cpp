#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void GetBattleString_020dd0b0(void* stringIndex, void* outString);

// USA: GetBattleStringInTextBuffer_ov026_021d8a78
extern "C" ARM void* GetBattleStringInTextBuffer_ov026_021d8a78(void* stringIndex) {
    int messageWindow = GetMessageWindow_020421a0();
    void* textBuffer = *(void**)(messageWindow + 0x5c);
    memset(textBuffer, 0, 0x960);
    GetBattleString_020dd0b0(stringIndex, textBuffer);
    return textBuffer;
}
