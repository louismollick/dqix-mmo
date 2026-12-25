#if defined(jpn)
enum { Enum_020703c8_17604 = 0x4214 };
#else
enum { Enum_020703c8_17604 = 0x44c4 };
#endif

#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


extern "C" void* func_0205ec34(void);
extern "C" int* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendFlagManagerChange_ov017_021d0924(int changeType, unsigned char slot, int index, unsigned short value);

struct Struct_0206dee8;
struct Struct_0206dec8;
extern "C" void func_0206dee8(Struct_0206dee8* arg0, unsigned char arg1, unsigned char* arg2, unsigned char* arg3, unsigned char* arg4);
extern "C" void func_0206dec8(Struct_0206dec8* arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3, unsigned char arg4);

extern "C" void ClearStoryChapterFlags_0206e080(char* flagManager, int storyRecordIndex);
extern "C" void ClearStoryStepFlags_0206e0d0(char* flagManager, int storyRecordIndex);
extern "C" void func_0206ebf4(char* arg0);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void ApplyStoryRecord_0206df14(unsigned char* flagManager);

// USA: AdvanceStoryRecord_020703c8
extern "C" ARM void AdvanceStoryRecord_020703c8(int storyRecordIndex, int chapter, int step, int subStep) {
    unsigned char currentChapter;
    unsigned char currentStep;
    unsigned char currentSubStep;
    void* flagManager = func_0205ec34();
    int* wireless = func_0202ae18();
    char* talkCounts = *(char**)((char*)GetGameResources() + Enum_020703c8_17604);

    func_0206dee8((Struct_0206dee8*)flagManager, storyRecordIndex, &currentChapter, &currentStep, &currentSubStep);
    if (currentSubStep + (currentChapter * 10000 + currentStep * 100) >= subStep + (chapter * 10000 + step * 100)) {
        return;
    }
    if (currentChapter != chapter) {
        ClearStoryChapterFlags_0206e080((char*)flagManager, storyRecordIndex);
        func_0206ebf4(talkCounts);
    } else if (currentStep != step) {
        ClearStoryStepFlags_0206e0d0((char*)flagManager, storyRecordIndex);
        func_0206ebf4(talkCounts);
    }
    func_0206dec8((Struct_0206dec8*)flagManager, storyRecordIndex, chapter, step, subStep);
    if (IsLocalWirelessOn_0202b7d8(wireless) != 0 && IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
        SendFlagManagerChange_ov017_021d0924(2, storyRecordIndex, 0, subStep | (chapter << 10 | step << 5));
    }
    ApplyStoryRecord_0206df14((unsigned char*)flagManager);
}
