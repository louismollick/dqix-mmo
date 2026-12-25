#include <globaldefs.h>

struct Struct_ov011_02184c4c {
    int type_0_;
    union {
        int unknown1_0_;
        float unknown_0_;
    } value_4_;
};

// USA: GetScriptValueAsFloat_ov011_02184c4c
extern "C" ARM float GetScriptValueAsFloat_ov011_02184c4c(struct Struct_ov011_02184c4c* value) {
    if (value->type_0_ == 0) return (float)value->value_4_.unknown1_0_;
    return value->value_4_.unknown_0_;
}
