#include <globaldefs.h>
#include "std_library_functions.h"

// USA: SetTextWindowMargins_0204c770
extern "C" ARM void SetTextWindowMargins_0204c770(char* textWindow, void* margins) {
    memset(textWindow + 0xdb, 0, 4);
    if (margins == NULL) return;
    memcpy(textWindow + 0xdb, margins, 4);
}
