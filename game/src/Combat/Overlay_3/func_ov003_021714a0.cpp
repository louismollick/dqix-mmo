#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

class Struct_ov003_0216c00c {
public:
    virtual void inline_ov003_0216c00c_12();
};
typedef void (Struct_ov003_0216c00c::*Type_01ff91ac_2)();

extern Type_01ff91ac_2 gTagModeStateHandlers_ov003_0218070c[12];
extern Type_01ff91ac_2 gNullMemberFunctionPointer_020e6d5c;
extern int gIsTagModeStateHandlersInitialized_ov003_02180cc4;

extern "C" void* func_0202ae18(void);
extern "C" void func_ov017_021d48f0(void* arg0);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" void* func_0202ae24(void);
extern "C" int GetLocalWirelessState_0202ba00(int* wireless);
extern "C" void ResetLocalWirelessLink_0202dd28(void);

// USA: func_ov003_021714a0
extern "C" ARM int func_ov003_021714a0(Struct_ov003_0216c00c* arg0) {
    void* var0 = func_0202ae18();
    func_ov017_021d48f0(func_0202ae24());

    if (GetLocalWirelessState_0202ba00((int*)var0) == -1) {
        ResetLocalWirelessLink_0202dd28();
        StopLocalWireless_0202b0f4(var0);
        return 0;
    }

    if (!(gIsTagModeStateHandlersInitialized_ov003_02180cc4 & 1)) {
        gTagModeStateHandlers_ov003_0218070c[11] = gNullMemberFunctionPointer_020e6d5c;
        gIsTagModeStateHandlersInitialized_ov003_02180cc4 |= 1;
    }

    unsigned char var1 = *(unsigned char*)arg0;
    (arg0->*gTagModeStateHandlers_ov003_0218070c[var1])();
    return 1;
}
