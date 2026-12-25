#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0206b804_6592 = 0x17f0, Enum_0206b804_6605 = 0x17fe, Enum_0206b804_64 = 0xc, Enum_0206b804_6493 = 0x178b };
#else
enum { Enum_0206b804_6592 = 0x19c0, Enum_0206b804_6605 = 0x19cd, Enum_0206b804_64 = 0x40, Enum_0206b804_6493 = 0x195d };
#endif

extern const signed char data_020e7e10[];
extern const signed char data_020e7e1c[];

// USA: GetMessageWindowShakeOffset_0206b804
extern "C" ARM void GetMessageWindowShakeOffset_0206b804(char* messageWindow, int* offsetX, int* offsetY) {
    *offsetY = 0;
    *offsetX = 0;
    if (*(unsigned char*)(messageWindow + Enum_0206b804_6592) != 0) {
        int shakeStep;
        *(unsigned char*)(messageWindow + Enum_0206b804_6605) = 1;
        *(int*)(messageWindow + Enum_0206b804_64) = 0;
        shakeStep = *(unsigned char*)(messageWindow + Enum_0206b804_6493) & 3;
        *offsetX = data_020e7e10[shakeStep];
        *offsetY = data_020e7e1c[shakeStep];
    }
}
