#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x88
#else
#define REGION_OFFSET_0 0x68
#endif


struct Struct_0203c0cc;
extern "C" void ResetSpriteText_0203c0f0(struct Struct_0203c0cc* spriteText);
extern "C" void ResetPanelCommandState_ov000_0216fe9c(void* commandState);

// USA: func_ov000_02170054
extern "C" ARM void func_ov000_02170054(void* arg0) {
    ResetSpriteText_0203c0f0((struct Struct_0203c0cc*)((char*)arg0 + 0x50));
    ResetSpriteText_0203c0f0((struct Struct_0203c0cc*)((char*)arg0 + REGION_OFFSET_0));
    ResetPanelCommandState_ov000_0216fe9c((char*)arg0 + 0x8);
}
