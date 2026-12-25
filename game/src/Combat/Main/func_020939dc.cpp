#include <globaldefs.h>

extern "C" void func_020938f0(void* arg0);

// USA: StartNoticeQueue_020939dc
extern "C" ARM void StartNoticeQueue_020939dc(void* noticeQueue) {
    func_020938f0(noticeQueue);
    *((unsigned char*)noticeQueue + 0x3c9) = (*((unsigned char*)noticeQueue + 0x3c9) & ~1) | 1;
}
