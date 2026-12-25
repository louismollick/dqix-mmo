#if defined(jpn)
#define R(j,u) (j)
#define func_ov004_02167b78 func_ov004_02168074
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" void GetMiniMedalProgress_ov004_0216794c(short* handedInCount, short* ownedCount, short* neededCount, unsigned char* hasEnoughMedals, int* nextRewardIndex);
extern "C" void func_ov004_02167b78(void* arg0, int arg1);
extern "C" void HandInMiniMedals_ov004_02167adc(void* menu);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

// USA: func_ov004_02167eb0
extern "C" ARM int func_ov004_02167eb0(void* arg0) {
	short var0, var1, var2;
	unsigned char var3;
	int var4;
	GetMiniMedalProgress_ov004_0216794c(&var0, &var1, &var2, &var3, &var4);
	func_ov004_02167b78(arg0, 0);
	HandInMiniMedals_ov004_02167adc(arg0);
	if (var3 != 0) {
		QueueMenuScriptEntry_ov011_021848a0(arg0, 0x28);
	} else {
		QueueMenuScriptEntry_ov011_021848a0(arg0, 0x33);
	}
	return 0;
}
