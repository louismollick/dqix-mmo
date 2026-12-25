#include <globaldefs.h>

// USA: GetSpriteSetMetatile_ov013_02184338
extern "C" ARM void* GetSpriteSetMetatile_ov013_02184338(void* spriteSet, unsigned int metatileIndex) {
	void* metatile = NULL;
	char* metatiles = *(char**)((char*)spriteSet + 0x40);
	if (metatiles != NULL) {
		unsigned short metatileCount = *(unsigned short*)((char*)spriteSet + 0x4e);
		if (metatileIndex < metatileCount) {
			metatile = metatiles + metatileIndex * 0x28;
		}
	}
	return metatile;
}
