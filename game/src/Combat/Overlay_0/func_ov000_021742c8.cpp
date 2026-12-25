#include <globaldefs.h>
#include "Graphics/BGLayer.h"

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);

#if defined(jpn)
enum { Enum_ov000_021742c8_7538 = 0x1faa };
#else
enum { Enum_ov000_021742c8_7538 = 0x1d72 };
#endif

// USA: CopyBattleUIToVRAM_ov000_021742c8
extern "C" ARM void CopyBattleUIToVRAM_ov000_021742c8(void* battleUI) {
    unsigned short flags = *(unsigned short*)((char*)battleUI + Enum_ov000_021742c8_7538);
    if (!(flags & 0x40)) return;
    if (flags & 0x80) {
        ((BGLayer*)((char*)battleUI + 0x8c4))->UploadIndexBuffer((const void*)(0));
        return;
    }
    ((BGLayer*)((char*)battleUI + 0x8a4))->UploadIndexBuffer((const void*)(0));
    ((BGLayer*)((char*)battleUI + 0x8c4))->UploadIndexBuffer((const void*)(0));
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)((char*)battleUI + 0x188));
}
