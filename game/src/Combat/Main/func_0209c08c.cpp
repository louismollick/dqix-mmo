#include <globaldefs.h>

struct Struct_0209c08c {
    unsigned short ids_0_[0xc];
    unsigned short count_18_;
};

// USA: AddZoneMonsterId_0209c08c
extern "C" ARM void AddZoneMonsterId_0209c08c(struct Struct_0209c08c* monsterIds, unsigned short monsterId) {
    unsigned short count = monsterIds->count_18_;
    if (count < 0xc) {
        monsterIds->count_18_ = count + 1;
        monsterIds->ids_0_[count] = monsterId;
    }
}
