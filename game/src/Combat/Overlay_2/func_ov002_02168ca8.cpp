#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern char gStringFormat_ov002_0216d2fc[];

struct Struct_ov002_02168ca8 { int unknown_0_; char* pText_4_; int pNext_8_; };
struct Struct_ov002_02168ca8_2 {
    int unknown_0_;
    char* pText_4_;
    int pNext_8_;
    char unknown_c_[0x38];
#if defined(jpn)
    char textBuffer_44_[0x118];
#else
    char textBuffer_44_[0x200];
#endif
};

// USA: CopyAccoladeEntry_ov002_02168ca8
extern "C" ARM void CopyAccoladeEntry_ov002_02168ca8(Struct_ov002_02168ca8_2* entry, Struct_ov002_02168ca8* source) {
    if (source == 0) return;
    entry->unknown_0_ = source->unknown_0_;
    entry->pText_4_ = source->pText_4_;
    entry->pNext_8_ = source->pNext_8_;
    entry->pText_4_ = entry->textBuffer_44_;
    const char* text = source->pText_4_;
    if (text == 0) return;
    memset(entry->textBuffer_44_, 0, sizeof(entry->textBuffer_44_));
    sprintf(entry->textBuffer_44_ + func_020d2ff0((const char*)entry->textBuffer_44_), gStringFormat_ov002_0216d2fc, text);
}
