#include <globaldefs.h>

struct Struct_020797f8 {
    unsigned int damageDataId_0_0_ : 8;
};

// USA: GetActionDamageDataId_020797f8
extern "C" ARM int GetActionDamageDataId_020797f8(struct Struct_020797f8* damageData) {
    return damageData->damageDataId_0_0_;
}
