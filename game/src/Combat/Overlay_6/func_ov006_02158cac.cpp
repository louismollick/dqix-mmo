#define R(j,u) (u)
#include <globaldefs.h>

// USA: ResetRecipeListPages_ov006_02158cac
extern "C" ARM void ResetRecipeListPages_ov006_02158cac(void *menu) {
	unsigned short recipeCount = 0;
	void *recipe = *(void**)((char*)menu + R(0x24, 0x2c));
	while (recipe) {
		recipeCount++;
		recipe = *(void**)((char*)recipe + 0x1c);
	}
	int pageCount = (recipeCount + 15) / 16;
	*(signed char*)((char*)menu + 0x389) = pageCount;
	if ((pageCount & 0xff) == 0) {
		*(signed char*)((char*)menu + 0x389) = 1;
	}
	*(unsigned char*)((char*)menu + 0x388) = 0;
}
