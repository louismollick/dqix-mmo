#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int ParseDecimal_02005a94(void* string);

// USA: ParseTextTag_0204fc40
extern "C" ARM int ParseTextTag_0204fc40(void* textWindow, char** readPosition, char* keyword, short* values, int valueCount) {
    int keywordLength = func_020d2ff0(keyword);
    char* text = *readPosition;
    if (memcmp((unsigned char*)text, (unsigned char*)keyword, keywordLength) == 0) {
        text += keywordLength;
        short i;
        for (i = 0; i < valueCount; i++) {
            int value = ParseDecimal_02005a94(text);
            values[i] = (short)value;
            if (i == valueCount - 1) break;
            while (*text != ',') text++;
            text++;
        }
        while (*text != '>' && *text != 0) text++;
        *readPosition = text + 1;
        return 1;
    }
    return 0;
}
