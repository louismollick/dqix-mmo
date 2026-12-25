#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205d5d0;
#if defined(jpn)
#else
#endif
extern "C" void BuildSkillPointAllocationYesNoWindowText_ov013_02185be0(void*, void*);

// USA: func_ov013_02186c1c
extern "C" ARM void func_ov013_02186c1c(void* arg0) {
#if defined(jpn)
    memset(*(void**)((char*)arg0 + 0x5e0), 0, 0x800);
    BuildSkillPointAllocationYesNoWindowText_ov013_02185be0(arg0, *(void**)((char*)arg0 + 0x5e0));
    SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)arg0 + 0x34), 3, *(int*)((char*)arg0 + 0x5e0), 1);
#else
    memset(*(void**)((char*)arg0 + 0x658), 0, 0x960);
    BuildSkillPointAllocationYesNoWindowText_ov013_02185be0(arg0, *(void**)((char*)arg0 + 0x658));
    SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)arg0 + 0x38), 3, *(int*)((char*)arg0 + 0x658), 1, 1);
#endif
}
