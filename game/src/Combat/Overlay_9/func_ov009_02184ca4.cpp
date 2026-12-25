// USA: func_ov009_02184ca4
#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"
#include "Graphics/BGLayer.h"

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);
extern "C" void BuildCompanionCreationStepBG_ov009_02184e58(unsigned char*);
extern "C" void func_ov023_021d9a6c(char*);
extern "C" void func_ov023_021d9d34(char*);
extern "C" void func_ov023_021d9e60(char*);
extern "C" void func_ov023_021da1dc(unsigned char*);

extern "C" ARM void func_ov009_02184ca4(unsigned char* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    BuildCompanionCreationStepBG_ov009_02184e58(arg0);
    signed char var1 = var0->step_c58_;
    if (var1 == 0 || var1 == 12)
        return;
    if (var0->flags_d9c_ & 0x80)
        return;
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)&var0->windowManagers_1f8_[0]);
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)&var0->windowManagers_1f8_[1]);
    if (var0->flags_d9c_ & 0x1000) {
        ((BGLayer*)(&var0->bgLayers_158_[0]))->UploadIndexBuffer((const void*)(0));
        var0->flags_d9c_ &= ~0x1000;
    }
    if (var0->flags_d9c_ & 0x2000) {
        ((BGLayer*)(&var0->bgLayers_158_[3]))->UploadIndexBuffer((const void*)(0));
        signed char var2 = var1 - 8;
        if ((unsigned char)var2 <= 1)
            ((BGLayer*)(&var0->bgLayers_158_[2]))->UploadIndexBuffer((const void*)(0));
        var0->flags_d9c_ &= ~0x2000;
    }
    func_ov023_021d9a6c((char*)arg0);
    func_ov023_021d9d34((char*)arg0);
    func_ov023_021d9e60((char*)arg0);
    func_ov023_021da1dc(arg0);
}
