#include <globaldefs.h>

extern "C" void DrawBattleRecords2D_ov008_02184878(void* battleRecords);
extern "C" void func_0208be8c(void);

// USA: func_ov017_021b9904
extern "C" ARM void func_ov017_021b9904(char* arg0) {
	void* var0 = *(void**)(arg0 + 0x118);
	if (var0 != NULL) DrawBattleRecords2D_ov008_02184878(var0);
	func_0208be8c();
}
