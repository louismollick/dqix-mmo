#include <globaldefs.h>

struct Struct_0202bcf8 {
    char unknown_0_[0x1048];
    signed char lastProtagonistObjectIndexByConsole_1048_[16];
};

// USA: FindConsoleByLastProtagonistObjectIndex_0202bcf8
extern "C" ARM signed char FindConsoleByLastProtagonistObjectIndex_0202bcf8(struct Struct_0202bcf8* wireless, int protagonistObjectIndex) {
    int i;
    for (i = 0; i < 16; i++) {
        if (wireless->lastProtagonistObjectIndexByConsole_1048_[i] == protagonistObjectIndex) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    return i;
}
