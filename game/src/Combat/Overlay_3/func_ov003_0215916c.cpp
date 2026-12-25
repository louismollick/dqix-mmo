#include <globaldefs.h>

// USA: GetChurchSavedScreenLayers_ov003_0215916c
extern "C" ARM int GetChurchSavedScreenLayers_ov003_0215916c(void* church) {
    return *(int*)((char*)church + 0x94);
}
