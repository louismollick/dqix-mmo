#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_02156558_336 = 0x144, Enum_ov000_02156558_2384 = 0x8b8 };
#else
enum { Enum_ov000_02156558_336 = 0x150, Enum_ov000_02156558_2384 = 0x950 };
#endif
#include "GameState/GameState.h"
#include "Util/Random.h"

extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" int IsCombatantIncapacitated_ov000_02155f9c(struct Random* battle, int combatantIndex, int isConfusionCounted);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int HasRoughNTumble_ov000_02156404(GameObject* combatant);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
int NextRandomMax(struct Random* random, int maximum);

extern unsigned char gCounterAttackOddsByVocation_ov000_02182ab8[];

// USA: func_ov000_02156558
extern "C" ARM int func_ov000_02156558(struct Random* arg0, int arg1) {
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)arg0) != 0) {
        return 0;
    }

    GameState* var0 = GameState::GetInstance();
    int var1 = (arg1 >= 0 && arg1 <= 3) ? 1 : 0;
    if (!var1) {
        return 0;
    }

    if (IsCombatantIncapacitated_ov000_02155f9c(arg0, arg1, 0) != 0) {
        return 0;
    }

    GameObject* var2 = GetPartyMemberBaseByIndex_0200ff1c(var0, arg1);
    if (var2 == 0) {
        return 0;
    }

    if (HasRoughNTumble_ov000_02156404(var2)) {
        short var3 = *(short*)((char*)arg0 + 0x8e00 + 0x6e);
        if (var3 >= 0x32) {
            if (var3 < 0x4b) return 1;
        }
        return 0;
    }

    if (HasLearnedSkillEntry_02083b00(*(unsigned char**)((char*)var2 + Enum_ov000_02156558_336), 0x36) == 0) {
        return 0;
    }

    int var4 = *(int*)((char*)(*(void**)((char*)var2 + Enum_ov000_02156558_336)) + Enum_ov000_02156558_2384);
    int var5 = gCounterAttackOddsByVocation_ov000_02182ab8[var4];
    return NextRandomMax(arg0, var5) == 1;
}
