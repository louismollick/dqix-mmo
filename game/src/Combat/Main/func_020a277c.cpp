#include <globaldefs.h>

// USA: GetCameraTargetObjectIndex_020a277c
extern "C" ARM int GetCameraTargetObjectIndex_020a277c(void* camera) {
    return *(short*)((char*)camera + 0x21c);
}
