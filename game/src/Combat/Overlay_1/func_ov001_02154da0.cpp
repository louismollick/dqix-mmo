#include <globaldefs.h>
#include "Resource/GameResources.h"

struct Struct_020708c8;

extern "C" int GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void* GetColorFade_020704fc(void);
extern "C" void StartColorFadeToClear_020708c8(struct Struct_020708c8* colorFade, unsigned int frames);
struct GameResources;
void SetBrightness(GameResources*, int, int);

#if defined(jpn)
enum { Enum_ov001_02154da0_6590 = 0x17ee };
#else
enum { Enum_ov001_02154da0_6590 = 0x19be };
#endif

// USA: CloseMessageWindowAndBlackOut_ov001_02154da0
extern "C" ARM void CloseMessageWindowAndBlackOut_ov001_02154da0() {
    char* messageWindow = (char*)GetMessageWindow_020421a0();
    ResetMessageWindow_02043204(messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    *(unsigned char*)(messageWindow + Enum_ov001_02154da0_6590) = 0;
    StartColorFadeToClear_020708c8((struct Struct_020708c8*)GetColorFade_020704fc(), 0);
    SetBrightness(GetGameResources(), -16, 0);
}
