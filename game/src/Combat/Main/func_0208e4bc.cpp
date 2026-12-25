#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearFieldItemSpots_0208e4bc
extern "C" ARM void ClearFieldItemSpots_0208e4bc(char* fieldItemSpots) {
    memset(fieldItemSpots, 0, 4);
    memset(fieldItemSpots + 0x10, 0, 0x20);
    *(int*)(fieldItemSpots + 4) = 0;
    *(short*)(fieldItemSpots + 8) = 0;
    fieldItemSpots[0xa] = 0;
    *(int*)(fieldItemSpots + 0xc) = 0;
}
