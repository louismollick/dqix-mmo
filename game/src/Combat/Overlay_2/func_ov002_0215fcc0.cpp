#if !defined(jpn)
#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

struct MessageWindow_020465c0;
struct Struct_0201099c_3;
struct Struct_ov002_0215fcc0 {
    int unknown_0_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
};
struct Struct_ov002_0216ca30 {
    int unknown_0_[5];
};
extern "C" int func_02041a5c(char *arg0, int arg1);
extern "C" int AppendXPositionTag_02041a28(char *buffer, int x);
extern "C" int AppendXOffsetTag_02041acc(char *buffer, int xOffset);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int func_02041fac(char *arg0, int arg1, int arg2);
extern "C" char *GetMessageWindow_020421a0();
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0 *window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char *window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char *window, int index, unsigned char alignment);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" int func_020420e8(const char *arg0, int arg1);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" char gDecimalFormat_ov002_0216d285[];
extern "C" char gLevelTextFormat_ov002_0216d2ae[];
extern "C" char data_ov002_0216d2b3[];
extern "C" struct Struct_ov002_0216ca30 data_ov002_0216ca30;

// USA: BuildTacticsMemberStatsWindowText_ov002_0215fcc0
extern "C" ARM void BuildTacticsMemberStatsWindowText_ov002_0215fcc0(char *menu, char *buffer) {
    char header[0x200];
    char levelText[0x100];
    char levelDigits[0x10];
    char plainLevelDigits[0x10];
    GameObject *member;
    if (buffer == NULL) return;
    GameState *gameState = GameState::GetInstance();
    short labelStringId      = 0x10fe;
    short valueStringId      = 0x1112;
    member             = gameState->GetPartyMemberByIndex(*(signed char *) (menu + 0x1c00 + 0x20));
    if (member == NULL) return;
    const char *name = *(const char **) ((char *) member + 0x134);
    int nameWidth            = func_020420e8(name, 0);
    __clear(header, 0x200);
    char *memberData = *(char **) ((char *) member + 0x150);
    int level;
    int revocationCount = *(unsigned char *) (memberData + *(int *) (memberData + 0x950) + 0x186);
    level    = *(unsigned short *) (memberData + *(int *) (memberData + 0x950) * 2 + 0x16c);
    if (revocationCount != 0) {
        const char *revocationText =
            (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString((short) (revocationCount + 0x8fc)));
        func_02041a5c(header, 4);
        AppendText_02042058(header, name);
        AppendXOffsetTag_02041acc(header, 0x10);
        AppendText_02042058(header, revocationText);
        AppendXOffsetTag_02041acc(header, 4);
        AppendText_02042058(header, GetGameString((eGameString)(0x3f3)));
        __clear(levelDigits, 0x10);
        sprintf(levelDigits, gDecimalFormat_ov002_0216d285, level);
        AppendText_02042058(header, levelDigits);
    } else {
        func_02041a5c(header, 4);
        AppendText_02042058(header, name);
        AppendXOffsetTag_02041acc(header, 0x12);
        AppendText_02042058(header, GetGameString((eGameString)(0x3f3)));
        __clear(plainLevelDigits, 0x10);
        sprintf(plainLevelDigits, gDecimalFormat_ov002_0216d285, level);
        AppendText_02042058(header, plainLevelDigits);
    }
    __clear(levelText, 0x100);
    sprintf(levelText, gLevelTextFormat_ov002_0216d2ae, GetGameString((eGameString)(0x3f3)), level);
    int headerWidth = nameWidth + 0x12 + func_020420e8(levelText, 0);
    if (revocationCount != 0) headerWidth += 9;
    int headerX                             = (0x80 - headerWidth) >> 1;
    *(short *) (menu + 0x2400 + 0x5c) = nameWidth + headerX + 1;
    AppendXPositionTag_02041a28(buffer, headerX);
    AppendText_02042058(buffer, header);
    func_02041fac(buffer, (int) data_ov002_0216d2b3, 0x10);
    unsigned char *messageWindow = (unsigned char *) GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    struct Struct_ov002_0216ca30 valueXPositions = data_ov002_0216ca30;
    int statValues[7]         = {
        (*(struct Struct_ov002_0215fcc0 **) ((char *) member + 0x130))->unknown_4_,
        member->baseStats_->primaryStats.maxHP,
        (*(struct Struct_ov002_0215fcc0 **) ((char *) member + 0x130))->unknown_6_,
        member->baseStats_->primaryStats.maxMP,
        member->baseStats_->primaryStats.attack,
        member->baseStats_->primaryStats.defense,
        member->baseStats_->primaryStats.agility,
    };
    for (int i = 0; i < 7; i++) {
        SetMessageNumberAlignment_020465d8(messageWindow, i, 1);
        SetMessageNumberWidth_020465f0(messageWindow, i, 3);
        SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, i, statValues[i]);
    }
    for (int i = 0; i < 5; i++) {
        AppendText_02042058(buffer, (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(labelStringId++)));
        AppendXPositionTag_02041a28(buffer, valueXPositions.unknown_0_[i]);
        AppendText_02042058(buffer, (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(valueStringId++)));
        if (i != 4) {
            AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
        }
    }
}
#endif
