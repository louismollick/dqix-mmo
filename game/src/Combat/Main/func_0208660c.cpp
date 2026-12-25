#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_0208660c_2;
extern "C" void func_020a0948(struct Struct_0208660c_2* arg0);

struct Struct_0208660c;
extern "C" void func_020a093c(struct Struct_0208660c* arg0, int arg1, int arg2, short arg3);

extern "C" void func_0207c258(void* arg0);
extern "C" void InitPattyMember_02086404(void* pattyMember);

// USA: InitParty_0208660c
extern "C" ARM void InitParty_0208660c(char* party) {
    memset(party + 0xc, -1, 0x130);
    memset(party + 0x13c, 0, 0x98);
    func_020a0948((struct Struct_0208660c_2*)(party + 0));
    func_020a093c((struct Struct_0208660c*)(party + 0), (int)(party + 0xc), (int)(party + 0x13c), 0x98);

    func_0207c258(party + 0x1d4);

    memset(party + 0xe10, -1, 0xbc);
    memset(party + 0x2cc + 0xc00, 0, 0x5e);
    func_020a0948((struct Struct_0208660c_2*)(party + 0x204 + 0xc00));
    func_020a093c((struct Struct_0208660c*)(party + 0x204 + 0xc00), (int)(party + 0xe10), (int)(party + 0x2cc + 0xc00), 0x5e);

    *(int*)(party + 0xf68) = 0;
    *(int*)(party + 0xf6c) = 0;
    *(int*)(party + 0xf70) = 0;
    *(int*)(party + 0xf74) = 0;
    *(unsigned char*)(party + 0xf7c) = 0;

    for (int i = 0; i < 0xd; i++) {
        InitPattyMember_02086404(party + 0xf80 + i * 0x23c);
    }

    *(unsigned char*)(party + 0x2000 + 0xc8c) = 0;

    for (int i = 0; i < 3; i++) {
        memset(party + 0xf2c + i * 0x14, 0, 0x14);
        *(signed char*)(party + 0xf3c + i * 0x14) = -1;
    }

    for (unsigned char i = 0; i < 7; i++) {
        *(signed char*)(party + 0x2000 + 0xc8d + i) = -1;
    }

    *(unsigned char*)(party + 0x2000 + 0xc8d) = 3;
    *(int*)(party + 0x2000 + 0xc94) = 0x452;
    *(unsigned char*)(party + 0xf7d) = 0;
}
