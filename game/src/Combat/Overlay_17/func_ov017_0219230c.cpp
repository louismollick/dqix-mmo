#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void SetGameObjectPolygonID_ov017_021923e0(void* gameObject, unsigned int polygonID);
extern unsigned short data_ov017_021d618e[8];

// USA: SetPartyMemberPolygonID_ov017_0219230c
extern "C" ARM void SetPartyMemberPolygonID_ov017_0219230c(int gameResources, int memberIndex, unsigned int polygonID) {
    int isPartyMember;
    if (memberIndex >= 0 && memberIndex <= 3) {
        isPartyMember = 1;
    } else {
        isPartyMember = 0;
    }
    if (!isPartyMember) {
        return;
    }

    GameState* gameState = GameState::GetInstance();
    short partObjectIndices[8];
    int i;
    int copiesLeft = 8;
    unsigned short* copyTarget = (unsigned short*)partObjectIndices;
    unsigned short* copySource = data_ov017_021d618e;
    do {
        unsigned short copiedIndex = *copySource;
        copySource++;
        copiesLeft--;
        *copyTarget = copiedIndex;
        copyTarget++;
    } while (copiesLeft);

    partObjectIndices[0] = memberIndex;
    partObjectIndices[1] = memberIndex * 0xc + 0x13;
    partObjectIndices[2] = memberIndex * 0xc + 0x14;
    partObjectIndices[3] = memberIndex * 0xc + 0x15;
    partObjectIndices[4] = memberIndex * 0xc + 0x1b;
    partObjectIndices[5] = memberIndex * 0xc + 0x1c;
    partObjectIndices[6] = memberIndex * 0xc + 0x1d;

    for (i = 0; partObjectIndices[i] > -1; i++) {
        GameObject* part = gameState->GetGameObjectByIndex(partObjectIndices[i]);
        if (part) {
            SetGameObjectPolygonID_ov017_021923e0(part, polygonID);
        }
    }
}
