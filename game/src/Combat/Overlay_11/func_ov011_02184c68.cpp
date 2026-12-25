#include <globaldefs.h>

struct Struct_ov011_02184c68 {
    int type_0_;
    Struct_ov011_02184c68* value_4_;
};

// USA: SetScriptRefInt_ov011_02184c68
extern "C" ARM void SetScriptRefInt_ov011_02184c68(Struct_ov011_02184c68* value, void* number) {
    if (value->type_0_ == 3) {
        value->value_4_->value_4_ = (Struct_ov011_02184c68*)number;
    }
}
