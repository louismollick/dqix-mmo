#include <globaldefs.h>

struct Struct_ov003_0215570c {
    char unknown_0_[0x20];
    int* pVocations_20_;
};

// USA: CountAbbeyVocations_ov003_0215570c
extern "C" ARM int CountAbbeyVocations_ov003_0215570c(struct Struct_ov003_0215570c* abbey) {
    int count = 0;
    for (unsigned char i = 0; i < 0xc; i++) {
        if (abbey->pVocations_20_[i] != 0) count++;
    }
    return count;
}
