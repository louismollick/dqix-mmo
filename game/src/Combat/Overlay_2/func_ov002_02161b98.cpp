#include <globaldefs.h>
#include "Input/Input.h"

#define RG(u, j) (u)

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
struct MenuCursor_0205c4a8;
struct MenuCursor_0205bb84;
struct MenuCursor_0205bcdc;

extern "C" struct TextWindow_0205d0e0 *FindTextWindow_0205d81c(struct TextWindowManager_0205d81c *windowManager, int windowId);
extern "C" int GetCursorPageCount_0205c6e4(unsigned char *windowManager);
extern "C" void ChangeMenuCursorPage_0205c4a8(struct MenuCursor_0205c4a8 *cursor, int pageStep);
extern "C" int GetMenuCursorIndex_0205bb84(struct MenuCursor_0205bb84 *cursor);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc *cursor, int index);
extern "C" void SetMenuCursorIndex_0205bb04(void *cursor, int index);

// USA: UpdatePageArrowTouch_ov002_02161b98
extern "C" ARM int UpdatePageArrowTouch_ov002_02161b98(char *menu) {
    int touchX;
    int touchY;
    short tileX;
    short rightTileX;
    char *windowManager;
    struct TextWindow_0205d0e0 *textWindow;
    if (g_touchInput.pressed_ == 0) {
        goto ret0;
    }
    g_touchInput.GetTouchPoint(&touchX, &touchY);
    textWindow = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c *) (menu + RG(0x2c8 + 0xc00, 0xe20)),
                                   *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)) & 0xff);
    if (textWindow == 0) {
        goto ret0;
    }
    short tileY; tileY = *(short *) ((char *) textWindow + 0xae);
    short height; height = *(short *) ((char *) textWindow + 0xaa);
    tileX = *(short *) ((char *) textWindow + 0xac);
    short width; width = *(short *) ((char *) textWindow + 0xa8);
    short bottomTileY; bottomTileY = tileY;
    rightTileX = tileX;
    rightTileX += width;
    bottomTileY += height;
    int arrowRowTouchY; arrowRowTouchY = touchY;
    int bottomY; bottomY = (short) (bottomTileY * 8);
    if (bottomY - 16 <= arrowRowTouchY && arrowRowTouchY < bottomY) {
        windowManager = menu + RG(0x2c8 + 0xc00, 0xe20);
        if (GetCursorPageCount_0205c6e4((unsigned char *) windowManager) == 1) {
            return 0;
        }
        int leftArrowX = (short) (tileX * 8);
        if (leftArrowX <= touchX && touchX < leftArrowX + 16) {
            ChangeMenuCursorPage_0205c4a8((struct MenuCursor_0205c4a8 *) (windowManager + 0x54), -1);
            *(int *) (menu + 0x1000 + RG(0xbc8, 0xa90)) = 1;
        }
        int rightArrowTouchX = touchX;
        int rightArrowX = (short) (rightTileX * 8);
        if (rightArrowX - 16 <= rightArrowTouchX && rightArrowTouchX < rightArrowX) {
            ChangeMenuCursorPage_0205c4a8((struct MenuCursor_0205c4a8 *) (windowManager + 0x54), 1);
            *(int *) (menu + 0x1000 + RG(0xbc8, 0xa90)) = 1;
        }
        int index = GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84 *) (windowManager + 0x54));
        SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc *) (windowManager + 4), index);
        SetMenuCursorIndex_0205bb04(windowManager + 0x54, index);
    }
    return 1;
ret0:
    return 0;
}
