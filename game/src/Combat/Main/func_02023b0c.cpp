#include <globaldefs.h>
enum { Enum_02023b0c_1913 = 0x779 };
enum { Enum_02023b0c_2490 = 0x9ba };

#include "std_library_functions.h"

// USA: SetMinimapName_02023b0c
extern "C" ARM void SetMinimapName_02023b0c(char* subScreenDisplay, char* minimapName) {
    if (minimapName == NULL) return;
    if (strcmp(minimapName, subScreenDisplay + 2) == 0) {
        ((unsigned char*)subScreenDisplay)[0x12] = 0;
    } else {
        ((unsigned char*)subScreenDisplay)[0x12] = 1;
    }
    if (((unsigned char*)subScreenDisplay)[0x12] != 0) {
        subScreenDisplay[Enum_02023b0c_1913] = 0;
        subScreenDisplay[Enum_02023b0c_2490] = 0;
    }
    strcpy(subScreenDisplay + 2, minimapName);
}
