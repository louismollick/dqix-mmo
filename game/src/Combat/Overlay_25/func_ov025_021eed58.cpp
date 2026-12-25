#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov025_021eed58 { char unknown_0_[0x18]; struct Struct_ov025_021eed58* pNext_18_; };

// USA: InitCombatantMotionQueue_ov025_021eed58
extern "C" ARM void InitCombatantMotionQueue_ov025_021eed58(char* queue) {
    memset(queue, 0, 0xe0);
    *(int*)(queue + 0xe0) = 0;
    *(int*)(queue + 0xe4) = 0;
    for (int i = 0; i < 7; i++) {
        struct Struct_ov025_021eed58* motion = (struct Struct_ov025_021eed58*)(queue + i * 0x1c);
        struct Struct_ov025_021eed58* nextMotion = (struct Struct_ov025_021eed58*)(queue + (i + 1) * 0x1c);
        motion->pNext_18_ = nextMotion;
    }
    *(void**)(queue + 0xe4) = queue;
    *(int*)(queue + 0xdc) = 0;
}
