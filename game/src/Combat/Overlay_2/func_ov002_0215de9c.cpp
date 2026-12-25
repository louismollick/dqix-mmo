#include "GameState/GameState.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Party_02048150;
struct ItemTable_0201099c_10;
struct ItemBag_0207cf30_3;
struct ItemBag_020a0b8c;
struct MessageWindow_020465c0;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" char *GetMessageWindow_020421a0();
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" int IsInParty_02086ef0(Party_02048150 *party, int objectIndex);
extern "C" int CountItemsInHolder_ov002_02157108(void *menu, int holder);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0 *window, int index, int number);
extern "C" char *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void CopyCapitalizedText_0206819c(const char *text, char *outText, int font);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c *bag);
extern "C" int GetBagItemCount_020a0b3c(ItemBag_0207cf30_3 *bag, int itemId);
extern "C" void SetMenuWindowPageNumber_ov002_0215b918(unsigned char *menu, int windowId, int page, int pageCount);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" char data_ov002_0216d288[];
extern "C" char gRightAlignedItemCountFormat_ov002_0216d270[];

struct Struct_ov002_0215de9c {
    char unknown_0_[0x58];
    int pageCount_58_;
    char unknown_5c_[0xc];
    int cursorPage_68_;
};

// USA: BuildTargetItemListWindowText_ov002_0215de9c
extern "C" ARM void BuildTargetItemListWindowText_ov002_0215de9c(char *menu, char *buffer, int hasFrame) {
    char heldItemName[0x100];
    char bagItemName[0x100];
    char countText[0x40];
    if (buffer == NULL) return;
    int cursorRow = *(short *) (menu + 0x1b00 + 0xf4) & 7;
    if (*(int *) (menu + 0x1000 + 0xbb8) == 0xd) {
        if (hasFrame) {
            AppendFrameTag_02041c08(buffer, cursorRow, 8, 5, 5, 5);
        }
        AppendCursorTag_02041ea4(buffer, cursorRow);
    }
    GameState *gameState = GameState::GetInstance();
    char *messageWindow       = GetMessageWindow_020421a0();
    char *party   = (char *) GetParty_02010828(gameState);
    int targetIndex     = *(signed char *) (menu + 0x1c00 + 0x21);
    int isPartyMember        = 0;
    unsigned char *memberData;
    struct Struct_ov002_0215de9c *windowManager = (struct Struct_ov002_0215de9c *) (menu + 0x2c8 + 0xc00) + 1;
    windowManager--;
    int page  = windowManager->cursorPage_68_;
    int pageCount = windowManager->pageCount_58_;
    if (targetIndex >= 0 && targetIndex <= 3) {
        isPartyMember = 1;
    }
    if (isPartyMember) {
        GameObject *member = GetPartyMemberBaseByIndex_0200ff1c(gameState, targetIndex);
        if (member == NULL) return;
        memberData = func_02053c6c((unsigned char *) member);
        if (!IsInParty_02086ef0((Party_02048150 *) party, *(signed char *) (menu + 0x1c00 + 0x21))) return;
        int heldItemCount     = CountItemsInHolder_ov002_02157108(menu, *(signed char *) (menu + 0x1c00 + 0x21));
        int hasEmptyEntry = 0;
        if (heldItemCount < 8) hasEmptyEntry = 1;
        for (int i = 0; i < heldItemCount + hasEmptyEntry; i++) {
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, i);
            char *heldItem = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (menu + 0x3ec + 0x400),
                                                                        *(short *) (memberData + i * 2 + 0x454));
            if (heldItem != NULL) {
                __clear(heldItemName, 0x100);
                CopyCapitalizedText_0206819c(*(const char **) (heldItem + 4), heldItemName, 0);
                AppendMenuEntry_02041b70(buffer, i, heldItemName);
                if (i != heldItemCount - 1) {
                    AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
                } else if (hasEmptyEntry == 1) {
                    AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
                }
            } else if (i == heldItemCount) {
                AppendMenuEntry_02041b70(buffer, i, data_ov002_0216d288);
            }
        }
    } else {
        int endSlot;
        int slot = page * 8;
        endSlot   = slot + 8;
        int bagItemCount = CountItemsInHolder_ov002_02157108(menu, targetIndex);
        if (endSlot > bagItemCount) endSlot = bagItemCount;
        pageCount = (CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c *) party) + 7) / 8;
        for (; slot < endSlot; slot++) {
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, slot);
            char *bagItem = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (menu + 0x3ec + 0x400),
                                                                        *(short *) (party + slot * 2 + 0xc));
            if (bagItem == NULL) continue;
            __clear(bagItemName, 0x100);
            CopyCapitalizedText_0206819c(*(const char **) (bagItem + 4), bagItemName, 0);
            AppendMenuEntry_02041b70(buffer, slot, bagItemName);
            __clear(countText, 0x40);
            sprintf(countText, gRightAlignedItemCountFormat_ov002_0216d270,
                    GetBagItemCount_020a0b3c((ItemBag_0207cf30_3 *) party, *(short *) (bagItem + 0x18)));
            AppendText_02042058(buffer, countText);
            if (slot != endSlot - 1) {
                AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
            }
        }
    }
    if (pageCount > 1) {
        SetMenuWindowPageNumber_ov002_0215b918((unsigned char *) menu, 0xd, page, pageCount);
    } else {
        SetMenuWindowPageNumber_ov002_0215b918((unsigned char *) menu, 0xd, 0, 0);
    }
}
