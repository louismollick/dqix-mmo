#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" void* memset(void* arg0, int arg1, int arg2);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern char data_ov023_021fe144;

struct Struct_ov023_021f229c { int unknown_0_; int pText_4_; int pNext_8_; };

struct Struct_ov023_021f229c_2 {
    int unknown_0_;
    int pText_4_;
    int pNext_8_;
    char unknown_c_[0x44 - 0xc];
#if defined(jpn)
    char textBuffer_44_[0x118];
#else
    char textBuffer_44_[0x200];
#endif
};

// USA: CopyAccoladeEntry_ov023_021f229c
extern "C" ARM void CopyAccoladeEntry_ov023_021f229c(Struct_ov023_021f229c_2* entry, Struct_ov023_021f229c* source) {
    if (source == 0) return;
    entry->unknown_0_ = source->unknown_0_;
    entry->pText_4_ = source->pText_4_;
    entry->pNext_8_ = source->pNext_8_;
    entry->pText_4_ = (int)entry->textBuffer_44_;
    int text = source->pText_4_;
    if (text == 0) return;
#if defined(jpn)
    memset(entry->textBuffer_44_, 0, 0x118);
#else
    memset(entry->textBuffer_44_, 0, 0x200);
#endif
    sprintf(entry->textBuffer_44_ + func_020d2ff0(entry->textBuffer_44_), &data_ov023_021fe144, text);
}
