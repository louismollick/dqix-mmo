#include <globaldefs.h>
#define REGION_FIELD 0x28

// USA: GetMenuObjectBGLayer_ov023_021f79e4
extern "C" ARM void* GetMenuObjectBGLayer_ov023_021f79e4(void* object) {
    return (char*)object + REGION_FIELD;
}
