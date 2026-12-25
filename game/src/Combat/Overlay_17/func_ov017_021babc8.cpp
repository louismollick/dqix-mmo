#include <globaldefs.h>

extern "C" void DrawChurchWindows_ov003_02159078(void*);

// USA: DrawChurchTask_ov017_021babc8
extern "C" ARM void DrawChurchTask_ov017_021babc8(void* task) {
    void* church = *(void**)((char*)task + 0x1c);
    if (church) DrawChurchWindows_ov003_02159078(church);
}
