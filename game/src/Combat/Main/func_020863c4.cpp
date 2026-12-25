#include <globaldefs.h>

// USA: ClearPartyMemberFlagsAndRefillHPAndMP_020863c4
extern "C" ARM void ClearPartyMemberFlagsAndRefillHPAndMP_020863c4(unsigned char* memberData) {
    *(int*)(memberData + 0x18) = 0;
    *(unsigned short*)(memberData + 0x1c) = *(unsigned short*)(memberData + 0x6c);
    *(unsigned short*)(memberData + 0x1e) = *(unsigned short*)(memberData + 0x6e);
}
