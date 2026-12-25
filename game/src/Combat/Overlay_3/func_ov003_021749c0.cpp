#include <globaldefs.h>

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" void CloseItemInfoPanel_ov023_021dca88(void* panel);

struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void* func_020d6c00(void);

// USA: CloseShopItemInfoPanel_ov003_021749c0
extern "C" ARM void CloseShopItemInfoPanel_ov003_021749c0(char* shop) {
	CloseItemInfoPanel_ov023_021dca88(shop + 0x3c);
#if defined(jpn)
    enum { Enum_ov003_021749c0_4166 = 0xfc2 };
#else
    enum { Enum_ov003_021749c0_4166 = 0x1046 };
#endif
	*(unsigned short*)(shop + Enum_ov003_021749c0_4166) &= ~0x800;
	ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 1);
}
