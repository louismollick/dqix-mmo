#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;

extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendHPColorTag_02041dd0(char* buffer, int hpLevel);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int GetHPLevel_ov000_02170c7c(void* panel);

struct Struct_ov000_02178648 {
    char unknown_0_[0x3c];
    unsigned int unknown_3c_0_ : 30;
    unsigned int isInBackLine_3f_6_ : 1;
    unsigned int unknown_3f_7_ : 1;
};

struct Struct_ov000_02178648_2 {
    char unknown_0_[0x4c];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x50];
#else
    char unknown1_50_[0x448 - 0x50];
#endif
};

// USA: BuildBattleLineUpMenuText_ov000_02178648
extern "C" ARM void BuildBattleLineUpMenuText_ov000_02178648(char* battleUI, char* buffer) {
    if (buffer == NULL) return;

#if defined(jpn)
    signed char memberListRow = *(signed char*)(battleUI + 0x1fa3);
#else
    signed char memberListRow = *(signed char*)(battleUI + 0x1d6b);
#endif
    int entryIndex = 0;
    unsigned char lineUpMemberCount;
    GameState* gameState = GameState::GetInstance();
    GetParty_02010828(gameState);

    if (HasCursorFrame_ov000_0217542c(battleUI)) {
        AppendFrameTag_02041c08(buffer, memberListRow, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, memberListRow);

    lineUpMemberCount = *(unsigned char*)(battleUI + 0x79);
    for (unsigned char i = 0; i < lineUpMemberCount; i++) {
        struct Struct_ov000_02178648_2* panel = &((struct Struct_ov000_02178648_2*)(battleUI + 0x958))[*(signed char*)(battleUI + i + 0x70)];
        GameObject* partyMember = gameState->GetPartyMemberByIndex((signed char)panel->memberIndex_4c_);
        if (partyMember != NULL) {
            AppendHPColorTag_02041dd0(buffer, GetHPLevel_ov000_02170c7c(panel));
            AppendMenuEntry_02041b70(buffer, entryIndex, (const char*)partyMember->baseStats_);
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendXPositionTag_02041a28(buffer, 0x46);
            struct Struct_ov000_02178648* baseStats = (struct Struct_ov000_02178648*)partyMember->baseStats_;
            AppendText_02042058(buffer, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString((short)((unsigned short)baseStats->isInBackLine_3f_6_ + 0x7551))));
            if (i != lineUpMemberCount - 1) {
                AppendText_02042058(buffer, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0)));
            }
        }
        entryIndex++;
    }
#if !defined(jpn)
    AppendXPositionTag_02041a28(buffer, 0x7a);
#endif
}
