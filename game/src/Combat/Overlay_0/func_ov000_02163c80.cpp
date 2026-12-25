#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov000_02163c80_672 = 0x21c };
#else
enum { Enum_ov000_02163c80_672 = 0x2a0 };
#endif

#include "GameState/GameState.h"

struct Struct_ov000_02163c80 { char unknown_0_[Enum_ov000_02163c80_672]; unsigned char* pBattleSetup_2a0_; };

struct Struct_0201bdac_4;
struct Struct_02010088;
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int IsPartyDead_02086b98(struct Struct_0201bdac_4* party);
extern "C" int IsDead_02010088(struct Struct_02010088* object);

// USA: IsMapBossKeptAfterDefeat_ov000_02163c80
extern "C" ARM int IsMapBossKeptAfterDefeat_ov000_02163c80(struct Struct_ov000_02163c80* battleScene, int isBattleMembersOnly) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_0201bdac_4* party = (struct Struct_0201bdac_4*)GetParty_02010828(gameState);
    int isOutsidePartyDead = 1;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
        if (partyMember == NULL) continue;
        if (IsPartyMemberInBattle_020a35e0(battleScene->pBattleSetup_2a0_, i & 0xff)) continue;
        if (!(**(int**)((char*)partyMember + 0x130) & 1)) isOutsidePartyDead = 0;
    }
    int isPartyDead = IsPartyDead_02086b98(party) != 0;
    if (isBattleMembersOnly) {
        isPartyDead = 1;
        for (j = 0; j < 4; j++) {
            GameObject* battleMember = gameState->GetCombatantByIndex(j);
            if (battleMember == NULL) continue;
            if (!IsPartyMemberInBattle_020a35e0(battleScene->pBattleSetup_2a0_, j & 0xff)) continue;
            if (!IsDead_02010088((struct Struct_02010088*)battleMember)) isPartyDead = 0;
        }
    }
    if (isPartyDead && !isOutsidePartyDead) {
        unsigned char* battleSetup = battleScene->pBattleSetup_2a0_;
        if (battleSetup[0x24] != 0 || battleSetup[0x25] != 0) return 1;
    }
    return 0;
}
