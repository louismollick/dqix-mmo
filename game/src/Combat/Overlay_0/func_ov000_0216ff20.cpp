#include <globaldefs.h>

// USA: SetPartyMemberPanelInactiveCause_ov000_0216ff20
extern "C" ARM void SetPartyMemberPanelInactiveCause_ov000_0216ff20(char* panel, unsigned char inactiveCause) {
    *(unsigned char*)(panel + 0x25) = inactiveCause;
}
