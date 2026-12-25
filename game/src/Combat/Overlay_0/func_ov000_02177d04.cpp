#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;
struct PartyMember_02054000;

struct Struct_ov000_02177d04 {
    int unknown_0_;
    const char* pName_4_;
};

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int GetHPLevel_ov000_02170c7c(void* panel);
extern "C" int AppendHPColorTag_02041dd0(char* buffer, int hpLevel);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" Struct_ov000_02177d04* GetEquippedWeaponItemData_02054000(struct PartyMember_02054000* gameObject);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: BuildPartyMemberWeaponListText_ov000_02177d04
extern "C" ARM void BuildPartyMemberWeaponListText_ov000_02177d04(char* battleUI, char* buffer) {
    GameState* gameState = GameState::GetInstance();
    unsigned char memberCount = *((unsigned char*)GetParty_02010828(gameState) + 0xf7c);
    const char* separatorText = (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0));
#if defined(jpn)
    signed char cursorIndex = *(signed char*)(battleUI + 0x1f00 + 0xa3);
#else
    signed char cursorIndex = *(signed char*)(battleUI + 0x1d00 + 0x6b);
#endif

    if (HasCursorFrame_ov000_0217542c(battleUI)) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    for (unsigned char i = 0; i < memberCount; i++) {
        signed char memberIndex = *(signed char*)(battleUI + 0x70 + i);
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, memberIndex);
        if (panel == 0) {
            continue;
        }
        GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
        if (partyMember == 0) {
            continue;
        }
        AppendHPColorTag_02041dd0(buffer, GetHPLevel_ov000_02170c7c(panel));
        AppendMenuEntry_02041b70(buffer, i, partyMember->baseStats_->unk);
        AppendXPositionTag_02041a28(buffer, 0x46);
        AppendHPColorTag_02041dd0(buffer, 0);
        Struct_ov000_02177d04* weaponItemData = GetEquippedWeaponItemData_02054000((struct PartyMember_02054000*)partyMember);
        if (weaponItemData != 0) {
#if defined(jpn)
            AppendText_02042058(buffer, weaponItemData->pName_4_);
#else
            char capitalizedName[0x100];
            __clear(capitalizedName, 0x100);
            CopyCapitalizedText_0206819c(weaponItemData->pName_4_, capitalizedName, 0);
            AppendText_02042058(buffer, capitalizedName);
#endif
        }
        if (i != memberCount - 1) {
            AppendText_02042058(buffer, separatorText);
        }
    }
}
