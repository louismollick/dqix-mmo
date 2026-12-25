#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" bool IsControlCode_02044494(void* window, void* text);

// USA: GetControlCodeParamCount_0206abf8
extern "C" ARM int GetControlCodeParamCount_0206abf8(void* window, void* text) {
    unsigned short code;
    int paramCount = 0;
    memcpy(&code, text, 2);
    if (!IsControlCode_02044494(window, &code)) return paramCount;
    switch (code) {
        case 0xff20: case 0xff21: case 0xff23: case 0xff24:
            paramCount = 1;
            break;
        case 0xff22: case 0xff25:
            paramCount = 2;
            break;
    }
    return paramCount;
}
