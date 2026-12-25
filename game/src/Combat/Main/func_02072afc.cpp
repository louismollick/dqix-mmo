#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"

struct Struct_02052e2c;
struct PartyMember_02052e14;
extern "C" short* GetAppearance_02052e2c(Struct_02052e2c* gameObject);
extern "C" short* GetEquippedItems_02052e14(PartyMember_02052e14* gameObject);

struct PartObjectIndices_020e8878 {
    int indices_0_[11];
};
extern PartObjectIndices_020e8878 gInitialPartyMemberPartObjectIndices_020e8878;

// USA: GetPartyMemberModelParts_02072afc
extern "C" ARM void GetPartyMemberModelParts_02072afc(int memberIndex, int* partObjectIndices, short* partModelIds) {
    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (partyMemberBase == NULL) return;
    short* appearance = GetAppearance_02052e2c((Struct_02052e2c*)partyMemberBase);
    if (appearance == NULL) return;
    short* equippedItems = GetEquippedItems_02052e14((PartyMember_02052e14*)partyMemberBase);
    PartObjectIndices_020e8878 objectIndices = gInitialPartyMemberPartObjectIndices_020e8878;
    int partIndexBase = memberIndex * 12;
    objectIndices.indices_0_[0] = memberIndex;
    objectIndices.indices_0_[1] = partIndexBase + 19;
    objectIndices.indices_0_[2] = partIndexBase + 20;
    objectIndices.indices_0_[3] = partIndexBase + 21;
    objectIndices.indices_0_[4] = partIndexBase + 22;
    objectIndices.indices_0_[5] = partIndexBase + 23;
    objectIndices.indices_0_[6] = partIndexBase + 25;
    objectIndices.indices_0_[7] = partIndexBase + 27;
    objectIndices.indices_0_[8] = partIndexBase + 28;
    objectIndices.indices_0_[9] = partIndexBase + 29;
    short modelIds[11] = {
        equippedItems[0], equippedItems[1], equippedItems[2], equippedItems[3], equippedItems[3],
        equippedItems[4], equippedItems[5], equippedItems[6], equippedItems[7], equippedItems[8], equippedItems[9]
    };
    for (int i = 0; i < 11; i++) {
        partObjectIndices[i] = objectIndices.indices_0_[i];
        partModelIds[i] = modelIds[i];
    }
    if (partModelIds[0] < 0) partModelIds[0] = 1000;
    if (partModelIds[1] < 0) partModelIds[1] = 8001;
    if (partModelIds[6] < 0) partModelIds[6] = 994;
    if (partModelIds[5] < 0) {
        partModelIds[5] = appearance[11];
        if (partModelIds[5] < 0) partModelIds[5] = 8010;
    }
}
