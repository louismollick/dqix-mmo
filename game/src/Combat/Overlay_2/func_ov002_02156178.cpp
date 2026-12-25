#include <globaldefs.h>

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

extern "C" int UpdateItemInfoPanel_ov023_021dc488(void* panel);

// USA: UpdateMenuItemInfoPanel_ov002_02156178
extern "C" ARM void UpdateMenuItemInfoPanel_ov002_02156178(unsigned char* menu) {
    if ((*(int*)(menu + 0x2000 + RG(0x47c, 0x2ac)) & 1) == 0) return;
    if (UpdateItemInfoPanel_ov023_021dc488(menu + RG(0x50, 0x38)) != 0) {
        *(int*)(menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~1;
    }
}
