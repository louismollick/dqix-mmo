#include <globaldefs.h>

struct Struct_0209a104_2 {
    unsigned short unknown_0_;
    unsigned short actionId_2_;
    int unknown_4_;
    unsigned short fieldActionId_8_;
    unsigned short listOrder_a_;
};

// USA: CopySkillTableEntry_0209a530
extern "C" ARM void CopySkillTableEntry_0209a530(struct Struct_0209a104_2* destination, struct Struct_0209a104_2* source) {
    destination->unknown_0_ = source->unknown_0_;
    destination->actionId_2_ = source->actionId_2_;
    destination->unknown_4_ = source->unknown_4_;
    destination->fieldActionId_8_ = source->fieldActionId_8_;
    destination->listOrder_a_ = source->listOrder_a_;
}
