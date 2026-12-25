#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;

extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int func_020420e8(const char *arg0, int arg1);
extern "C" void AppendPositionTag_02041a90(char *buffer, int x, int y);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int func_02041fac(char *arg0, int arg1, int arg2);
extern "C" int AppendYOffsetTag_02041b00(char *buffer, int yOffset);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendXPositionTag_02041a28(char *buffer, int x);
extern "C" int AppendFilledRectTag_02041bac(char *buffer, int colorIndex, int x, int y, int width, int height);
extern "C" int AppendHorizontalLineTag_02041cc0(char *buffer, int y);
extern "C" void *__clear(void *arg0, int arg1);

extern "C" char data_ov002_0216d2b3[];

// USA: BuildVolumeSettingsWindowText_ov002_02160ce8
extern "C" ARM void BuildVolumeSettingsWindowText_ov002_02160ce8(unsigned char *menu, char *buffer, int hasFrame) {
    unsigned char *volumeLevels[3];
    short labelStringId;
    int levelMarkerX;
    unsigned char row;
    short levelStringId;
    int levelX;
    unsigned char levelIndex;
    if (buffer == NULL) return;
    GameState::GetInstance();
    int cursorIndex  = *(short *) (menu + 0x1c0e);
    int rowEntryIndex     = 0;
    int levelEntryIndex = 3;
    __clear(volumeLevels, 0xc);
    volumeLevels[0] = menu + 0x1c2c;
    volumeLevels[1] = menu + 0x1c2d;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    char *title = ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0xfa6));
    AppendPositionTag_02041a90(buffer, (0xf0 - func_020420e8(title, 0)) >> 1, 4);
    AppendText_02042058(buffer, title);
    func_02041fac(buffer, (int) data_ov002_0216d2b3, 0x10);
    labelStringId = 0x11f8;
    for (row = 0; row < 3; row++) {
        if (row == 2) {
            AppendYOffsetTag_02041b00(buffer, 7);
        }
        AppendTextColorTag_02041e70(buffer, 0xf);
        AppendMenuEntry_02041b70(buffer, rowEntryIndex,
                      ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(labelStringId++)));
        if (row != 2) {
            AppendXPositionTag_02041a28(buffer, 0x5a);
            levelStringId = 0x11fb;
            AppendTextColorTag_02041e70(buffer, 3);
            AppendText_02042058(
                buffer, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(levelStringId++)));
            levelX = 0x7d;
            for (levelIndex = 0; levelIndex < 5; levelIndex++) {
                AppendXPositionTag_02041a28(buffer, levelX);
                int levelColor = 0xf;
                if (levelIndex + 1 == *volumeLevels[row]) {
                    levelColor  = 5;
                    levelMarkerX = levelX;
                }
                AppendTextColorTag_02041e70(buffer, levelColor);
                AppendMenuEntry_02041b70(buffer, levelEntryIndex,
                              ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(levelStringId++)));
                levelEntryIndex++;
                levelX += 0x10;
            }
            AppendXPositionTag_02041a28(buffer, 0xce);
            AppendTextColorTag_02041e70(buffer, 3);
            AppendText_02042058(
                buffer, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(levelStringId)));
            AppendXPositionTag_02041a28(buffer, levelMarkerX + 3);
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendText_02042058(
                buffer, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x1202)));
        }
        if (row != 2) {
            AppendText_02042058(buffer, *(char **) (menu + 0x1bdc));
        }
        rowEntryIndex++;
    }
    AppendFilledRectTag_02041bac(buffer, 0xf, 0x4e, 0x10, 1, 0x24);
    AppendHorizontalLineTag_02041cc0(buffer, 0x34);
}
