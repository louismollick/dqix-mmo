#include <globaldefs.h>

struct Struct_020d30b4 {
    unsigned int remainingLength_0_;
    char* pDestination_4_;
};

// USA: AppendRepeatedBoundedChar_020d30b4
extern "C" ARM void AppendRepeatedBoundedChar_020d30b4(struct Struct_020d30b4* output, char character, int count) {
    unsigned int i;
    unsigned int writeCount;
    if (count <= 0) {
        return;
    }
    writeCount = output->remainingLength_0_;
    if (writeCount > (unsigned int)count) {
        writeCount = count;
    }
    i = 0;
    if (i < writeCount) {
        do {
            output->pDestination_4_[i] = character;
            i++;
        } while (i < writeCount);
    }
    output->remainingLength_0_ = output->remainingLength_0_ - writeCount;
    output->pDestination_4_ = output->pDestination_4_ + count;
}
