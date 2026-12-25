#include <globaldefs.h>
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_0215af00_2456 = 0x868 };
#else
enum { Enum_ov003_0215af00_2456 = 0x998 };
#endif

extern "C" void* GetMessageWindow_020421a0(void);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
struct Struct_0201099c_3;
extern "C" void StartChurchMessage_ov003_02159250(void*, void*);
extern "C" void func_ov017_021d243c(int);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(int, int, int, int, int);

// USA: UpdateChurchFarewell_ov003_0215af00
extern "C" ARM void UpdateChurchFarewell_ov003_0215af00(void* church) {
    unsigned char* churchBytes = (unsigned char*)church;
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
    unsigned char step = *(unsigned char*)(churchBytes + 0x580);

    if (step == 0) {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(churchBytes + 0xf4), 1);
        void* text = ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x442));
        StartChurchMessage_ov003_02159250(church, text);
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (!(step == 1 && *(int*)(messageWindow + Enum_ov003_0215af00_2456) == 0)) return;

    func_ov017_021d243c(0);
    int gameResources = (int)GetGameResources();
    RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);

    *(unsigned char*)(churchBytes + 0x588) = 0xb;
    *(unsigned char*)(churchBytes + 0x580) = 0;
}
