#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void func_ov006_0215f3d8(void *arg0);
extern "C" void ShowCursorIngredientInfo_ov006_0215f740(void *menu);
extern "C" int UpdateKrakPotIngredientListButtons_ov006_021595b4(void *menu);

// USA: func_ov006_02159564
extern "C" ARM int func_ov006_02159564(void *arg0) {
	*(void**)((char*)arg0 + R(0x3c, 0x44)) = (char*)arg0 + 0x364;
	func_ov006_0215f3d8(arg0);
	short *var0 = *(short**)((char*)arg0 + R(0x3c, 0x44));
	if (*(short*)((char*)arg0 + 0x300 + 0x5e) != *var0) {
		ShowCursorIngredientInfo_ov006_0215f740(arg0);
		return 0;
	}
	return UpdateKrakPotIngredientListButtons_ov006_021595b4(arg0) != 0;
}
