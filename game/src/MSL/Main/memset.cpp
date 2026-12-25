#include <globaldefs.h>

extern "C" void* memset(void* arg0, int arg1, unsigned int arg2) {
    unsigned char* to = (unsigned char*)arg0;
    while (arg2-- != 0) *to++ = arg1;
    return arg0;
}
