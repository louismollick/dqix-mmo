#include <globaldefs.h>

extern "C" void RemovePartyMember_ov017_02190264(void* gameResources, int memberIndex);

// USA: RemoveAllPartyMembers_ov017_02190238
extern "C" ARM void RemoveAllPartyMembers_ov017_02190238(void* gameResources) {
    for (int i = 0; i < 4; i++) {
        RemovePartyMember_ov017_02190264(gameResources, i);
    }
}
