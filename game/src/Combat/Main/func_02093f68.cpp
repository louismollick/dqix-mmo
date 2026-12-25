#include <globaldefs.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void DrawWirelessSignalIcon_02094654(void* noticeQueue);
extern "C" void DrawNoticeText_020947f0(void* noticeQueue);

extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);

extern "C" void* func_020d6c00(void);

struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);

struct Struct_02093f68 {
    char unknown_0_[(IS_JPN ? 0x139 : 0x3c9)];
    bool isRunning_3c9_0_ : 1;
};

// USA: DrawWirelessIconAndNotice_02093f68
extern "C" ARM void DrawWirelessIconAndNotice_02093f68(char* noticeQueue) {
    int gameResources = (int)GetGameResources();
    int taskQueue = *(int*)(gameResources + (IS_JPN ? 0x34ec : 0x36fc));

    if (IsBrightnessOutsideValidRange((GameResources*)gameResources, true)) return;
    if (((unsigned char*)noticeQueue)[(IS_JPN ? 0x13d : 0x3cd)] & 2) return;

    int resources = (int)GetGameResources();

    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())
        || *(int*)(resources + (IS_JPN ? 0x41e4 : 0x4494))
        || IsTypeInQueue_02046b60((struct Queue_02038598_5*)taskQueue, 0x26)) {
        DrawWirelessSignalIcon_02094654(noticeQueue);
    }

    if (func_02046708((struct GlobalFlags_02012de8*)func_020d6c00(), 0x8020)) return;
    if (!((struct Struct_02093f68*)noticeQueue)->isRunning_3c9_0_) return;
    if (noticeQueue[(IS_JPN ? 0x13b : 0x3cb)] <= 0) return;

    unsigned char flags = noticeQueue[(IS_JPN ? 0x13d : 0x3cd)];
    if (flags & 1) return;
    if (!(flags & 4)) return;

    DrawNoticeText_020947f0(noticeQueue);
}
