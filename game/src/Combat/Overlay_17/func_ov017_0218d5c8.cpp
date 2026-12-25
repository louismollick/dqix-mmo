#include <globaldefs.h>
#include "Graphics/TextureArena.h"

extern "C" void ResetEffectLoader_020dbebc(void* effectLoader);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsQuestersRestZone_020981e4(int questersRest, int zoneId);
struct TextureVRAMArea_0203d028;

#if defined(jpn)
static const int kLogOffset=0x41e8, kIdOffset=0x860, kInternalOffset=0x27c;
#else
static const int kLogOffset=0x4498, kIdOffset=0x840, kInternalOffset=0x2cc;
#endif

// USA: func_ov017_0218d5c8
#pragma optimize_for_size off
extern "C" ARM void func_ov017_0218d5c8(unsigned char* arg0) {
	int* var0 = *(int**)(arg0 + kLogOffset);
	if (var0 != NULL) {
		ResetEffectLoader_020dbebc(var0);
	}
	unsigned char* var1 = (unsigned char*)GetZone3D_02012fe4();
	unsigned short var2 = *(unsigned short*)var1;
	int var3 = IsQuestersRestZone_020981e4((int)(var1 + kIdOffset), var2);
	unsigned char* var4 = arg0 + kInternalOffset;
	if (var3 != 0) {
		var4 = var4 + 0x930;
	} else {
		var4 = var4 + 0xc40;
	}
	((TextureArena*)((struct TextureVRAMArea_0203d028*)var4))->Reset();
	*(int*)(arg0 + kLogOffset) = 0;
}
