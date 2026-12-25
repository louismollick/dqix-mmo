#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"



struct MenuCursor_0205c508;
struct MessageWindow_020465c0;
struct ItemTable_0201099c_10;
struct ItemBag_020a0b8c;
struct ItemBag_0207cf30_3;
struct TextWindowManager_0205d81c;

extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" char *GetMessageWindow_020421a0();
extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508 *cursor, int *outPageStartIndex, int *outPageEndIndex);
extern "C" void *func_02053c6c(unsigned char *arg0);
extern "C" int CountItemsInHolder_ov002_02157108(void *menu, int holder);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0 *window, int index, int number);
extern "C" char *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" void CopyCapitalizedText_0206819c(const char *text, char *outText, int font);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c *bag);
extern "C" int GetBagItemCount_020a0b3c(ItemBag_0207cf30_3 *bag, int itemId);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern "C" void SetMenuWindowPageNumber_ov002_0215b918(unsigned char *menu, int windowId, int page, int pageCount);
extern "C" char *FindTextWindow_0205d81c(struct TextWindowManager_0205d81c *windowManager, int windowId);

extern "C" char gRightAlignedItemCountFormat_ov002_0216d270[];

// USA: BuildItemListWindowText_ov002_0215c988
extern "C" ARM void BuildItemListWindowText_ov002_0215c988(char *arg0, char *arg1, int arg2) {
    char var25[0x100];
    char var26[0x100];
    char var27[0x40];
    int var28;
    int var29;
    if (arg1 == NULL) return;
    int var30 = *(short *) (arg0 + 0x1be8) & 7;
    if (arg2) {
        AppendFrameTag_02041c08(arg1, var30, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(arg1, var30);
    GameState *var31 = GameState::GetInstance();
    char *var32    = GetMessageWindow_020421a0();
    char *var33     = arg0 + 0x2c8 + 0xc00;
    int var34      = *(int *) (var33 + 0x68);
    int var35     = *(int *) (var33 + 0x58);
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508 *) (var33 + 0x54), &var28, &var29);
    int var36 = *(signed char *) (arg0 + 0x1c20);
    int var37 = (var36 >= 0 && var36 <= 3) ? 1 : 0;
    if (var37) {
        var34              = 0;
        var35             = 1;
        unsigned char *var38 = (unsigned char *) func_02053c6c((unsigned char *) GetPartyMemberBaseByIndex_0200ff1c(var31, var36));
        int var39             = CountItemsInHolder_ov002_02157108(arg0, var36);
        int var40             = 0;
        for (int var41 = 0; var41 < var39; var41++) {
            ClearMessageParams_02046380(var32);
            SetMessageNumber_020465c0((MessageWindow_020465c0 *) var32, 0, var40);
            char *var42 = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (arg0 + 0x3ec + 0x400),
                                                                        *(short *) (var38 + var41 * 2 + 0x454));
            if (var42 != 0) {
                __clear(var25, 0x100);
                CopyCapitalizedText_0206819c(*(char **) (var42 + 4), var25, 0);
                AppendMenuEntry_02041b70(arg1, var40, var25);
                if (var41 != var39 - 1) {
                    AppendText_02042058(arg1, *(char **) (arg0 + 0x1bdc));
                }
            }
            var40++;
        }
    } else if (var36 == 4) {
        unsigned char *var43 = (unsigned char *) GetParty_02010828(var31);
        int var44              = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c *) var43);
        if (*(int *) (arg0 + 0x1bb8) == 4) {
            var28 = 0;
            var29  = 8;
            if (var44 < 8) {
                var29 = var44;
            }
            var35 = (var44 + 7) / 8;
            var34  = 0;
        }
        if (var35 == 0) {
            var35 = 1;
        }
        int var45 = 0;
        for (int var46 = var28; var46 < var29; var46++) {
            ClearMessageParams_02046380(var32);
            SetMessageNumber_020465c0((MessageWindow_020465c0 *) var32, 0, var45);
            char *var47 = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (arg0 + 0x3ec + 0x400),
                                                                        *(short *) (var43 + var46 * 2 + 0xc));
            if (var47 != 0) {
                __clear(var26, 0x100);
                CopyCapitalizedText_0206819c(*(char **) (var47 + 4), var26, 0);
                AppendMenuEntry_02041b70(arg1, var45, var26);
                __clear(var27, 0x40);
                sprintf(var27, gRightAlignedItemCountFormat_ov002_0216d270,
                        GetBagItemCount_020a0b3c((ItemBag_0207cf30_3 *) var43, *(short *) (var47 + 0x18)));
                AppendText_02042058(arg1, var27);
                if (var46 != var29 - 1) {
                    AppendText_02042058(arg1, *(char **) (arg0 + 0x1bdc));
                }
            }
            var45++;
        }
    }
    int var48 = 0;
    if (var35 > 1) {
        SetMenuWindowPageNumber_ov002_0215b918((unsigned char *) arg0, 5, var34, var35);
        var48 = 1;
    } else {
        SetMenuWindowPageNumber_ov002_0215b918((unsigned char *) arg0, 5, var48, var48);
    }
    unsigned char *var49 =
        (unsigned char *) FindTextWindow_0205d81c((struct TextWindowManager_0205d81c *) (arg0 + 0x2c8 + 0xc00), 5);
    if (var49 != 0) {
        if (var48) {
            var49[0xc5] |= 8;
        } else {
            var49[0xc5] &= ~8;
        }
    }
}
