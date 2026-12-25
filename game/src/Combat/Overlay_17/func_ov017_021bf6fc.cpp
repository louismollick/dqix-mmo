#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02033710;
struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);
struct Position_02028460_3 { int x_0_; int y_4_; int z_8_; };

// USA: func_ov017_021bf6fc
extern "C" ARM int func_ov017_021bf6fc(unsigned char* arg0) {
	GameState* var0 = GameState::GetInstance();
	GameObject* var1 = var0->GetUnknownGameObject();
	unsigned char* var2 = *(unsigned char**)(arg0 + 0xc);
	struct Position_02028460_3 var3 = *(struct Position_02028460_3*)((char*)var1 + 0x44);
	struct Position_02028460_3 var4;
	var4.x_0_ = *(int*)(var2 + 0x8);
	var4.y_4_ = var3.y_4_;
	var4.z_8_ = *(int*)(var2 + 0x10);
	int var5 = Vector3fix_Distance((const Vector3fix*)&var3, (const Vector3fix*)&var4);
	*(short*)(arg0 + 0x14) -= 1;
	if (var5 < 0x199 || (*(short*)(arg0 + 0x14) < 0 && !((Object3D*)((struct Struct_02033710*)var1))->IsTransitioningAnimations())) {
		SetMotionIfDifferent_02033b68((struct Struct_02033b68*)var1, 0);
		*(short*)(arg0 + 0x14) = -1;
		return 2;
	}
	return 1;
}
