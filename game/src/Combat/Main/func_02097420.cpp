#include <globaldefs.h>

struct Struct_02097420 {
    unsigned int unknown_0_;
    unsigned int itemCount_4_0_ : 12;
};

// USA: GetMonsterListItemCount_02097420
extern "C" ARM int GetMonsterListItemCount_02097420(struct Struct_02097420* monsterList) {
    return monsterList->itemCount_4_0_;
}
