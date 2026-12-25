#include <globaldefs.h>
extern "C" void RefreshPartyMemberColors_02073240(int);

// USA: RefreshAllPartyMemberColors_020732a8
extern "C" ARM void RefreshAllPartyMemberColors_020732a8(void) {
    int i;
    for (i = 0; i < 4; i++) {
        RefreshPartyMemberColors_02073240((int)(i));
    }
}
