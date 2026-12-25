#include <globaldefs.h>

struct Struct_ov012_02185ab8
{
    char unknown_0_[0xac];
    char unknown_ac_[0xd28 - 0xac];
    char unknown_d28_[0x60c];
    char unknown_1334_[0x1370 - 0x1334];
    unsigned char unknown_1370_;
    unsigned char unknown_1371_;
};

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);
struct Struct_ov002_02155f4c;
extern "C" void func_ov023_021e76a8(Struct_ov002_02155f4c*);
extern "C" unsigned int DrawSelectedKeyLabel_ov023_021e6b8c(Struct_ov012_02185ab8* profileMenu);

// USA: func_ov012_02185ab8
extern "C" ARM unsigned int func_ov012_02185ab8(Struct_ov012_02185ab8* arg0)
{
    func_ov023_021e76a8((Struct_ov002_02155f4c*)arg0->unknown_d28_);
    if (arg0->unknown_1371_ != 0)
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)arg0->unknown_ac_);
    return DrawSelectedKeyLabel_ov023_021e6b8c(arg0);
}
