#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void func_020938f0(void* arg0);

// USA: ResetNoticeQueue_020939ac
extern "C" ARM void ResetNoticeQueue_020939ac(void* noticeQueue) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
#if defined(jpn)
    if (*(int*)((char*)noticeQueue + 0x100) >= 0) {
#else
    if (*(int*)((char*)noticeQueue + 0x340) >= 0) {
#endif
#if defined(jpn)
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask(*(int*)((char*)noticeQueue + 0x100));
#else
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask(*(int*)((char*)noticeQueue + 0x340));
#endif
#if defined(jpn)
        *(int*)((char*)noticeQueue + 0x100) = -1;
#else
        *(int*)((char*)noticeQueue + 0x340) = -1;
#endif
    }
    func_020938f0(noticeQueue);
}
