#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0209cb94_2;
struct Struct_0209cb94;
extern "C" void AppendZoneMusicOverride_0209ccc8(struct Struct_0209cb94*, struct Struct_0209cb94_2*);
extern int gZoneMusicOverrides_02109be0;

// USA: RunAppendZoneMusicOverrideCommand_0209cb94
extern "C" ARM int RunAppendZoneMusicOverrideCommand_0209cb94(struct Struct_0201c1c8* params) {
    int override = ((Script::Parameter*)params)->ToInt();
    AppendZoneMusicOverride_0209ccc8((struct Struct_0209cb94*)&gZoneMusicOverrides_02109be0, (struct Struct_0209cb94_2*)&override);
    return 1;
}
