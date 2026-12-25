#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"

struct Struct_ov005_02153954 {
    char unknown_0_[0xdf8];
    Struct_0201099c_3 unknown_df8_;
    char unknown_e00_[LOW_REGION(0xf80, 0xf84) - 0xdf8 - sizeof(Struct_0201099c_3)];
    short nextWidth_f84_;
    short nextHeight_f86_;
    short nextX_f88_;
    short nextY_f8a_;
    char unknown_f8c_[LOW_REGION(0x3d33 - 0xf88, 0x3dbb - 0xf8c)];
    signed char selectionIndex_3dbb_;
    char unknown_3dbc_[LOW_REGION(0x3d54, 0x3ddc) - LOW_REGION(0x3d34, 0x3dbc)];
    unsigned char itemCommandStep_3ddc_;
    unsigned char cursorChange_3ddd_;
    signed char cursorIndex_3dde_;
    unsigned char itemCommandState_3ddf_;
};

extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendText_02042058(char* buffer, const char* text);

// USA: BuildEquipMenuItemCommandText_ov005_02159a30
extern "C" ARM void BuildEquipMenuItemCommandText_ov005_02159a30(Struct_ov005_02153954* equipMenuUI, char* buffer, int hasFrame) {
    if (buffer == NULL)
        return;
    int entryIndex = equipMenuUI->cursorIndex_3dde_;
    if (hasFrame)
        AppendFrameTag_02041c08(buffer, entryIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, entryIndex);
    int entryCount = 4;
    int isEquippedItem = 0;
    if (equipMenuUI->selectionIndex_3dbb_ >= 0 && equipMenuUI->selectionIndex_3dbb_ < 8) {
        entryCount--;
        isEquippedItem = 1;
    }
#if defined(jpn)
    for (int i = 0; i < entryCount; i++) {
        if (isEquippedItem) {
            if (i == 0)
                AppendMenuEntry_02041b70(buffer, i, ((StringList*)(&equipMenuUI->unknown_df8_))->GetString(4));
            else
                AppendMenuEntry_02041b70(buffer, i, ((StringList*)(&equipMenuUI->unknown_df8_))->GetString((short)(i + 1)));
        } else {
            AppendMenuEntry_02041b70(buffer, i, ((StringList*)(&equipMenuUI->unknown_df8_))->GetString((short)i));
        }
        if (i != entryCount - 1)
            AppendText_02042058(buffer, ((StringList*)(&equipMenuUI->unknown_df8_))->GetString(0x64));
    }
#else
    Struct_0201099c_3* stringList = &equipMenuUI->unknown_df8_;
    const char* separator = ((StringList*)(stringList))->GetString(0x64);
    int maxWidth = 0;
    for (int i = 0; i < entryCount; i++) {
        short stringId = i;
        if (isEquippedItem) {
            stringId++;
            if (i == 0)
                stringId = 4;
        }
        const char* text = ((StringList*)(stringList))->GetString(stringId);
        int width = func_020420e8(text, 0);
        if (maxWidth < width)
            maxWidth = width;
        AppendMenuEntry_02041b70(buffer, i, text);
        if (i != entryCount - 1)
            AppendText_02042058(buffer, separator);
    }
    int tileWidth = ((maxWidth + 0x1b) & ~7) >> 3;
    tileWidth += tileWidth & 1;
    equipMenuUI->nextWidth_f84_ = tileWidth;
    equipMenuUI->nextHeight_f86_ = 7;
    equipMenuUI->nextX_f88_ = (0x20 - tileWidth) >> 1;
    equipMenuUI->nextY_f8a_ = 9;
#endif
}
