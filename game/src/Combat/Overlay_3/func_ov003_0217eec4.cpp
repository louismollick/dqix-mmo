#include <globaldefs.h>

extern "C" void DrawCompanionCreationMenu2D_ov009_02184bbc(void* menu);

// USA: DrawCompanionCreationTask2D_ov003_0217eec4
extern "C" ARM void DrawCompanionCreationTask2D_ov003_0217eec4(int* task) {
    if (task[7] != 0) {
        DrawCompanionCreationMenu2D_ov009_02184bbc((void*)task[7]);
    }
}
