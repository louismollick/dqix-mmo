#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetEnemyByID_ov000_021536f8(int battle, int index);
struct Struct_020885b4;
extern "C" int IsPoisoned_020885b4(struct Struct_020885b4* stats);
struct Struct_02088514;
extern "C" int IsEnvenomated_02088514(struct Struct_02088514* stats);
struct Struct_ov024_021df454_2;
extern "C" int IsDazzled_ov024_021df6ec(struct Struct_ov024_021df454_2* combatant);
struct Struct_ov024_021dced0_2;
extern "C" int IsSpellcastingBlocked_ov024_021dd010(struct Struct_ov024_021dced0_2* combatant);

struct Struct_ov024_021f3564 {
    signed int attackBuff_0_0_ : 3;
    signed int defenseBuff_0_3_ : 3;
    signed int agilityBuff_0_6_ : 3;
    signed int charmBuff_1_1_ : 3;
    signed int magicalMightBuff_1_4_ : 3;
    signed int magicalMendingBuff_1_7_ : 3;
    signed int spellResistanceBuff_2_2_ : 3;
    signed int breathResistanceBuff_2_5_ : 3;
    signed int blockChanceBuff_3_0_ : 3;
    signed int evasionBuff_3_3_ : 3;
};

struct Struct_ov024_021f3564_2 { int unknown_0_; };

// USA: func_ov024_021f3564
extern "C" ARM int func_ov024_021f3564(struct Struct_ov024_021f3564_2* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	GameObject* var0 = GetEnemyByID_ov000_021536f8(arg0->unknown_0_, arg1);
	if (!var0) return 0;
	int var1 = 0;
	if (IsPoisoned_020885b4((struct Struct_020885b4*)var0->currentStats_)) var1++;
	if (IsEnvenomated_02088514((struct Struct_02088514*)var0->currentStats_)) var1++;
	if (IsDazzled_ov024_021df6ec((struct Struct_ov024_021df454_2*)var0)) var1++;
	if (IsSpellcastingBlocked_ov024_021dd010((struct Struct_ov024_021dced0_2*)var0)) var1++;
	struct Struct_ov024_021f3564* var2 = (struct Struct_ov024_021f3564*)((char*)var0->currentStats_ + 0x58);
	if (var2->attackBuff_0_0_ < 0) var1++;
	if (var2->defenseBuff_0_3_ < 0) var1++;
	if (var2->agilityBuff_0_6_ < 0) var1++;
	if (var2->charmBuff_1_1_ < 0) var1++;
	if (var2->magicalMightBuff_1_4_ < 0) var1++;
	if (var2->magicalMendingBuff_1_7_ < 0) var1++;
	if (var2->spellResistanceBuff_2_2_ < 0) var1++;
	if (var2->breathResistanceBuff_2_5_ < 0) var1++;
	if (var2->evasionBuff_3_3_ < 0) var1++;
	if (var2->blockChanceBuff_3_0_ < 0) var1++;
	int var3;
	if (var1 <= 0) {
		var3 = 0;
	} else {
		var3 = 1;
		*arg3 = var3;
		*arg4 = (short)arg1;
	}
	return var3;
}
