#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e8248_12 = 0x4 };
#else
enum { Enum_ov025_021e8248_12 = 0xc };
#endif

struct Struct_ov025_021ef988_34 { char unknown_0_[Enum_ov025_021e8248_12]; char* pBACTState_c_; };
extern struct Struct_ov025_021ef988_34 data_ov025_021ef988;

// USA: RunBACTSetResultEffectScaleCommand_ov025_021e8248
extern "C" ARM int RunBACTSetResultEffectScaleCommand_ov025_021e8248(unsigned char* command) {
    char* settings = data_ov025_021ef988.pBACTState_c_ + 0x540;
    unsigned short effectTransformFlags = *(unsigned short*)(settings + 0x28);
    effectTransformFlags |= 1;
    *(unsigned short*)(settings + 0x28) = effectTransformFlags;
    *(unsigned char*)(settings + 0x34) = command[0xc];
    short* destination = (short*)(settings + 0x2a);
    short* source = (short*)(command + 8);
    unsigned char i = 0;
    while (i < 2) {
        *destination = *source;
        source++;
        destination++;
        i++;
    }
    return 1;
}
