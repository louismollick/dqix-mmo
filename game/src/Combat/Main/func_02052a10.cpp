#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void func_020426bc(void*, void*, int);

// USA: ConvertMemberNameToGlyphIndices_02052a10
extern "C" ARM void* ConvertMemberNameToGlyphIndices_02052a10(char* member) {
    memset(member + 0x141, 0, 0xc);
    func_020426bc(*(void**)(member + 0x134), member + 0x141, 1);
    return member + 0x141;
}
