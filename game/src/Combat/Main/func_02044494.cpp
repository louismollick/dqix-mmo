#include <globaldefs.h>
#include "Resource/MessageUpdate.h"
#include "std_library_functions.h"

// USA: IsControlCode_02044494
extern "C" ARM bool IsControlCode_02044494(void* window, void* text) {
    unsigned short code;
    memcpy(&code, text, 2);
    return (code & 0xff00) == 0xff00;
}

