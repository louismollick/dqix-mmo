#include <globaldefs.h>

// USA: RequestAccoladeDisplayClose_ov023_021eb414
extern "C" ARM void RequestAccoladeDisplayClose_ov023_021eb414(char* display) {
    if (*(unsigned char*)(display + 0x44a) != 0) return;
    *(unsigned char*)(display + 0x44a) = 1;
    *(unsigned char*)(display + 0x431) = 2;
    *(unsigned char*)(display + 0x432) = 0;
}
