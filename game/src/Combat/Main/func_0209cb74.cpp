#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0209cb74;
extern "C" void AllocateZoneMusicOverrides_0209ccec(struct Struct_0209cb74*, int);
extern int gZoneMusicOverrides_02109be0;

// USA: RunAllocateZoneMusicOverridesCommand_0209cb74
extern "C" ARM int RunAllocateZoneMusicOverridesCommand_0209cb74(struct Struct_0201c1c8* params) {
    AllocateZoneMusicOverrides_0209ccec((struct Struct_0209cb74*)&gZoneMusicOverrides_02109be0, ((Script::Parameter*)params)->ToInt());
    return 1;
}
