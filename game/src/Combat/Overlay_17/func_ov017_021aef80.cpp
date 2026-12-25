#include <globaldefs.h>
#include "Resource/Brightness.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int func_0202b900(void* arg0, void* arg1);
struct LocalWireless_0202bad4_2;
struct FoundHost_0202bad4;
extern "C" int GetFoundHostCount_0202bae4(void* wireless);
extern "C" struct FoundHost_0202bad4* GetFoundHost_0202bad4(struct LocalWireless_0202bad4_2* wireless, int hostIndex);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void* func_020d6c00(void);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" void StartNoticeQueue_020939dc(void* noticeQueue);
extern "C" void QueueNotice_02094030(int*, short, short, signed char);
extern "C" void SetLoadingIndicator_020daf9c(int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);

// USA: ConnectToSelectedHost_ov017_021aef80
extern "C" ARM unsigned char ConnectToSelectedHost_ov017_021aef80(void* task) {
    GameResources* gameResources = GetGameResources();
    void* wireless = func_0202ae18();
    int selectedHostIndex = func_0202b900(wireless, (char*)task + 9);
    int i;
    for (i = 0; i < 6; i++);

    if (selectedHostIndex >= 0) {
        int foundHostCount = GetFoundHostCount_0202bae4(wireless);
        int hostIndex;
        for (hostIndex = 0; hostIndex < foundHostCount; hostIndex++) {
            struct FoundHost_0202bad4* foundHost = GetFoundHost_0202bad4((struct LocalWireless_0202bad4_2*)wireless, hostIndex);
            if (foundHost != NULL) {
                int j;
                for (j = 0; j < 6; j++);
                memcmp((char*)foundHost + 4, (char*)task + 9, 6);
            }
        }
    }

    if (selectedHostIndex < 0) {
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x8020);
        int* noticeQueue = GetNoticeQueue_020936f8();
        StartNoticeQueue_020939dc(noticeQueue);
        QueueNotice_02094030(noticeQueue, 4, -1, 0);
        return 3;
    }

    SetFlags00(gameResources, 0x40);
    *(short*)((char*)task + 0x12) = 0;
    SetLoadingIndicator_020daf9c(1, 1, 0, 1);
    SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x800000);
    return 1;
}
