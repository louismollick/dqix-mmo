#include <globaldefs.h>

enum { Enum_ov004_0216768c_712 = 0x2c8 };

extern "C" int GetMessageWindow_020421a0(void);

// USA: func_ov004_0216768c
extern "C" ARM int func_ov004_0216768c(void)
{
    *(int*)((char*)GetMessageWindow_020421a0() + Enum_ov004_0216768c_712) = 1;
    return 0;
}
