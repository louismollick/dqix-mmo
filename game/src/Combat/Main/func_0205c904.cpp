#include <globaldefs.h>
#if defined(jpn)
#define FIRST_FLAG 0x1c3
#define SECOND_FLAG 0x1c4
#define TIMED_STATE 0x1804
#else
#define FIRST_FLAG 0x233
#define SECOND_FLAG 0x234
#define TIMED_STATE 0x19e0
#endif

extern "C" unsigned char* GetMessageWindow_020421a0(void);
extern "C" void SetMessageWindowFrameRect_02042b10(void* messageWindow, void* frameRect);
extern "C" void UpdateWindowFrame_0202f380(void* frame, int ticks);
extern "C" void ResetMessageWindowFrameRect_02042b1c(unsigned char* messageWindow);
extern "C" int IsChoiceListFrameExpanded_0205cde8(unsigned char* choiceList);
extern "C" int UpdateMenuCursors_0205c5b0(void* cursors, void* ticks);

// USA: UpdateChoiceList_0205c904
extern "C" ARM void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks) {
    if (choiceList[FIRST_FLAG] == 0) {
        return;
    }

    if (choiceList[SECOND_FLAG] == 0) {
        return;
    }

    unsigned char* messageWindow = GetMessageWindow_020421a0();
    SetMessageWindowFrameRect_02042b10(messageWindow, choiceList + 0xb4);
    UpdateWindowFrame_0202f380(messageWindow + TIMED_STATE, ticks);
    ResetMessageWindowFrameRect_02042b1c(messageWindow);

    if (IsChoiceListFrameExpanded_0205cde8(choiceList) == 0) {
        return;
    }

    UpdateMenuCursors_0205c5b0(choiceList + 0x1c, (void*)ticks);
}
