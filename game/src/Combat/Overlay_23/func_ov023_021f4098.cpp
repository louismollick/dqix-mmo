#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);

struct PartyMember_0205faf4_11;
extern "C" int IsNPCCompanion_02061bd8(struct PartyMember_0205faf4_11* partyMember);

extern "C" int func_02053c6c(unsigned char* arg0);

extern "C" void __clear(void* arg0, int arg1);

extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);

struct Struct_02053dfc;
extern "C" int func_02053dfc(struct Struct_02053dfc* arg0);

extern "C" unsigned short GetLevel_0202053c(void* gameObject);

extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct LocalWireless_0202b2f0;
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);

extern "C" int func_ov023_021f5578(void* arg0, void* arg1, int arg2);

extern "C" int func_0208538c(unsigned char* arg0);

struct Struct_ov023_021f4098 { void* pPhaseState_0_; int unknown_4_; };
extern "C" struct Struct_ov023_021f4098 _ZZ21inline_ov023_021f4c04vE1s;

// USA: CalculateExperienceShare_ov023_021f4098
extern "C" ARM int CalculateExperienceShare_ov023_021f4098(void* battleScene, int partyMemberIndex, int experienceOverride) {
#if defined(jpn)
 enum {Enum_ov023_021f4098_2240=0xab0, Enum_ov023_021f4098_22528=0x5a00, Enum_ov023_021f4098_204=0xbc, Enum_ov023_021f4098_672=0x21c, Enum_ov023_021f4098_336=0x144};
#else
 enum {Enum_ov023_021f4098_2240=0x8c0, Enum_ov023_021f4098_22528=0x5800, Enum_ov023_021f4098_204=0xcc, Enum_ov023_021f4098_672=0x2a0, Enum_ov023_021f4098_336=0x150};
#endif
    GameState* gameState = GameState::GetInstance();
    struct LocalWireless_0202b2f0* wireless = (struct LocalWireless_0202b2f0*)func_0202ae18();
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
    if (partyMember == 0 || IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)partyMember) != 0) {
        return 0;
    }
    if (func_02053c6c((unsigned char*)partyMember) == 0) {
        return 0;
    }

    float experience = (float)(unsigned int)*(unsigned int*)((char*)battleScene + 0x5000 + Enum_ov023_021f4098_2240);
    float turnCount = (float)(unsigned short)*(unsigned short*)((char*)battleScene + Enum_ov023_021f4098_22528 + Enum_ov023_021f4098_204);
    float levels[4];
    float aliveTurnCounts[4];
    __clear(levels, 0x10);
    __clear(aliveTurnCounts, 0x10);

    int i;
    for (i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)((char*)battleScene + Enum_ov023_021f4098_672), i)) {
            GameObject* battleMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
            if (battleMember != 0 && IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)battleMember) == 0) {
                aliveTurnCounts[i] = (float)(unsigned int)func_02053dfc((struct Struct_02053dfc*)battleMember);
                levels[i] = (float)(unsigned int)GetLevel_0202053c(battleMember);
            }
        }
    }

    float playerCount = 1.0f;
    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        playerCount = 0.0f;
        for (i = 0; i < 4; i++) {
            if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)((char*)battleScene + Enum_ov023_021f4098_672), i) && IsLocalWirelessPlayerJoined_0202c1c0(wireless, i)) {
                playerCount += 1.0f;
            }
        }
    }

    if (experienceOverride != 0) {
        experience = (float)(unsigned int)experienceOverride;
    }

    float boostedExperience = experience * (1.0f + (playerCount - 1.0f) / 10.0f);
    int wholeExperience = (int)boostedExperience;
    int levelAdjustment = func_ov023_021f5578((char*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_ + 0xf4, (void*)wholeExperience, 4);

    float fourthMemberWeight = aliveTurnCounts[3] * (levels[3] + (float)levelAdjustment);
    float thirdMemberWeight = aliveTurnCounts[2] * (levels[2] + (float)levelAdjustment);
    float firstMemberWeight = aliveTurnCounts[0] * (levels[0] + (float)levelAdjustment);
    float secondMemberWeight = aliveTurnCounts[1] * (levels[1] + (float)levelAdjustment);
    float totalWeight = fourthMemberWeight + ((firstMemberWeight + secondMemberWeight) + thirdMemberWeight);

    if (totalWeight == 0.0f) {
        totalWeight = 1.0f;
    }

    float sharedExperience = experience * (1.0f + (playerCount - 1.0f) / 10.0f);
    float shareRatio = ((float)levelAdjustment + levels[partyMemberIndex]) * aliveTurnCounts[partyMemberIndex] / totalWeight;
    float share = sharedExperience * shareRatio;

    if (func_0208538c(*(unsigned char**)((char*)partyMember + Enum_ov023_021f4098_336))) {
        share *= 1.05f;
    }

    int wholeShare = (int)share;
    float shareFraction = share - (float)wholeShare;
    if (0.0f < shareFraction) {
        share += 1.0f;
    }

    if (experienceOverride == 0) {
        for (experienceOverride = 0; experienceOverride < 4; experienceOverride++) {
            if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)((char*)battleScene + Enum_ov023_021f4098_672), experienceOverride)) {
                GetPartyMemberBaseByIndex_0200ff1c(gameState, experienceOverride);
            }
        }
    }

    return (int)share;
}
