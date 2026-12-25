#include <globaldefs.h>
#include "std_library_functions.h"

// USA: IsControlCode_0206ac6c
extern "C" ARM int IsControlCode_0206ac6c(void* window, void* text) {
    unsigned short code;
    memcpy(&code, text, 2);
    return (code & 0xff00) == 0xff00;
}
