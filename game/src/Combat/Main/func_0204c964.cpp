#include <globaldefs.h>

struct Struct_0204c87c;
extern "C" void UpdateTextWindow_0204c87c(struct Struct_0204c87c *textWindow, int ticks);
extern "C" void func_0204e998(struct Struct_0204c87c *arg0);

// USA: UpdateTextWindowAndScreenData_0204c964
extern "C" ARM void UpdateTextWindowAndScreenData_0204c964(struct Struct_0204c87c *textWindow) {
    UpdateTextWindow_0204c87c(textWindow, 1);
    func_0204e998(textWindow);
}
