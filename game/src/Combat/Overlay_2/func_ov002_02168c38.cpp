#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov002_021688f8 {
    unsigned int unknown_0_;
    void* pText_4_;
    unsigned int pNext_8_;
    char name_c_[0x38];
#if defined(jpn)
    char textBuffer_44_[0x118];
#else
    char textBuffer_44_[0x200];
#endif
};

// USA: InitAccoladeEntry_ov002_02168c38
extern "C" ARM void InitAccoladeEntry_ov002_02168c38(struct Struct_ov002_021688f8* entry) {
    entry->unknown_0_ &= ~0x1ff;
    entry->unknown_0_ &= 0xfffc01ff;
    entry->unknown_0_ &= 0xf803ffff;
    entry->unknown_0_ &= ~0x38000000;
    entry->unknown_0_ &= ~0xc0000000;
    entry->pText_4_ = NULL;
    entry->pNext_8_ = 0;
    memset(entry->name_c_, 0, 0x38);
    memset(entry->textBuffer_44_, 0, sizeof(entry->textBuffer_44_));
    entry->pText_4_ = entry->textBuffer_44_;
}
