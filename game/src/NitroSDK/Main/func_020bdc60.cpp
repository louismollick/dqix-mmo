#include <globaldefs.h>
extern "C" void WaitForSoundCommandBatch_020d2680(unsigned int);

extern "C" int func_020d26ec(void);
extern "C" void SendSoundCommands_020d24c4(int);

// USA: func_020bdc60
extern "C" ARM void func_020bdc60() {
    int var0 = func_020d26ec();
    SendSoundCommands_020d24c4(1);
    WaitForSoundCommandBatch_020d2680((unsigned int)(var0));
}
