#include <globaldefs.h>

// USA: GetMessageChoice_020457e0
extern "C" ARM int GetMessageChoice_020457e0(char* window) {
    return *(int*)(window + 0x954);
}
