#include <globaldefs.h>

struct Struct_ov002_02155f4c_2;
extern void* gFieldMenu_ov017_021d83ac;
extern "C" void CopyFieldMenuToVRAM_ov002_02155f4c(Struct_ov002_02155f4c_2*);

// USA: CopyFieldMenuTaskToVRAM_ov017_021a5954
extern "C" ARM void CopyFieldMenuTaskToVRAM_ov017_021a5954(void*) {
    if (gFieldMenu_ov017_021d83ac == NULL) {
        return;
    }
    CopyFieldMenuToVRAM_ov002_02155f4c((Struct_ov002_02155f4c_2*)gFieldMenu_ov017_021d83ac);
}
