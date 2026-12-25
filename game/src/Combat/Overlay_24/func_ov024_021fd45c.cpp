#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_021fa76c;
extern "C" int IsAbleToAct_ov024_021fa76c(struct Struct_021fa76c* combatant);
extern "C" int CanBePutToSleep_0208830c(unsigned char* stats);
extern "C" int IsAsleep_020882f8(unsigned char* currentStats);
extern "C" void AppendStatusChanceEffect_ov024_021fd088(void* tacticAI, float statusChance, int statusEffect);
struct Struct_ov024_021fd1bc;
extern "C" void SetStatusTacticOption_ov024_021fe6b4(struct Struct_ov024_021fd1bc* tacticAI, int statusOption);

struct Struct_ov024_021fd45c { unsigned int unknown_0_0_ : 7; unsigned int unknown_0_7_ : 7; };
struct Struct_ov024_021fd45c_2 { char unknown_0_[0x14]; struct Struct_ov024_021fd45c unknown_14_; };

struct Struct_ov024_021fd45c_3 {
	char unknown_0_[0x64c];
	struct Struct_ov024_021fd45c_2* unknown_64c_;
	char unknown_650_[0x668 - 0x64c - 4];
	GameObject* unknown_668_;
};

// USA: func_ov024_021fd45c
extern "C" ARM void func_ov024_021fd45c(struct Struct_ov024_021fd45c_3* arg0) {
	GameObject* var0 = arg0->unknown_668_;
	if (!IsAbleToAct_ov024_021fa76c((struct Struct_021fa76c*)var0)) return;
	if (!CanBePutToSleep_0208830c((unsigned char*)var0->currentStats_)) return;
	if (IsAsleep_020882f8((unsigned char*)var0->currentStats_)) return;
	float var1 = (float)arg0->unknown_64c_->unknown_14_.unknown_0_7_;
	unsigned char var2 = *(unsigned char*)((char*)var0->currentStats_ + 0x47);
	float var3 = var1 * ((float)var2 / 100.0f);
	if (var3 > 100.0f) var3 = 100.0f;
	SetStatusTacticOption_ov024_021fe6b4((struct Struct_ov024_021fd1bc*)arg0, 1);
	AppendStatusChanceEffect_ov024_021fd088(arg0, var3, 4);
}
