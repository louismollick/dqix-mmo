#include <globaldefs.h>

struct Struct_ov009_02188454 { unsigned int unknown_0_, unknown_4_, unknown_8_; };
extern "C" void SetObject3DRotationFromVector_ov023_021e60c4(void* object, struct Struct_ov009_02188454* rotation);

// USA: SetCharacterModelRotation_ov023_021e6088
extern "C" ARM void SetCharacterModelRotation_ov023_021e6088(void* characterModel, struct Struct_ov009_02188454* rotation) {
    SetObject3DRotationFromVector_ov023_021e60c4(characterModel, rotation);
    SetObject3DRotationFromVector_ov023_021e60c4((char*)characterModel + 0x408, rotation);
    SetObject3DRotationFromVector_ov023_021e60c4((char*)characterModel + 0xac, rotation);
    SetObject3DRotationFromVector_ov023_021e60c4((char*)characterModel + 0x35c, rotation);
}
