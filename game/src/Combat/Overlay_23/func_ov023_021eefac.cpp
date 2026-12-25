#include <globaldefs.h>

struct Struct_ov023_021eeaac_2 {
	int state_0_;
	int loadTaskId_4_;
	int unknown_8_;
	char unknown_c_[0x70 - 0xc];
	int unknown_70_;
	char unknown_74_[0xe3 - 0x74];
	unsigned char unknown_e3_;
	char unknown_e4_;
	signed char unknown_e5_;
};

// USA: ResetBattleEndPhaseState_ov023_021eefac
extern "C" ARM void ResetBattleEndPhaseState_ov023_021eefac(struct Struct_ov023_021eeaac_2* phaseState) {
	phaseState->state_0_ = 0;
	phaseState->loadTaskId_4_ = -1;
	phaseState->unknown_8_ = -1;
	phaseState->unknown_70_ = 0;
	phaseState->unknown_e3_ = 0;
	phaseState->unknown_e5_ = -1;
}
