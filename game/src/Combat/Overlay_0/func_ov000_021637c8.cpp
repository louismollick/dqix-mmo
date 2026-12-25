#include <globaldefs.h>

#define REGION_OFFSET_0 0x773c
#define REGION_OFFSET_1 0x7740

#include "std_library_functions.h"

// USA: func_ov000_021637c8
extern "C" ARM void func_ov000_021637c8(void* arg0) {
    memset((char*)arg0 + REGION_OFFSET_0, -1, 4);
    memset((char*)arg0 + REGION_OFFSET_1, 0, 4);
}
