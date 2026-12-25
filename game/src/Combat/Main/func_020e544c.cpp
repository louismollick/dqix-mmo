#include <globaldefs.h>

struct Struct_020e53bc_3 {
    unsigned int header_0_;
};

// USA: GetNounTableEntriesSize_020e544c
extern "C" ARM unsigned int GetNounTableEntriesSize_020e544c(struct Struct_020e53bc_3* nounTable) {
    return (nounTable->header_0_ & 0xFFF) << 4;
}
