#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void ResetExperienceAdjustTableLoad_ov023_021f5410(void*);

// USA: func_ov023_021f52c8
extern "C" ARM void func_ov023_021f52c8(void* arg0) {
    ResetExperienceAdjustTableLoad_ov023_021f5410(arg0);
    memset(arg0, 0, 0xc);
    *(int*)((char*)arg0 + 0x10) = -1;
    ResetExperienceAdjustTableLoad_ov023_021f5410(arg0);
}
