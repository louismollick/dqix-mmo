#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" int func_02032370(int arg0);

struct Struct_ov017_021970a0 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov017_021970a0_2 {
    unsigned int deftness_0_0_ : 10;
    unsigned int unknown_1_2_ : 22;
};

// USA: RollSurpriseSide_ov017_021970a0
extern "C" ARM int RollSurpriseSide_ov017_021970a0(int surpriseSide) {
    GameState* gameState = GameState::GetInstance();
    GetBTRandom();
    struct Struct_ov017_021970a0* party = (struct Struct_ov017_021970a0*)GetParty_02010828(gameState);

    int highestDeftness = 0;
    for (int i = 0; i < party->memberCount_f7c_; i++) {
        GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, party->memberObjectIndices_f78_[i]);
        if (partyMember == NULL) continue;
        int* status = *(int**)((char*)partyMember + 0x130);
        if (*status & 1) continue;
        void* memberData = func_02053c6c((unsigned char*)partyMember);
        if (memberData == NULL) continue;
        unsigned int deftness = ((struct Struct_ov017_021970a0_2*)((char*)memberData + 4))->deftness_0_0_;
        if (highestDeftness < deftness) highestDeftness = deftness;
    }

    if (surpriseSide != 2) {
        float partyBonus = (surpriseSide == 1) ? 10.0f : 0.0f;
        float partyChance = 2.0f + 0.05f * (float)highestDeftness + partyBonus;
        int partyThreshold = (int)partyChance;
        if (func_02032370(100) < partyThreshold) return 1;
    }
    if (surpriseSide == 1) goto ret0;

    {
        float monsterBonus = (surpriseSide == 2) ? 10.0f : 0.0f;
        float monsterChance = 2.0f + monsterBonus;
        int monsterThreshold = (int)monsterChance;
        if (func_02032370(100) < monsterThreshold) return 2;
    }
ret0:
    return 0;
}
