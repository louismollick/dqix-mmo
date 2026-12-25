#include <globaldefs.h>

struct Struct_0207f510 {
    int pEntries_0_;
    short count_4_;
    short capacity_6_;
};

// USA: ResetMenuLayoutTextEntries_0207f510
extern "C" ARM void ResetMenuLayoutTextEntries_0207f510(struct Struct_0207f510* textEntries) {
    textEntries->pEntries_0_ = 0;
    textEntries->capacity_6_ = 0;
    textEntries->count_4_ = 0;
}
