#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern char gStringFormat_ov002_0216d2fc[];

// USA: SetAccoladeEntryName_ov002_02168d10
extern "C" ARM void SetAccoladeEntryName_ov002_02168d10(unsigned char* entry, int name) {
    if (name == 0) {
        return;
    }
    memset(entry + 0xc, 0, 0x38);
    int nameLength = func_020d2ff0((const char*)(entry + 0xc));
    sprintf((char*)(entry + 0xc) + nameLength, gStringFormat_ov002_0216d2fc, name);
}
