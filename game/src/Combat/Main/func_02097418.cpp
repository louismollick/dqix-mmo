#include <globaldefs.h>

struct Struct_02097418 {
    int unknown_0_;
    int unknown_4_;
    void* pItems_8_;
};

// USA: GetMonsterListItems_02097418
extern "C" ARM void* GetMonsterListItems_02097418(struct Struct_02097418* monsterList) {
    return monsterList->pItems_8_;
}
