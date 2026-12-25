#include <globaldefs.h>

struct Struct_0208dc84_2 {
    short id_0_;
    unsigned short unknown_2_;
    int pName_4_;
    int unknown_8_;
#if defined(jpn)
    int unknown_c_;
#endif
};

// USA: CopySkillEntry_0208e000
extern "C" ARM void CopySkillEntry_0208e000(struct Struct_0208dc84_2* destination, struct Struct_0208dc84_2* source) {
    destination->id_0_ = source->id_0_;
    destination->unknown_2_ = source->unknown_2_;
    destination->pName_4_ = source->pName_4_;
    destination->unknown_8_ = source->unknown_8_;
#if defined(jpn)
    destination->unknown_c_ = source->unknown_c_;
#endif
}
