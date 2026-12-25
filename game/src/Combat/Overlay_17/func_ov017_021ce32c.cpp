#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" int GetFollowerIndex_020546bc(void* companion);
extern "C" int GetFollowedObjectIndex_02039860(void* object);
extern "C" int GetFollowLineIndex_02039874(void* object);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);

struct Struct_ov017_021ce32c {
	unsigned char unknown_0_;
	unsigned char unknown_1_[3];
	unsigned short unknown_4_;
	unsigned char unknown_6_;
	unsigned char unknown_7_;
	unsigned char unknown_8_;
	unsigned char unknown_9_;
	unsigned char unknown_a_;
	unsigned char unknown_b_[9];
};

// USA: func_ov017_021ce32c
extern "C" ARM void func_ov017_021ce32c(int arg0) {
#if defined(jpn)
 enum {Enum_ov017_021ce32c_722=0x2c6};
#else
 enum {Enum_ov017_021ce32c_722=0x2d2};
#endif
	void* var0 = func_0202ae24();
	GameObject* var1 = GetCompanionByIndex_0200ff58(GameState::GetInstance(), arg0);
	if (var1 == NULL) {
		return;
	}
	Struct_ov017_021ce32c var2;
	var2.unknown_0_ = 0x26;
	var2.unknown_4_ = arg0;
	var2.unknown_6_ = GetLeaderObjectIndex_020546a8(var1);
	var2.unknown_7_ = GetFollowerIndex_020546bc(var1);
	var2.unknown_8_ = GetFollowedObjectIndex_02039860(var1);
	var2.unknown_9_ = GetFollowLineIndex_02039874(var1);
	var2.unknown_a_ = *(unsigned char*)((char*)var1 + Enum_ov017_021ce32c_722);
	QueueOutgoingPacket_0205e330(var0, &var2, 0);
}
