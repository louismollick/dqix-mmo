#include <globaldefs.h>

extern "C" void* CopyPattyMember_02086868(void*, void*);

struct PattyMember_02086a04_2 {
    signed char id_0_0_ : 6;
    char unknown_1_[0x23c - 1];
};

struct Party_02086a04 {
    char unknown_0_[0xf80];
    struct PattyMember_02086a04_2 pattyMembers_f80_[13];
    unsigned char pattyMemberCount_2c8c_;
};

// USA: RemovePattyMember_02086a04
extern "C" ARM int RemovePattyMember_02086a04(struct Party_02086a04* party, int id) {
    if (id < 0) return 0;
    int isRemoved = 0;
    unsigned char i;
    for (i = 0; i < party->pattyMemberCount_2c8c_; i++) {
        struct PattyMember_02086a04_2* pattyMember = &party->pattyMembers_f80_[i];
        if (id == pattyMember->id_0_0_) {
            pattyMember->id_0_0_ = -1;
            party->pattyMemberCount_2c8c_--;
            isRemoved = 1;
            break;
        }
    }
    if (isRemoved) {
        unsigned char i;
        for (i = 0; i < party->pattyMemberCount_2c8c_; i++) {
            struct PattyMember_02086a04_2* freedMember = &party->pattyMembers_f80_[i];
            if (freedMember->id_0_0_ < 0) {
                int nextIndex = i + 1;
                struct PattyMember_02086a04_2* nextMember = &party->pattyMembers_f80_[nextIndex];
                CopyPattyMember_02086868(freedMember, nextMember);
                nextMember->id_0_0_ = -1;
            }
        }
    }
    return isRemoved;
}
