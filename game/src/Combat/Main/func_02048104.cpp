#include <globaldefs.h>

extern "C" void InitPartyMember_02037d10(void* partyMember);

struct Struct_02048104 {
    unsigned short flags_0_;   // 0x0
};

// USA: InitPlayer_02048104
extern "C" ARM void InitPlayer_02048104(struct Struct_02048104* partyMember) {
    InitPartyMember_02037d10(partyMember);
    partyMember->flags_0_ |= 0x200;
}
