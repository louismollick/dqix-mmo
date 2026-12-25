#include <globaldefs.h>

struct Struct_020d3108 {
    unsigned int remainingLength_0_;
    char* pDestination_4_;
};

// USA: AppendBoundedText_020d3108
extern "C" ARM void AppendBoundedText_020d3108(struct Struct_020d3108* output, char* text, int count) {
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
            output->pDestination_4_[i] = text[i];
            i++;
        } while (i < writeCount);
    }
    output->remainingLength_0_ = output->remainingLength_0_ - writeCount;
    output->pDestination_4_ = output->pDestination_4_ + count;
}
