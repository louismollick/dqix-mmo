#include <globaldefs.h>

struct Struct_02093b54 {
#if defined(jpn)
    char unknown1_0_[0xb];
#else
    char unknown_0_[0x30];
#endif
};

struct Notice_02093ad8 {
    struct Struct_02093b54 name_0_;
#if defined(jpn)
    unsigned char unknown_b_;
#endif
    short noticeId_30_;
    signed char memberIndex_32_;
    unsigned char unknown_33_;
};

// USA: CopyNotice_02093b54
extern "C" ARM void CopyNotice_02093b54(struct Notice_02093ad8* destination, struct Notice_02093ad8* source) {
    destination->name_0_ = source->name_0_;
#if defined(jpn)
    destination->unknown_b_ = source->unknown_b_;
#endif
    destination->noticeId_30_ = source->noticeId_30_;
    destination->memberIndex_32_ = source->memberIndex_32_;
    destination->unknown_33_ = source->unknown_33_;
}
