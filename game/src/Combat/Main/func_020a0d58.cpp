#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ResetCameraMotion_020a0d58
extern "C" ARM void ResetCameraMotion_020a0d58(void* motion) {
    memset(motion, 0, 0x28);
}
