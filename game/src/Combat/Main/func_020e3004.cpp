#include <globaldefs.h>

/** One lock. All bytes: the table starts at an odd address. */
struct Struct_020e3004_2 {
    unsigned char ownerObjectIndex_0_;
    unsigned char lockId_1_;
    unsigned char state_2_;
    unsigned char unknown_3_;
};
extern "C" void func_020e303c(struct Struct_020e3004_2* arg0);

struct Struct_020e3004 {
    struct Struct_020e3004_2 locks_0_[8];
    unsigned char unknown_20_[8];
};

// USA: func_020e3004
extern "C" ARM void func_020e3004(struct Struct_020e3004 *arg0) {
    for (int i = 0; i < 8; i++) {
        func_020e303c(&arg0->locks_0_[i]);
        arg0->unknown_20_[i] = 0;
    }
}
