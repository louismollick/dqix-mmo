#include <globaldefs.h>

#define FIELD_OFFSET 0x4331

// USA: func_ov017_0218d4ec
extern "C" ARM int func_ov017_0218d4ec(void* arg0, int arg1) {
    unsigned char* var0 = (unsigned char*)arg0 + FIELD_OFFSET;
    return *var0 & (1 << arg1);
}
