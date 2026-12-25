#include <globaldefs.h>

// USA: SetMenuSpritePaletteIndex_ov023_021fb274
extern "C" ARM void SetMenuSpritePaletteIndex_ov023_021fb274(void* menuSprite, int paletteIndex) {
	*((unsigned char *)menuSprite + 0x38) = paletteIndex;
}
