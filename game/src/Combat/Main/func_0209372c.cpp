#include <globaldefs.h>

// USA: GetNoticeCategory_0209372c
extern "C" ARM int GetNoticeCategory_0209372c(int noticeId) {
    if (noticeId >= 0 && noticeId < 10000) return 0;
    if (noticeId >= 10000 && noticeId < 20000) return 1;
    if (noticeId >= 20000 && noticeId < 30000) return 2;
    return 3;
}
