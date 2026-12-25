#include <globaldefs.h>

struct Struct_0201e820 {
    char unknown_0_[0x7c];
    short defaultFacing_7c_;
};

// USA: GetZoneDefaultFacing_0201e820
extern "C" ARM int GetZoneDefaultFacing_0201e820(struct Struct_0201e820* zoneFeatures) {
    return zoneFeatures->defaultFacing_7c_;
}
