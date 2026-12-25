#include <globaldefs.h>
#define REGION_FIELD 0x4338

// USA: GetHaloObject_ov017_021bdbcc
extern "C" ARM int GetHaloObject_ov017_021bdbcc(void* gameResources) {
    return *(int*)((char*)gameResources + REGION_FIELD);
}
