#include <globaldefs.h>

struct Notice_02093980 {
#if defined(jpn)
    char unknown_0_[11];
    unsigned char unknown_b_;
#else
    char unknown_0_[48];
#endif
    short noticeId_30_;
    signed char memberIndex_32_;
    unsigned char unknown_33_;
};

#include "std_library_functions.h"

// USA: ResetNotice_02093980
extern "C" ARM void ResetNotice_02093980(char* noticeBytes) {
    Notice_02093980* notice = reinterpret_cast<Notice_02093980*>(noticeBytes);
    memset(notice->unknown_0_, 0, sizeof(notice->unknown_0_));
    notice->noticeId_30_ = -1;
    notice->memberIndex_32_ = -1;
    notice->unknown_33_ = 0;
}
