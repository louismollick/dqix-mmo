#include <globaldefs.h>

struct Struct_02008f3c { int lowWord_0_; unsigned int unknown_4_; int unknown_8_; int unknown_c_; };

// USA: GetAbsoluteValue_02008f3c
extern "C" ARM int GetAbsoluteValue_02008f3c(struct Struct_02008f3c value) {
    char* valueBytes = (char*)&value;
    unsigned int* highWord = (unsigned int*)(valueBytes + 4);
    *highWord &= 0x7fffffff;
    return value.lowWord_0_;
}
