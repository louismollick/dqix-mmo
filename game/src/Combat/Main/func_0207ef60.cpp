#include <globaldefs.h>

struct Struct_0207ef60 {
    unsigned int pEntries_0_;
    unsigned short count_4_;
    unsigned short capacity_6_;
};

// USA: ResetMenuLayoutWindowEntries_0207ef60
extern "C" ARM void ResetMenuLayoutWindowEntries_0207ef60(struct Struct_0207ef60* windowEntries) {
    windowEntries->pEntries_0_ = 0;
    windowEntries->capacity_6_ = 0;
    windowEntries->count_4_ = 0;
}
