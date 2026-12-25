#include <globaldefs.h>

extern "C" void ResetNoticeQueue_020939ac(void*);

// USA: StopNoticeQueue_020939fc
extern "C" ARM void StopNoticeQueue_020939fc(unsigned char* noticeQueue) {
#if defined(jpn)
    noticeQueue[0x139] &= ~1;
#else
    noticeQueue[0x3c9] &= ~1;
#endif
    ResetNoticeQueue_020939ac(noticeQueue);
}
