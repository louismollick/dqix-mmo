#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);

// USA: GetObjectZeroAndCompanionIndices_02010038
extern "C" ARM int GetObjectZeroAndCompanionIndices_02010038(GameState* gameState, unsigned char* outMemberObjectIndices) {
    int i;
    int memberCount;
    if (outMemberObjectIndices == NULL) {
        return 0;
    }
    i = 0;
    outMemberObjectIndices[0] = 0;
    memberCount = 1;
    for (; i < 4; i++) {
        if (GetCompanionByIndex_0200ff58(gameState, i) != NULL) {
            outMemberObjectIndices[memberCount] = i;
            memberCount++;
        }
    }
    return memberCount;
}
