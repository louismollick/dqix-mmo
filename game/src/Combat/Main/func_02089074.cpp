#include <globaldefs.h>

struct Struct_02089074 {
    unsigned int unknown_0_0_ : 20;
    unsigned int hasSchizofanic_2_4_ : 1;
    unsigned int hasMistMe_2_5_ : 1;
    unsigned int unknown_2_6_ : 10;
};

// USA: SetSoulAsylum_02089074
extern "C" ARM void SetSoulAsylum_02089074(unsigned char* stats) {
    struct Struct_02089074* statusFlags;
    stats[0x7a] = 3;
    stats[0x9d] = 0;
    *(int*)(stats + 0x18) |= 0x40;
    statusFlags = (struct Struct_02089074*)(stats + 0x14);
    statusFlags->hasSchizofanic_2_4_ = 0;
    statusFlags->hasMistMe_2_5_ = 0;
}
