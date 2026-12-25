#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0205cde8_6624 = 0x1804 };
#else
enum { Enum_0205cde8_6624 = 0x19e0 };
#endif
extern "C" void SetMessageWindowFrameRect_02042b10(void*, void*);

extern "C" int GetMessageWindow_020421a0();
extern "C" int IsWindowFrameExpanded_0205cd6c(unsigned char* frame);
extern "C" void ResetMessageWindowFrameRect_02042b1c(unsigned char* messageWindow);

// USA: IsChoiceListFrameExpanded_0205cde8
extern "C" ARM int IsChoiceListFrameExpanded_0205cde8(unsigned char* choiceList) {
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
    SetMessageWindowFrameRect_02042b10((void*)(messageWindow), (void*)(choiceList + 0xb4));
    int isExpanded = IsWindowFrameExpanded_0205cd6c(messageWindow + Enum_0205cde8_6624) != 0;
    ResetMessageWindowFrameRect_02042b1c(messageWindow);
    return isExpanded;
}
