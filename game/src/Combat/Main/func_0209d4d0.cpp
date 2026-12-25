#include <globaldefs.h>

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" void* func_0205ec34(void*);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" int SetScriptRefInt_ov017_021d6134(void*, int);
extern "C" int IsScriptFlagSet_0206eb98(unsigned char*, int);

// USA: func_0209d4d0
extern "C" ARM int func_0209d4d0(void* arg0) {
    void* var0 = func_0205ec34(arg0);
    if (var0 == NULL) return 0;
    int var1 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    int var2 = IsScriptFlagSet_0206eb98((unsigned char*)var0, var1);
    SetScriptRefInt_ov017_021d6134((char*)arg0 + 8, var2);
    return 1;
}
