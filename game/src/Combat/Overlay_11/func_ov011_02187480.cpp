#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMessageWindow_020421a0();
extern "C" unsigned int SetScriptRefInt_ov011_02184c68(unsigned int, unsigned int);

// USA: func_ov011_02187480
extern "C" ARM int func_ov011_02187480(unsigned int arg0) {
    int var0 = *(int*)((char*)GetMessageWindow_020421a0() + R(0x870, 0x9a0));
    int var1 = 1;
    if (var0 == 0 || var0 == 3) var1 = 0;
    SetScriptRefInt_ov011_02184c68(arg0, var1);
    return 1;
}
