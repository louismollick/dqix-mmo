#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define RG(u, j) (j)
extern "C" void func_02042638(char *arg0, int arg1, int arg2);
#define func_02041fac func_02042638
#else
#define RG(u, j) (u)
#endif

struct Struct_0201099c_3;

struct GameState;
extern "C" unsigned char GetTreasureMapCount_02011804(GameState* gameState);
extern "C" void AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" void func_02041fac(char *arg0, int arg1, int arg2);
extern "C" void AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" void AppendText_02042058(char *buffer, const char *text);

// USA: BuildItemCategoryWindowText_ov002_0215c52c
extern "C" ARM void BuildItemCategoryWindowText_ov002_0215c52c(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == 0) return;
    short stringId = 0x3ea;
    int entryCount     = 3;
    short cursorIndex   = *(short *) (menu + RG(0x1be4, 0x1aac));
    if (GetTreasureMapCount_02011804(GameState::GetInstance()) == 0) entryCount = 2;
    if (hasFrame) AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    func_02041fac(
        buffer, (int) ((StringList*)((Struct_0201099c_3 *) (menu + RG(0x20, 0x8))))->GetString(1000), 0x18);
    for (int i = 0; i < entryCount; i++) {
        AppendMenuEntry_02041b70(buffer, i, ((StringList*)((Struct_0201099c_3 *) (menu + RG(0x20, 0x8))))->GetString(stringId++));
        if (i != entryCount - 1) AppendText_02042058(buffer, *(const char **) (menu + RG(0x1bdc, 0x1aa4)));
    }
}
