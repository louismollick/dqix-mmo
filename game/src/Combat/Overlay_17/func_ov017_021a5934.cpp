#include <globaldefs.h>

extern void* gFieldMenu_ov017_021d83ac;
extern "C" void DrawFieldMenu_ov002_02155dbc(void*);

// USA: DrawFieldMenuTask_ov017_021a5934
extern "C" ARM void DrawFieldMenuTask_ov017_021a5934(void*) {
    if (gFieldMenu_ov017_021d83ac == NULL) {
        return;
    }
    DrawFieldMenu_ov002_02155dbc(gFieldMenu_ov017_021d83ac);
}
