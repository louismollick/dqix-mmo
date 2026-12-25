#if defined(jpn)
#define R(j,u) (j)
extern const char data_ov012_0218bfd7[];
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);

struct Struct_ov012_02189934 {
    unsigned short dqLocationCount_0_0_ : 5;
};

// USA: BuildProfileLocationCategoryWindowText_ov012_02189934
extern "C" ARM void BuildProfileLocationCategoryWindowText_ov012_02189934(char* profileMenu, char* buffer, int hasFrame) {
    if (buffer == NULL) return;

    int cursorIndex = *(int*)(profileMenu + R(0x1430, 0x13d8));
    if (hasFrame != 0) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    AppendMenuEntry_02041b70(buffer, 0, (const char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(profileMenu + R(0x1314, 0x133c)), 7));
    AppendText_02042058(buffer, *(char**)(profileMenu + R(0x1348, 0x1378)));

    AppendMenuEntry_02041b70(buffer, 1, (const char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(profileMenu + R(0x1314, 0x133c)), 8));
    AppendText_02042058(buffer, *(char**)(profileMenu + R(0x1348, 0x1378)));

    if (((struct Struct_ov012_02189934*)(profileMenu + R(0x141c, 0x13c4)))->dqLocationCount_0_0_ == 0) {
        AppendTextColorTag_02041e70(buffer, 3);
    }

    AppendMenuEntry_02041b70(buffer, 2, (const char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(profileMenu + R(0x1314, 0x133c)), 9));
    AppendText_02042058(buffer, *(char**)(profileMenu + R(0x1348, 0x1378)));

    if (((struct Struct_ov012_02189934*)(profileMenu + R(0x141c, 0x13c4)))->dqLocationCount_0_0_ == 0) {
#if defined(jpn)
        AppendText_02042058(buffer, data_ov012_0218bfd7);
#else
        AppendTextColorTag_02041e70(buffer, 0xf);
#endif
    }

    AppendMenuEntry_02041b70(buffer, 3, (const char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(profileMenu + R(0x1314, 0x133c)), 0x6d));
}
