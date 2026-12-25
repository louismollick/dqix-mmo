#include <globaldefs.h>

extern "C" int GetMessageWindow_020421a0();
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: func_ov001_0215e414
extern "C" ARM int func_ov001_0215e414(void* arg0) {
    enum { Enum_ov001_0215e414_88 = 0x58 };
    int var0 = GetMessageWindow_020421a0();
    if (var0 == 0) return 0;
    unsigned char var1 = **(unsigned char**)(var0 + Enum_ov001_0215e414_88);
    SetScriptRefInt_ov017_021d6134(arg0, var1);
    return 1;
}
