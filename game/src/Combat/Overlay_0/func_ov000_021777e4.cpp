#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_0201099c_3;

struct Struct_ov000_021777e4_4 {
    char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_021777e4 {
    char unknown_0_[0x24];
    unsigned char flags_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x88 - 0x50];
    char nameText_68_[0x488 - 0x88];
#else
    char unknown1_50_[0x68 - 0x50];
    char nameText_68_[0x448 - 0x68];
#endif
};

struct Struct_ov000_021777e4_2 {
#if defined(jpn)
    char unknown_0_[0x8b4];
#else
    char unknown1_0_[0x94c];
#endif
    int tactic_94c_;
};

struct Struct_ov000_021777e4_3 {
    char unknown_0_[0x6c];
    signed char panelOrder_6c_[0xb8 - 0x6c];
    char stringList_b8_[0x958 - 0xb8];
    Struct_ov000_021777e4 panels_958_[4];
#if defined(jpn)
    char unknown_1b78_[0x1fa3 - 0x958 - 4 * 0x488];
#else
    char unknown_1a78_[0x1d6b - 0x958 - 4 * 0x448];
#endif
    signed char memberListRow_1d6b_;
    char unknown_1d6c_[0x1d74 - 0x1d6c];
    unsigned char memberIndices_1d74_[8];
};

extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" Struct_ov000_021777e4_2* func_02053c6c(unsigned char* arg0);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int GetHPLevel_ov000_02170c7c(Struct_ov000_021777e4* panel);
extern "C" int AppendHPColorTag_02041dd0(char* buffer, int hpLevel);
#if defined(jpn)
extern "C" void func_0203bdf4(char* arg0, char* arg1);
#define func_0203c248 func_0203bdf4
#else
extern "C" void func_0203c248(char* arg0, char* arg1);
#endif
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" int AppendText_02042058(char* buffer, const char* text);
#if defined(jpn)
extern char data_ov000_02185160[];
#endif

static inline int inline_ov000_02156cc4_2(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: BuildTacticsMemberListText_ov000_021777e4
extern "C" ARM void BuildTacticsMemberListText_ov000_021777e4(Struct_ov000_021777e4_3* battleUI, char* buffer) {
    if (buffer == NULL) return;

    Struct_ov000_021777e4* panel;
    GameState* gameState;
    int memberListRow;
    int entryIndex;
    Struct_ov000_021777e4_4* party;
    unsigned char i;
    GameObject* partyMember;
    Struct_ov000_021777e4_2* memberData;
    signed char tactic;
#if defined(jpn)
    char memberName[0x20];
#else
    char memberName[0x80];
#endif
    int memberIndex;

    gameState = GameState::GetInstance();
    memberListRow = battleUI->memberListRow_1d6b_;
    entryIndex = 0;

    if (HasCursorFrame_ov000_0217542c(battleUI)) {
        AppendFrameTag_02041c08(buffer, memberListRow, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, memberListRow);

    party = (Struct_ov000_021777e4_4*)GetParty_02010828(gameState);
    for (i = 0; i < party->memberCount_f7c_; i++) {
        panel = &battleUI->panels_958_[battleUI->panelOrder_6c_[i]];
        memberIndex = panel->memberIndex_4c_;
        if (!inline_ov000_02156cc4_2(memberIndex)) continue;
        if (panel->flags_24_ & 2) continue;

        partyMember = gameState->GetPartyMemberByIndex(memberIndex);
        if (partyMember == NULL) return;
        memberData = func_02053c6c((unsigned char*)partyMember);
        __clear(memberName, sizeof(memberName));
        tactic = memberData->tactic_94c_;

        AppendHPColorTag_02041dd0(buffer, GetHPLevel_ov000_02170c7c(panel));
        func_0203c248(panel->nameText_68_, memberName);
        AppendMenuEntry_02041b70(buffer, entryIndex, memberName);
        AppendXPositionTag_02041a28(buffer, 0x4e);
        AppendHPColorTag_02041dd0(buffer, 0);
        AppendText_02042058(buffer, ((StringList*)((struct Struct_0201099c_3*)battleUI->stringList_b8_))->GetString((short)(tactic + 0x753e)));
        AppendText_02042058(buffer, ((StringList*)((struct Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0));
        battleUI->memberIndices_1d74_[entryIndex] = memberIndex;
        entryIndex++;
    }
    battleUI->memberIndices_1d74_[entryIndex] = 4;
#if defined(jpn)
    AppendMenuEntry_02041b70(buffer, entryIndex, data_ov000_02185160);
#else
    AppendMenuEntry_02041b70(buffer, entryIndex, GetGameString((eGameString)(0x1a)));
#endif
}
