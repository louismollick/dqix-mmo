#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void func_ov017_021bac24(int arg0);
extern "C" void QueueChurchTask_ov017_021ba8e0(int gameResources);
extern "C" void func_ov003_0217e300(int arg0);
extern "C" void func_ov017_021b2c24(int arg0);
extern "C" void QueuePattyMenuTask_ov017_021b65e0(int gameResources, int isPavo);
extern "C" void QueueInnReceptionTask_ov017_0218d77c(int gameResources, int entryMode);
extern "C" void QueueKrakPotTask_ov017_021b146c(int gameResources, int isOpenedFromRecordsMenu);
extern "C" void QueueAbbeyTask_ov017_021c12fc(int gameResources, int isOpenedByPartyMember, int isPacketSkipped);
extern "C" void func_ov017_021a8614(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);

// USA: QueueFacilityTask_0206f6cc
extern "C" ARM int QueueFacilityTask_0206f6cc(unsigned char* facilityTags, int tagIndex) {
    if (tagIndex < 0 || *(int*)(facilityTags + 4) <= tagIndex) {
        return 1;
    }

    int gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());
    unsigned char facilityType = facilityTags[tagIndex];
    switch (facilityType) {
        case 1: func_ov017_021bac24(gameResources); break;
        case 2: QueueChurchTask_ov017_021ba8e0(gameResources); break;
        case 3: func_ov003_0217e300(gameResources); break;
        case 4: func_ov017_021b2c24(gameResources); break;
        case 5: QueuePattyMenuTask_ov017_021b65e0(gameResources, 0); break;
        case 6: QueueInnReceptionTask_ov017_0218d77c(gameResources, 3); break;
        case 7: QueueKrakPotTask_ov017_021b146c(gameResources, 0); break;
        case 8: QueuePattyMenuTask_ov017_021b65e0(gameResources, 1); break;
        case 9: QueueAbbeyTask_ov017_021c12fc(gameResources, 0, 0); break;
        case 10: QueueAbbeyTask_ov017_021c12fc(gameResources, 1, 0); break;
        case 11: func_ov017_021a8614(gameResources, 0, 1, 2, 3, 4); break;
        case 12: QueueInnReceptionTask_ov017_0218d77c(gameResources, 3); break;
        case 0:
        default:
            return 1;
    }
    return 0;
}
