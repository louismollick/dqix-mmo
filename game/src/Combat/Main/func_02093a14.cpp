#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

extern "C" void ResetNotice_02093980(char* noticeBytes);

// USA: ClearNoticeQueue_02093a14
extern "C" ARM void ClearNoticeQueue_02093a14(char* noticeQueue) {
    unsigned char i;
    for (i = 0; i < 8; i++) {
        ResetNotice_02093980(noticeQueue + i * (IS_JPN ? 0x10 : 0x34));
    }
    noticeQueue[(IS_JPN ? 0x13b : 0x3cb)] = 0;
    ((unsigned char*)noticeQueue)[(IS_JPN ? 0x13d : 0x3cd)] &= ~4;
}
