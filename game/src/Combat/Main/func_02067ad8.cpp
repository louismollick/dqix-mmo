#include <globaldefs.h>
#include "std_library_functions.h"

// USA: IsLineEndCode_02067ad8
extern "C" ARM int IsLineEndCode_02067ad8(int window, void* text) {
    unsigned short code;
    memcpy(&code, text, 2);
    if (code >= 0xff01 && code <= 0xff18) return 1;
    return (code & 0xffe0) == 0xffe0;
}
