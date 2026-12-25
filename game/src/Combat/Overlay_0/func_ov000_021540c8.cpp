#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"

extern "C" int CollectPartyMemberActionTargets_ov000_021540fc(void*, int, int, int);

// USA: CollectPartyActionTargets_ov000_021540c8
extern "C" ARM int CollectPartyActionTargets_ov000_021540c8(void* battle, void* action, int targetIndices) {
    unsigned char* actionBytes = (unsigned char*)action;
    GameState::GetInstance();
    GetActionTables_020797dc();
    int* actor = *(int**)(actionBytes + 0x10);
    unsigned short actorIndex = *(unsigned short*)((char*)actor + 0x20);
    unsigned short actionId = *(unsigned short*)(actionBytes + 0x0);
    return CollectPartyMemberActionTargets_ov000_021540fc(battle, actorIndex, actionId, targetIndices);
}
