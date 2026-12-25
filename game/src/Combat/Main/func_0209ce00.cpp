#include <globaldefs.h>

struct Struct_0209cbb8;
extern "C" void ResetZoneMusicOverrides_0209cbb8(struct Struct_0209cbb8* overrides);

// USA: InitZoneMusicOverrides_0209ce00
extern "C" ARM struct Struct_0209cbb8* InitZoneMusicOverrides_0209ce00(struct Struct_0209cbb8* overrides) {
    ResetZoneMusicOverrides_0209cbb8(overrides);
    return overrides;
}
