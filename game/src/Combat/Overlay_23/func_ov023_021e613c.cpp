#include <globaldefs.h>

struct Struct_ov023_021e613c { unsigned int unknown_0_[3]; };

// USA: GetCharacterModelRotation_ov023_021e613c
extern "C" ARM void GetCharacterModelRotation_ov023_021e613c(struct Struct_ov023_021e613c* rotation, char* model) {
    *rotation = *(struct Struct_ov023_021e613c*)(model + 0x50);
}
