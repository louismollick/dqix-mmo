#include <globaldefs.h>

extern "C" void func_020cd494(void*);
struct OverlayMetadata;

// USA: func_020cd584
extern "C" ARM int func_020cd584(OverlayMetadata* overlay) {
    func_020cd494(overlay);
    return 1;
}
