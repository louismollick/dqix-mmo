#include <globaldefs.h>

// USA: GetTextMenuEntryText_02029560
extern "C" ARM void* GetTextMenuEntryText_02029560(void* entry) {
    return (char*)entry + 0x4;
}
