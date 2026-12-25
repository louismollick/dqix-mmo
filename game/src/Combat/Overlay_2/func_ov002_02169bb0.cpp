#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d81c;
struct MenuCursor_0205bcdc;
struct TextWindow_0204c610;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" char *FindTextWindow_0205d81c(struct TextWindowManager_0205d81c *windowManager, int windowId);
extern "C" void GetTextWindowEntryRect_0204c610(struct TextWindow_0204c610 *textWindow, int entryIndex, short *outX, short *outY, short *outWidth, short *outHeight);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc *cursor, int index);
extern "C" void func_ov002_0215b268(char *arg0);
extern "C" void SetMenuCursorIndex_0205bb04(void *cursor, int index);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenVolumeSettingsWindow_ov002_02160c68(void *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateVolumeSettingsWindow_ov002_02169bb0
extern "C" ARM void UpdateVolumeSettingsWindow_ov002_02169bb0(char *menu) {
    int step = *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88));
    if (step == 0) {
        *(short *) (menu + RG(0x1c00 + 0xe, 0x1a00 + 0xd6)) = 0;
        *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenVolumeSettingsWindow_ov002_02160c68(menu);
        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) |= 4;
        *(short *) (menu + RG(0x1c00 + 0xe, 0x1a00 + 0xd6)) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + RG(0x2c8 + 0xc00, 0xe20)));
        unsigned char *volumeLevels[2];
        volumeLevels[0] = (unsigned char *) (menu + RG(0x2c + 0x1c00, 0x2f4 + 0x1800));
        volumeLevels[1] = (unsigned char *) (menu + RG(0x2d + 0x1c00, 0xf5 + 0x1a00));
        if (g_touchInput.pressed_ != 0) {
            int touchX, touchY;
            short entryX, entryY, entryWidth, entryHeight;
            g_touchInput.GetTouchPoint(&touchX, &touchY);
            char *window = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c *) (menu + RG(0x2c8 + 0xc00, 0xe20)), RG(0x23, 0x26));
            if (window != NULL) {
                short levelEntryIndex = 3;
                for (unsigned char row = 0; row < 2; row++) {
                    for (unsigned char level = 1; level <= 5; level++) {
                        short windowX = *(short *) (window + 0xac);
                        short windowY = *(short *) (window + 0xae);
                        GetTextWindowEntryRect_0204c610((struct TextWindow_0204c610 *) window, levelEntryIndex++, &entryX, &entryY, &entryWidth, &entryHeight);
                        entryX += (short) (windowX * 8);
                        entryY += (short) (windowY * 8);
                        if (touchX >= entryX && entryX + entryWidth > touchX && touchY >= entryY && entryY + entryHeight > touchY) {
                            *(short *) (menu + RG(0x1c00 + 0xe, 0x1a00 + 0xd6)) = row;
                            *volumeLevels[row]                         = level;
                            int cursorIndex                          = *(short *) (menu + RG(0x1c00 + 0xe, 0x1a00 + 0xd6));
                            char *windowManager                       = menu + RG(0x2c8 + 0xc00, 0xe20);
                            SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc *) (windowManager + 4), cursorIndex);
                            SetMenuCursorIndex_0205bb04(windowManager + 0x54, cursorIndex);
                            RebuildMenuWindowText_ov002_0215b9a4(menu, RG(0x23, 0x26), 0);
                            func_ov002_0215b268(menu);
                            return;
                        }
                    }
                }
            }
        } else {
            short row = *(short *) (menu + RG(0x1c00 + 0xe, 0x1a00 + 0xd6));
            if (row != 2) {
                unsigned char *levelByte = volumeLevels[row];
                int delta            = 0;
                if (g_keyManager.TestKeysPressed(0x20)) {
                    delta = -1;
                } else if (g_keyManager.TestKeysPressed(0x10)) {
                    delta = 1;
                }
                if (delta != 0) {
                    *levelByte += delta;
                    if (*levelByte == 0) *levelByte = 1;
                    if (*levelByte > 5) *levelByte = 5;
                    RebuildMenuWindowText_ov002_0215b9a4(menu, RG(0x23, 0x26), 0);
                    func_ov002_0215b268(menu);
                    return;
                }
            }
        }
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 0x14);
        if (((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) && *(short *) (menu + RG(0x1c00 + 0xe, 0x1a00 + 0xd6)) == 2) {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        }
    }
}
