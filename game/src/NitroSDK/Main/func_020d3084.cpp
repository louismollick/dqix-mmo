#include <globaldefs.h>


struct Struct_020d3084 {
    int remainingLength_0_;
    unsigned char* pDestination_4_;
};

// USA: AppendBoundedChar_020d3084
extern "C" ARM void AppendBoundedChar_020d3084(struct Struct_020d3084* output, int character) {
    if (output->remainingLength_0_ != 0) {
        *output->pDestination_4_ = character;
        output->remainingLength_0_--;
    }
    output->pDestination_4_++;
}
