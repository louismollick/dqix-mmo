#include <globaldefs.h>


struct StringListEntry_02072a68 {
    short id_0_;
    void* pText_4_;
};

struct StringList_02072a68_2 {
    struct StringListEntry_02072a68* unknown_0_;
    short capacity_4_;
};

extern "C" int GetMessageWindow_020421a0();
extern "C" int AppendHPColorTag_02041dd0(char* buffer, int hpLevel);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: func_ov012_0218a2b8
extern "C" ARM void func_ov012_0218a2b8(unsigned char* arg0, char* arg1) {
    if (arg1 == 0) return;
    GetMessageWindow_020421a0();

    if (arg0[0x1371] == 8) {
        AppendHPColorTag_02041dd0(arg1, 4);
    }

    void* var3 = FindStringInList_02072a68((struct StringList_02072a68_2*)(arg0 + 0x133c), (short)(arg0[0x13fe] + 0x13));
    AppendMenuEntry_02041b70(arg1, 0, (const char*)var3);

    if (arg0[0x1371] == 8) {
        AppendHPColorTag_02041dd0(arg1, 0);
    }

    void* var4 = FindStringInList_02072a68((struct StringList_02072a68_2*)(arg0 + 0x133c), 0x29);
    int var5 = func_020420e8((char*)var4, 0);
    AppendPositionTag_02041a90(arg1, (0x48 - var5) >> 1, 1);
    AppendText_02042058(arg1, (const char*)var4);
}
