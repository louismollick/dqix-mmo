#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 {
    int unknown_0_;
    union {
        int unknown_0_;
        float unknown1_0_;
    } unknown_4_;
};

struct Struct_020fdc20_7 {
    int unknown_0_;
    int unknown_4_;
    unsigned char* pZoneFeatures_8_;
};
extern struct Struct_020fdc20_7 gZoneFeatureScriptContext_020fdc20;

// USA: RunSetZoneClearColorCommand_0201d4ec
extern "C" ARM int RunSetZoneClearColorCommand_0201d4ec(Script::Parameter* params, int) {
    struct Struct_0201c1c8* colorParams = (struct Struct_0201c1c8*)params;
    int red = ((Script::Parameter*)colorParams)->ToInt();
    int green = ((Script::Parameter*)(colorParams + 1))->ToInt();
    int blue = ((Script::Parameter*)(colorParams + 2))->ToInt();
    *(unsigned short*)(gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_ + 0x7e) = red | (green << 5) | (blue << 10);
    return 1;
}
