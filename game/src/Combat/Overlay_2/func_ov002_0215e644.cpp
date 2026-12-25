#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_02046574_2;
struct MessageWindow_020465c0;
struct Struct_0201099c_3;
extern "C" char *GetMessageWindow_020421a0();
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *gameState, int index);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2 *window, int index, char *text);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0 *window, int index, int number);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char *window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char *window, int index, unsigned char alignment);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" int func_020420e8(const char *arg0, int arg1);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" int GetHaloObject_ov017_021bdbcc(GameResources *gameResources);
extern "C" void func_02046608(void *arg0, int arg1, const char *arg2, char *arg3, int arg4, int arg5, unsigned char arg6);
extern "C" char gRevocationCountTagFormat_ov002_0216d2a1[];

static inline unsigned short inline_ov002_0215e644(char *arg0, int arg1) { return *(unsigned short *) (arg0 + arg1); }

// USA: BuildPartyMemberCardWindowText_ov002_0215e644
extern "C" ARM void BuildPartyMemberCardWindowText_ov002_0215e644(char *menu, char *buffer) {
    char revocationTag[0x10];
    char revocationText[0x20];
    char cardLayout[0x400];
    if (buffer == NULL) return;
    char *messageWindow       = GetMessageWindow_020421a0();
    GameObject *member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), *(signed char *) (menu + 0x1c00 + 0x20));
    if (member == NULL) return;
    unsigned char *memberData = func_02053c6c((unsigned char *) member);
    if (memberData == NULL) return;
    ClearMessageParams_02046380(messageWindow);
    SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 0, *(char **) ((char *) member + 0x134));
    int nameX = (0x40 - func_020420e8(*(const char **) ((char *) member + 0x134), 0)) >> 1;
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, inline_ov002_0215e644(*(char **) ((char *) member + 0x130), 4));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 1, inline_ov002_0215e644(*(char **) ((char *) member + 0x134), 0x30));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 2, inline_ov002_0215e644(*(char **) ((char *) member + 0x130), 6));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 3, inline_ov002_0215e644(*(char **) ((char *) member + 0x134), 0x32));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 4, *(unsigned short *) (memberData + *(int *) (memberData + 0x950) * 2 + 0x16c));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 5, inline_ov002_0215e644(*(char **) ((char *) member + 0x134), 0x34));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 6, inline_ov002_0215e644(*(char **) ((char *) member + 0x134), 0x36));
    SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 7, (*(unsigned int *) memberData << 12) >> 22);
    int vocation          = *(int *) (memberData + 0x950);
    GameResources *resources = GetGameResources();
    if (GetHaloObject_ov017_021bdbcc(resources)) vocation = 0;
    char *vocationName = (char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString((short) (vocation + 0x834)));
    int vocationNameX  = (0x40 - func_020420e8(vocationName, 0)) >> 1;
    if (GetHaloObject_ov017_021bdbcc(resources)) {
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 1, vocationName);
    } else if (*(int *) ((char *) member + 0x1c4) == 0) {
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 1, vocationName);
    }
    unsigned char revocationCount = *(memberData + *(int *) (memberData + 0x950) + 0x186);
    if (revocationCount != 0) {
        sprintf(revocationTag, gRevocationCountTagFormat_ov002_0216d2a1, revocationCount);
        __clear(revocationText, 0x20);
        int revocationColor = 5;
        if (revocationCount == 10) revocationColor = 0xd;
        AppendTextColorTag_02041e70(revocationText, revocationColor);
        AppendText_02042058(revocationText, revocationTag);
        AppendTextColorTag_02041e70(revocationText, 0xf);
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 2, revocationText);
    }
    for (int i = 0; i < 8; i++) {
        int numberWidth = 3;
        if (i == 4) numberWidth = 2;
        SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, i, numberWidth);
    }
    for (int i = 0; i < 8; i++) {
        SetMessageNumberAlignment_020465d8((unsigned char *) messageWindow, i, 1);
    }
    sprintf(cardLayout,
            (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x7d0)),
            nameX, vocationNameX);
    func_02046608(messageWindow, 0xa, cardLayout, buffer, 0x100, 0, 0);
}
