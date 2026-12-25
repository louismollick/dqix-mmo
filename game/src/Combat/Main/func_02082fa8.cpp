#include <globaldefs.h>
struct Struct_02082fa8 { unsigned int unknown_0_, unknown_4_, unknown_8_; };
// USA: CopySeedBonus_02082fa8
extern "C" ARM void CopySeedBonus_02082fa8(struct Struct_02082fa8* destination, struct Struct_02082fa8* source) {
    destination->unknown_0_ = source->unknown_0_;
    destination->unknown_4_ = source->unknown_4_;
    destination->unknown_8_ = source->unknown_8_;
}
