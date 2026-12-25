#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void*);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: SetScriptRefToLocalWirelessGuest_ov023_021ea920
extern "C" ARM int SetScriptRefToLocalWirelessGuest_ov023_021ea920(void* scriptRef) {
    void* wireless = func_0202ae18();
    if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
        SetScriptRefInt_ov017_021d6134(scriptRef, 1);
    } else {
        SetScriptRefInt_ov017_021d6134(scriptRef, 0);
    }
    return 1;
}
