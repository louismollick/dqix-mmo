#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void func_020938f0(void* arg0);

// USA: ResetNoticeQueue_020939ac
extern "C" ARM void ResetNoticeQueue_020939ac(void* noticeQueue) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (*(int*)((char*)noticeQueue + 0x340) >= 0) {
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask(*(int*)((char*)noticeQueue + 0x340));
        *(int*)((char*)noticeQueue + 0x340) = -1;
    }
    func_020938f0(noticeQueue);
}
