#include <globaldefs.h>

struct Struct_02087b90 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x40];
    int : 12;
    int magicalMightBuff_59_4_ : 3;
};

extern "C" void ClearMagicalMightBuff_02087c08(void* stats);

// USA: ChangeMagicalMightBuff_02087b90
extern "C" ARM int ChangeMagicalMightBuff_02087b90(struct Struct_02087b90* stats, int stages) {
    int stage = stats->magicalMightBuff_59_4_ + stages;
    if (stage > 2) stage = 2;
    if (stage < -2) stage = -2;
    if (stage == 0) {
        ClearMagicalMightBuff_02087c08(stats);
        return 0;
    }
    stats->magicalMightBuff_59_4_ = stage;
    *((unsigned char*)stats + 0x72) = 5;
    *((unsigned char*)stats + 0x95) = 0;
    stats->statusFlags_14_ |= 0x4000;
    return stats->magicalMightBuff_59_4_;
}
