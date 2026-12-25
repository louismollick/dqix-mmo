#include <globaldefs.h>

struct Struct_02087a9c {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x40];
    int : 9;
    int charmBuff_59_1_ : 3;
};

extern "C" void ClearCharmBuff_02087b14(void* stats);

// USA: ChangeCharmBuff_02087a9c
extern "C" ARM int ChangeCharmBuff_02087a9c(struct Struct_02087a9c* stats, int stages) {
    int stage = stats->charmBuff_59_1_ + stages;
    if (stage > 2) stage = 2;
    if (stage < -2) stage = -2;
    if (stage == 0) {
        ClearCharmBuff_02087b14(stats);
        return 0;
    }
    stats->charmBuff_59_1_ = stage;
    *((unsigned char*)stats + 0x71) = 6;
    *((unsigned char*)stats + 0x94) = 0;
    stats->statusFlags_14_ |= 0x2000;
    return stats->charmBuff_59_1_;
}
