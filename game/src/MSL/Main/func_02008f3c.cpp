#include <globaldefs.h>

// USA: GetAbsoluteValue_02008f3c
extern "C" ARM double GetAbsoluteValue_02008f3c(double value) {
    ((unsigned int*)&value)[1] &= 0x7fffffff;
    return value;
}
