#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_0201099c_3;
struct Struct_02000c9c_8;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int func_02041fac(char *arg0, int arg1, int arg2);
extern "C" int AppendXPositionTag_02041a28(char *buffer, int x);
extern "C" int AppendPositionTag_02041a90(char *buffer, int x, int y);
extern "C" int AppendXOffsetTag_02041acc(char *buffer, int xOffset);
extern "C" int AppendHorizontalLineTag_02041cc0(char *buffer, int y);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int func_0200fb08(struct Struct_02000c9c_8 *arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" int func_020420e8(int arg0, int arg1);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" int GetPartyMemberTextColor_ov002_02159774(void *menu, int memberIndex, int isTargetWindow, int isWirelessStatusChecked, int isPairedZoneAllowed);
struct Struct_ov002_0216ca70 {
    short unknown_0_;
    short unknown_2_;
};
extern "C" struct Struct_ov002_0216ca70 gTacticsColumnXPositions_ov002_0216ca70[];
extern "C" signed char gTacticsColumnEntryXOffsets_ov002_0216ca10[];
extern "C" int gTacticsLastEntryYPositions_ov002_0216ca44[];
extern "C" int gTacticsLineYPositions_ov002_0216ca1c[];

struct Struct_02000c9c_64 {
    char unknown_0_[0x134];
    const char *unknown_134_;
};
// USA: BuildTacticsWindowText_ov002_0215f8b8
extern "C" ARM void BuildTacticsWindowText_ov002_0215f8b8(unsigned char *menu, char *buffer, int hasFrame) {
    char positionEntryText[8];
    char colorEntryText[8];
    if (buffer == NULL) return;

    int cursorIndex = *(short *) (menu + 0x1c00 + 2);
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    int text = ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0xfa2));
    AppendXPositionTag_02041a28(buffer, (0xf0 - func_020420e8(text, 0)) >> 1);
    func_02041fac(buffer, text, 0xf);

    int entryIndex                    = 0;
    GameState *gameState            = GameState::GetInstance();
    unsigned char memberCount      = *(menu + 0x1000 + 0xc73);
    signed char *memberList         = (signed char *) (menu + 0x1c00 + 0x6e);
    int language                 = func_0200fb08((struct Struct_02000c9c_8 *) gameState);
    struct Struct_ov002_0216ca70 *columnLayout = &gTacticsColumnXPositions_ov002_0216ca70[language];
    signed char *var10          = &gTacticsColumnEntryXOffsets_ov002_0216ca10[language * 2];
    __clear(positionEntryText, 8);
    __clear(colorEntryText, 8);
    AppendXOffsetTag_02041acc(positionEntryText, var10[0]);
    AppendXOffsetTag_02041acc(colorEntryText, var10[1]);
    int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
    int positionEntryIndex = memberCount + 1;
    int colorEntryIndex = positionEntryIndex + memberCount + 1;
    for (unsigned char i = 0; i < memberCount; i++) {
        int memberIndex        = memberList[i];
        GameObject *member = gameState->GetPartyMemberByIndex(memberIndex);
        if (member == NULL) continue;
        AppendTextColorTag_02041e70(buffer, GetPartyMemberTextColor_ov002_02159774(menu, memberIndex, 0, 1, 1));
        text = (int) member->baseStats_;
        AppendText_02042058(buffer, (const char *) text);
        AppendXPositionTag_02041a28(buffer, 0x4a);
        AppendTextColorTag_02041e70(buffer, 0xf);
        short tacticStringId = (signed char) *(int *) (func_02053c6c((unsigned char *) member) + 0x94c) + 0x109c;
        if (memberIndex == protagonistIndex) tacticStringId = 0x109b;
        AppendMenuEntry_02041b70(
            buffer, entryIndex,
            (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(tacticStringId)));
        AppendXPositionTag_02041a28(buffer, columnLayout->unknown_0_);
        AppendMenuEntry_02041b70(buffer, positionEntryIndex, positionEntryText);
        AppendXPositionTag_02041a28(buffer, columnLayout->unknown_2_);
        AppendMenuEntry_02041b70(buffer, colorEntryIndex, colorEntryText);
        AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
        entryIndex++;
        positionEntryIndex++;
        colorEntryIndex++;
    }
    AppendPositionTag_02041a90(buffer, 0x4a, gTacticsLastEntryYPositions_ov002_0216ca44[memberCount]);
    AppendMenuEntry_02041b70(
        buffer, entryIndex,
        (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x11fa)));
    AppendHorizontalLineTag_02041cc0(buffer, gTacticsLineYPositions_ov002_0216ca1c[memberCount]);
}
