#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
extern "C" void __clear(void *arg0, int arg1);
extern "C" void *GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void SetMessageNumber_020465c0(void *window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(void *window, int index, int width);
extern "C" void func_020474a8(void *arg0, int arg1, const char *arg2, char *arg3);
#endif

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int GetPartyTrickListId_ov002_0215a9b4(void *menu, short listIndex);
extern "C" int GetPartyTrickByListId_0206e3d4(int flagManager, int listId);
extern "C" void SetMenuWindowPageNumber_ov002_0215b918(unsigned char *menu, int windowId, int page, int pageCount);
extern "C" char *func_0205ec34(void);
extern "C" char gPartyTrickColumnTag_ov002_0216d2b4[];

// USA: BuildPartyTrickListWindowText_ov002_02160aa0
#if defined(jpn)
extern "C" ARM void BuildPartyTrickListWindowText_ov002_02160aa0(unsigned char *arg0, char *arg1, int arg2) {
    if (arg1 == NULL) return;

    short var0                                    = *(short *) (arg0 + 0x1a00 + 0xd4);
    int var1                                 = var0 % 16;
    *(unsigned char *) (arg0 + 0x2000 + 0x2b4) = var0 / 16;
    if (arg2) {
        AppendFrameTag_02041c08(arg1, var1, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(arg1, var1);

    short var2 = 0;
    unsigned char var3;
    unsigned char var4 = *(unsigned char *) (arg0 + 0x2000 + 0x2b4) << 4;
    var3             = var4 + 0x10;
    char *var5      = func_0205ec34();
    for (; var4 < var3; var4++) {
        var1 = GetPartyTrickByListId_0206e3d4((int) var5, GetPartyTrickListId_ov002_0215a9b4(arg0, var4));
        if (var1 == 0) {
            AppendTextColorTag_02041e70(arg1, 0xf);
            AppendMenuEntry_02041b70(arg1, var2,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (arg0 + 8)))->GetString(0x119c + 1)));
        } else if (*(unsigned int *) (arg0 + 0x2000 + 0x2b0) & (1 << (var1 - 1))) {
            AppendTextColorTag_02041e70(arg1, 0xf);
            AppendMenuEntry_02041b70(arg1, var2,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (arg0 + 8)))->GetString((short) (var1 + 0x119d))));
        } else {
            AppendTextColorTag_02041e70(arg1, 0xf);
            AppendMenuEntry_02041b70(arg1, var2,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (arg0 + 8)))->GetString(0x119c)));
        }
        var2++;
        if (var4 & 1) {
            AppendText_02042058(arg1, *(const char **) (arg0 + 0x1000 + 0xaa4));
        } else {
            AppendText_02042058(arg1, gPartyTrickColumnTag_ov002_0216d2b4);
        }
    }
    AppendTextColorTag_02041e70(arg1, 0xf);
    char var6[0x40];
    __clear(var6, 0x40);
    void *var7 = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(var7);
    SetMessageNumber_020465c0(var7, 0, *(unsigned char *) (arg0 + 0x2000 + 0x2b4) + 1);
    SetMessageNumberWidth_020465f0(var7, 0, 1);
    SetMessageNumber_020465c0(var7, 1, 2);
    SetMessageNumberWidth_020465f0(var7, 1, 1);
    func_020474a8(var7, 8,
                  (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (arg0 + 8)))->GetString(0x119a)),
                  var6);
    AppendText_02042058(arg1, var6);
    AppendText_02042058(arg1,
                  (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (arg0 + 8)))->GetString(0x119b)));
}
#else
extern "C" ARM void BuildPartyTrickListWindowText_ov002_02160aa0(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;

    short cursorIndex                                    = *(short *) (menu + 0x1c00 + 0xc);
    int index                                 = cursorIndex % 16;
    *(unsigned char *) (menu + 0x2000 + 0x484) = cursorIndex / 16;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, index, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, index);

    short entryIndex = 0;
    unsigned char pageEndIndex;
    unsigned char i = *(unsigned char *) (menu + 0x2000 + 0x484) << 4;
    pageEndIndex             = i + 0x10;
    char *flagManager      = func_0205ec34();
    for (; i < pageEndIndex; i++) {
        index = GetPartyTrickByListId_0206e3d4((int) flagManager, GetPartyTrickListId_ov002_0215a9b4(menu, i));
        if (index == 0) {
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendMenuEntry_02041b70(buffer, entryIndex,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x119c + 1)));
        } else if (*(unsigned int *) (menu + 0x2000 + 0x480) & (1 << (index - 1))) {
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendMenuEntry_02041b70(buffer, entryIndex,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString((short) (index + 0x119d))));
        } else {
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendMenuEntry_02041b70(buffer, entryIndex,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x119c)));
        }
        entryIndex++;
        if (i & 1) {
            AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
        } else {
            AppendText_02042058(buffer, gPartyTrickColumnTag_ov002_0216d2b4);
        }
    }
    AppendTextColorTag_02041e70(buffer, 0xf);
    SetMenuWindowPageNumber_ov002_0215b918(menu, 0x22, *(unsigned char *) (menu + 0x2000 + 0x484), 2);
}
#endif
