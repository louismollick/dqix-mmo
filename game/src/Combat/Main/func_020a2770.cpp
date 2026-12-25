#include <globaldefs.h>

// USA: SetCameraTargetObjectIndex_020a2770
extern "C" ARM void SetCameraTargetObjectIndex_020a2770(void* camera, short targetObjectIndex) {
    *(short*)((char*)camera + 0x21c) = targetObjectIndex;
}
