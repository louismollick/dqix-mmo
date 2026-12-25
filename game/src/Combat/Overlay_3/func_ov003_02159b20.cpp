#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_02159b20_2456 = 0x868 };
enum { Enum_ov003_02159b20_2464 = 0x870 };
#else
enum { Enum_ov003_02159b20_2456 = 0x998 };
enum { Enum_ov003_02159b20_2464 = 0x9a0 };
#endif

extern "C" void* GetMessageWindow_020421a0(void);
struct Struct_0201099c_3;
extern "C" void AppendText_02042058(char*, const char*);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" void StartChurchMessage_ov003_02159250(void*, void*);
extern "C" void OpenChurchGoldWindow_ov003_0215b478(void*);
extern "C" void OpenChurchMemberListWindow_ov003_0215b8a0(void*);
extern "C" void func_ov003_0215b5c4(void*);

// USA: UpdateChurchGreeting_ov003_02159b20
extern "C" ARM void UpdateChurchGreeting_ov003_02159b20(void* church) {
    unsigned char* churchBytes = (unsigned char*)church;
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
    unsigned char step = *(unsigned char*)(churchBytes + 0x580);

    if (step == 0) {
        if (*(unsigned char*)(churchBytes + 0x59d) != 0) return;

        int isMorningDayOrEvening = ((GameState*)((void*)GameState::GetInstance()))->IsMorningDayOrEvening();
        int greetingIndex = 0x3e8;
        if (!isMorningDayOrEvening) greetingIndex += 1;
        void* greeting = ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(greetingIndex));
        AppendText_02042058(*(char**)(churchBytes + 0x7c), (const char*)greeting);

        *(int*)(messageWindow + Enum_ov003_02159b20_2456) = 1;
        StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));

        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (!(step == 1 && *(unsigned char*)(churchBytes + 0x59d) == 0 && *(int*)(messageWindow + Enum_ov003_02159b20_2464) == 3)) return;

    OpenChurchGoldWindow_ov003_0215b478(church);
    OpenChurchMemberListWindow_ov003_0215b8a0(church);
    func_ov003_0215b5c4(church);

    SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 0);
    SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 0);
    SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 0);

    *(unsigned char*)(churchBytes + 0x588) = 2;
    *(unsigned char*)(churchBytes + 0x580) = 0;
}
