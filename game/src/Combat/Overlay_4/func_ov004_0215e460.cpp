#include <globaldefs.h>
#include "Resource/GameResources.h"

extern "C" int GetHaloObject_ov017_021bdbcc(void);

// USA: HasHaloObject_ov004_0215e460
extern "C" ARM int HasHaloObject_ov004_0215e460(void) {
    GetGameResources();
    return GetHaloObject_ov017_021bdbcc() != 0;
}
