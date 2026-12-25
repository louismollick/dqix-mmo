#include <globaldefs.h>

struct NitroVM;
void NitroVM_CancelCommand(struct NitroVM*);

// USA: func_020c0100
extern "C" ARM void func_020c0100(void* arg0) {
    NitroVM_CancelCommand((struct NitroVM*)((char*)arg0 + 0x5c));
}
