#include <globaldefs.h>

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


extern "C" void func_020c9be0(void);
extern short gIsResetAcknowledged_02111668;

// USA: func_020c9890
extern "C" ARM void func_020c9890(int arg0, unsigned int arg1) {
    if ((((arg1 & 0x7f00) << 8) >> 16) == 0x10) {
        gIsResetAcknowledged_02111668 = 1;
        return;
    }
    func_020c9be0();
}
