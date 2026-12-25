#include <globaldefs.h>

extern "C" void CopyChurchWindowsToVRAM_ov003_02159100(void*);

// USA: CopyChurchTaskToVRAM_ov017_021babe0
extern "C" ARM void CopyChurchTaskToVRAM_ov017_021babe0(void* task) {
    void* church = *(void**)((char*)task + 0x1c);
    if (church) CopyChurchWindowsToVRAM_ov003_02159100(church);
}
