#include <globaldefs.h>

extern "C" void ResetNoticeQueue_020939ac(void*);

// USA: StopNoticeQueue_020939fc
extern "C" ARM void StopNoticeQueue_020939fc(unsigned char* noticeQueue) {
    noticeQueue[0x3c9] &= ~1;
    ResetNoticeQueue_020939ac(noticeQueue);
}
