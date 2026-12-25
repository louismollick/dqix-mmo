#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

struct Struct_0201099c_3;

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);

struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);

extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void func_02046608(int arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
extern "C" void AppendText_02042058(char*, const char*);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov023_021ed4b8 { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; };

// USA: OpenAccoladeAwardWindow_ov023_021ed4b8
extern "C" ARM void OpenAccoladeAwardWindow_ov023_021ed4b8(char* display) {
#if defined(jpn)
 enum {Enum_ov023_021ed4b8_580=0x15c, Enum_ov023_021ed4b8_2400=0x800};
#else
 enum {Enum_ov023_021ed4b8_580=0x244, Enum_ov023_021ed4b8_2400=0x960};
#endif
    unsigned char isSubScreen = ((struct Struct_ov023_021ed4b8*)(display + 0xc0))->unknown_0_0_;
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(display + 0xc4), isSubScreen, 3);

    *(unsigned short*)(display + 0x164) = 0x1e;
#if defined(jpn)
    *(unsigned short*)(display + 0x166) = 6;
#else
    *(unsigned short*)(display + 0x166) = 0x7;
#endif

    *(unsigned short*)(display + 0x168) = 0x1;
    *(unsigned short*)(display + 0x16a) = 0x9;
#if defined(jpn)
    *(unsigned short*)(display + 0x16c) = 0xa;
#else
    *(unsigned short*)(display + 0x16c) = 0x7;
#endif

    *(unsigned short*)(display + 0x16e) = 0xa;
    *(unsigned short*)(display + 0x170) = 0xc;
#if defined(jpn)
    *(unsigned short*)(display + 0x172) = 0x14;
#else
    *(unsigned short*)(display + 0x172) = 0xc;
#endif

    *(unsigned char*)(display + 0x17b) = 0xc;
    *(unsigned char*)(display + 0x175) = 2;
    unsigned char clearValue = 0;
    *(unsigned char*)(display + 0x179) = clearValue;
    *(unsigned char*)(display + 0x17a) = clearValue;

    unsigned char entryIndex = *(unsigned char*)(display + 0x28);
    char* entries = *(char**)(display + 0x20);
    char* entry = entries + entryIndex * Enum_ov023_021ed4b8_580;

    memset(*(void**)(display + 0x1c), clearValue, Enum_ov023_021ed4b8_2400);

#if defined(jpn)
    int awardText = ((int)((StringList*)((struct Struct_0201099c_3*)(display + 4)))->GetString(0x64));
    AppendText_02042058(*(char**)(display + 0x1c), (char*)awardText);
    GameState* gameState = GameState::GetInstance();
#else
    GameState* gameState = GameState::GetInstance();
#endif

    int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
    GameObject* protagonist = GetPartyMemberBaseByIndex_0200ff1c(gameState, protagonistIndex);
    if (protagonist == NULL) return;

    int messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380((void*)messageWindow);

#if defined(jpn)
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, *(char**)((char*)protagonist + 0x134));
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 1, entry + 0xc);

#else
    char protagonistNoun[0xc];
    int memberIndex = protagonist->obj3D_.unknown_4_;
    InitPartyMemberNoun_020e4bf4(protagonistNoun, memberIndex);

    *(void**)((char*)messageWindow + 0x0) = protagonistNoun;
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 1, entry + 0xc);

    int awardText = ((int)((StringList*)((struct Struct_0201099c_3*)(display + 0x4)))->GetString(0x64));
    func_02046608(messageWindow, 1, (void*)(long)awardText, *(void**)(display + 0x1c), 0xe3, 0, 1);

#endif
#if defined(jpn)
    OpenTextWindow_0205d304(display + 0xc4, *(void**)(display + 0x1c), 0, 0, 0, 0, 0);
#else
    OpenTextWindow_0205d304(display + 0xc4, *(void**)(display + 0x1c), 0, 0, 0, 0, 0, 1);
#endif

}
