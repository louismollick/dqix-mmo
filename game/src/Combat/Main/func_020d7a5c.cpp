#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

#include "std_library_functions.h"

struct Struct_0214e34c {
    unsigned char unknown_0_[(IS_JPN ? 0xf0 : 0x150)];
    unsigned char countAndFlags_150_;
    unsigned char unknown_151_;
    unsigned short remainingTimeMs_152_;
};

// USA: ResetTimedMessageQueue_020d7a5c
extern "C" ARM void ResetTimedMessageQueue_020d7a5c(struct Struct_0214e34c* queue) {
    memset(queue, 0, (IS_JPN ? 0xf0 : 0x150));
    queue->countAndFlags_150_ &= ~0x3f;
    queue->remainingTimeMs_152_ = 0;
    queue->countAndFlags_150_ &= ~0x40;
    queue->countAndFlags_150_ &= ~0x80;
}
