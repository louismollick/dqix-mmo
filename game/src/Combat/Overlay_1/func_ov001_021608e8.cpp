#include <globaldefs.h>

extern "C" int GetMessageWindow_020421a0();
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);

// USA: func_ov001_021608e8
extern "C" ARM int func_ov001_021608e8(void* arg0) {
    enum { Enum_ov001_021608e8_2460 = 0x99c };
    int var0 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    *(int*)(GetMessageWindow_020421a0() + Enum_ov001_021608e8_2460) = var0;
    return 1;
}
