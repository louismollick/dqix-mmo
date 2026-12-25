#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Combat/Main/BattleList.h>
#include "Resource/StringList.h"

struct MenuCursor_0205c508;
struct Struct_0201099c_3;
struct ItemTable_0201099c_10;
struct PartyMember_02054000;
struct Struct_ov000_0217831c {
    unsigned int unknown_0_;
    const char* pName_4_;
};
struct Struct_ov000_0217831c_2 {
    unsigned char unknown_0_[0x18];
    short itemId_18_;
};

struct Struct_ov000_0217831c_3 {
    unsigned char unknown_0_[0x26];
    short itemIds_26_[37];
    signed char partyOrder_70_[0x48];
    unsigned char stringList_b8_[0x48];
    unsigned char itemTable_100_[0xdc];
#if defined(jpn)
    unsigned char keyCursor_1dc_[0x1dc7];
#else
    unsigned char keyCursor_1dc_[0x1b8f];
#endif
    signed char memberListRow_1d6b_;
    unsigned char unknown_1d6c_[3];
    signed char weaponListRow_1d6f_;
};

extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
extern "C" struct Struct_ov000_0217831c_2* GetEquippedWeaponItemData_02054000(struct PartyMember_02054000* gameObject);
extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" struct Struct_ov000_0217831c* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" int AppendText_02042058(char* buffer, const char* text);
#if defined(jpn)
extern "C" int AppendXOffsetTag_02041acc(char* arg0, int arg1);
#else
extern "C" int AppendXOffsetTag_02041acc(char* buffer, int xOffset);
#endif
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void __clear(void* arg0, unsigned int arg1);

// USA: BuildBattleWeaponListText_ov000_0217831c
extern "C" ARM void BuildBattleWeaponListText_ov000_0217831c(Struct_ov000_0217831c_3* battleUI, char* buffer)
{
    int pageStartIndex;
    int pageEndIndex;
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508*)battleUI->keyCursor_1dc_, &pageStartIndex, &pageEndIndex);
    signed char pageStart = pageStartIndex;
    signed char pageEnd = pageEndIndex;
    struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)battleUI->stringList_b8_;
    const char* separatorText = ((StringList*)(stringList))->GetString(0);
    signed char weaponListRow = battleUI->weaponListRow_1d6f_;
    const char* fallbackName = ((StringList*)(stringList))->GetString(5);
    int entryIndex = 0;
    signed char memberIndex = battleUI->partyOrder_70_[battleUI->memberListRow_1d6b_];
    int equippedItemId = -1;
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    struct Struct_ov000_0217831c_2* weaponItemData = GetEquippedWeaponItemData_02054000((struct PartyMember_02054000*)partyMember);
    if (weaponItemData != NULL) {
        equippedItemId = weaponItemData->itemId_18_;
    }
    if (HasCursorFrame_ov000_0217542c(battleUI)) {
        AppendFrameTag_02041c08(buffer, weaponListRow - pageStart, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, weaponListRow - pageStart);
    for (signed char i = pageStart; i < pageEnd; i++) {
        char entryText[0x40];
        __clear(entryText, sizeof(entryText));
        int itemId = battleUI->itemIds_26_[i];
        struct Struct_ov000_0217831c* itemData = FindItemData_020dedd0((struct ItemTable_0201099c_10*)battleUI->itemTable_100_, itemId);
        const char* itemName = fallbackName;
        if (itemData != NULL) {
#if defined(jpn)
            itemName = itemData->pName_4_;
#else
            char capitalizedName[0x100];
            __clear(capitalizedName, sizeof(capitalizedName));
            CopyCapitalizedText_0206819c(itemData->pName_4_, capitalizedName, 0);
            itemName = capitalizedName;
#endif
        }
        if (equippedItemId == itemId) {
            AppendText_02042058(entryText, ((StringList*)(stringList))->GetString(0x13));
#if !defined(jpn)
            AppendXOffsetTag_02041acc(entryText, 3);
#endif
        } else {
            AppendXOffsetTag_02041acc(entryText, 8);
        }
        AppendText_02042058(entryText, itemName);
        AppendMenuEntry_02041b70(buffer, entryIndex, entryText);
        if (i != pageEnd - 1) {
            AppendText_02042058(buffer, separatorText);
        }
        entryIndex++;
    }
}
