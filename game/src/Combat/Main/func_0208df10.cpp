#include <globaldefs.h>

struct Struct_0208df10 {
    void* pFirstEntry_0_;
    short count_4_;
};

// USA: ClearSkillEntryList_0208df10
extern "C" ARM void ClearSkillEntryList_0208df10(struct Struct_0208df10 *skillEntries) {
    skillEntries->pFirstEntry_0_ = NULL;
    skillEntries->count_4_ = 0;
}
