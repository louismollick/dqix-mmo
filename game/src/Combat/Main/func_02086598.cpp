#include <globaldefs.h>

struct Struct_0201099c_15 {
    char unknown_0_[0x50];
    unsigned int vocation_50_;
    unsigned short takenVocations_54_;
};

// USA: SetPattyMemberVocation_02086598
extern "C" ARM void SetPattyMemberVocation_02086598(struct Struct_0201099c_15* pattyMember, int vocation) {
    pattyMember->takenVocations_54_ |= 1 << vocation;
    pattyMember->vocation_50_ = vocation;
}
