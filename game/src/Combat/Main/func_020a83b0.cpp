#include <globaldefs.h>

struct Struct_020a83b0_2 {
    unsigned char unknown_0_;
    unsigned char listIndex_1_;
    unsigned char unknown_2_[0x2a];
};

struct Struct_020a83b0 {
    struct Struct_020a83b0_2 *pDestinations_0_;
    unsigned short unknown_4_;
    unsigned short destinationCount_6_;
};

// USA: FindTeleportDestinationByListIndex_020a83b0
extern "C" ARM struct Struct_020a83b0_2* FindTeleportDestinationByListIndex_020a83b0(struct Struct_020a83b0 *destinationList, int listIndex) {
    int i;
    if (listIndex < 0) {
        return 0;
    }
    for (i = 0; i < destinationList->destinationCount_6_; i++) {
        struct Struct_020a83b0_2 *destination = &destinationList->pDestinations_0_[i];
        if (listIndex == destination->listIndex_1_) {
            return destination;
        }
    }
    return 0;
}
