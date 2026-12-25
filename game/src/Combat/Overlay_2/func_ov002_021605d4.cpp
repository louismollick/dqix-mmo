#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

class GameState;
struct Struct_0201099c_3;
struct TextBuffer_ov002_0215b8c8 {
    char *pBuffer_0_;
};
struct MessageWindow_020465c0;

extern "C" void GetMemberList_ov002_02157480(void *menu, int *memberList);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" void __clear(void *arg0, unsigned long arg1);
extern "C" void AppendCenteredText_ov002_0215b8c8(TextBuffer_ov002_0215b8c8 *textBuffer, const char *text, int font);
extern "C" void func_02041fac(char *arg0, int arg1, int arg2);
extern "C" void *GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0 *window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char *window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char *window, int index, unsigned char alignment);
extern "C" void AppendYOffsetTag_02041b00(char *buffer, int yOffset);
extern "C" void func_02046608(void *arg0, int arg1, const char *arg2, char *arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void AppendText_02042058(char *buffer, const char *text);

#if defined(jpn)
#define func_02041fac func_02042638
extern "C" int func_02042638(char *arg0, int arg1, int arg2);
extern "C" void func_020474a8(void *arg0, int arg1, const char *arg2, char *arg3);
extern char data_ov002_0216da30[];
extern char data_ov002_0216da4a[];
#endif

// USA: BuildSkillPointsRemainingWindowText_ov002_021605d4
extern "C" ARM void BuildSkillPointsRemainingWindowText_ov002_021605d4(char *menu, char *buffer) {
#if defined(jpn)
    int memberList[4];
    char pointsText[0x40];
    if (buffer == 0) return;
    GameState *gameState = GameState::GetInstance();
    short cursorIndex     = *(short *) (menu + 0x1ad0);
    GetMemberList_ov002_02157480(menu, memberList);
    int memberIndex = memberList[cursorIndex];
    int isValidMember   = (memberIndex >= 0 && memberIndex <= 3);
    if (!isValidMember) return;
    unsigned char *member = (unsigned char *) GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (member == 0) return;
    unsigned char *memberData = func_02053c6c(member);
    if (memberData == 0) return;
    func_02041fac(buffer, (int) data_ov002_0216da30, 0x10);
    void *messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, *(unsigned short *) (memberData + 0x564));
    SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, 0, 4);
    SetMessageNumberAlignment_020465d8((unsigned char *) messageWindow, 0, 1);
    __clear(pointsText, sizeof(pointsText));
    func_020474a8(messageWindow, 8, data_ov002_0216da4a, pointsText);
    AppendText_02042058(buffer, pointsText);
#else
    char title[0x80];
    int memberList[4];
    char pointsText[0x40];
    TextBuffer_ov002_0215b8c8 titleBuffer;
    if (buffer == 0) return;
    GameState *gameState = GameState::GetInstance();
    short cursorIndex     = *(short *) (menu + 0x1c08);
    GetMemberList_ov002_02157480(menu, memberList);
    int memberIndex = memberList[cursorIndex];
    int isValidMember   = (memberIndex >= 0 && memberIndex <= 3);
    if (!isValidMember) return;
    unsigned char *member = (unsigned char *) GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (member == 0) return;
    unsigned char *memberData = func_02053c6c(member);
    if (memberData == 0) return;
    const char *titleText = ((StringList*)((Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x1005);
    __clear(title, sizeof(title));
    titleBuffer.pBuffer_0_ = title;
    AppendCenteredText_ov002_0215b8c8(&titleBuffer, titleText, 0);
    func_02041fac(buffer, (int) title, 0x10);
    void *messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, *(unsigned short *) (memberData + 0x564));
    SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, 0, 4);
    SetMessageNumberAlignment_020465d8((unsigned char *) messageWindow, 0, 1);
    __clear(pointsText, sizeof(pointsText));
    AppendYOffsetTag_02041b00(buffer, -1);
    func_02046608(messageWindow, 8, ((StringList*)((Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x1006), pointsText,
                  0x100, 0, 0);
    AppendText_02042058(buffer, pointsText);
#endif
}
