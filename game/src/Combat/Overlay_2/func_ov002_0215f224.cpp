#include <globaldefs.h>
#include "Combat/Main/BattleList.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02041fac func_02042638
#endif

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int func_02041fac(char* arg0, int arg1, int arg2);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);

struct Struct_ov002_0215f224;
extern "C" void GetMenuCursorPageRange_0205c508(struct Struct_ov002_0215f224* cursor, int* outPageStartIndex, int* outPageEndIndex);

struct Struct_ov002_0215f224_2;
struct Struct_ov002_0215f224_3;
extern "C" struct Struct_ov002_0215f224_3* FindTeleportDestinationByListIndex_020a83b0(struct Struct_ov002_0215f224_2* destinationList, int listIndex);

extern "C" int _s32_div_f(int arg0, int arg1);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" int func_020420e8(const char* arg0, int arg1);

extern int data_ov002_0216d2a8;

#if defined(jpn)
#define RG(u, j) (j)
struct Struct_ov002_02157d40_2;
extern "C" int GetMessageWindow_020421a0();
extern "C" void SetMessageNumber_020465c0(Struct_ov002_02157d40_2*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
#else
#define RG(u, j) (u)
#endif

// USA: BuildTeleportDestinationListWindowText_ov002_0215f224
extern "C" ARM void BuildTeleportDestinationListWindowText_ov002_0215f224(char* menu, char* buffer, int hasFrame) {
    if (buffer == NULL) {
        return;
    }
    if (*(int*)(menu + RG(0x2474, 0x22a4)) == 0) {
        return;
    }

    int cursorIndex = *(short*)(menu + RG(0x1bfc, 0x1ac4)) % 6;

    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    char* windowManager = menu + RG(0x2c8 + 0xc00, 0xe20);
    int pageStartIndex, pageEndIndex;
    GetMenuCursorPageRange_0205c508((struct Struct_ov002_0215f224*)(windowManager + 0x54), &pageStartIndex, &pageEndIndex);

    int title = ((int)((StringList*)((struct Struct_0201099c_3*)(menu + RG(0x20, 8))))->GetString(0x578));
    func_02041fac(buffer, title, 0x10);

    int i;
    for (i = pageStartIndex; i < pageEndIndex; i++) {
        struct Struct_ov002_0215f224_3* destination = FindTeleportDestinationByListIndex_020a83b0((struct Struct_ov002_0215f224_2*)(*(int*)(menu + 0x2000 + RG(0x474, 0x2a4))), (short)i);
        if (destination != NULL) {
            int entryIndex = i % 6;
            AppendMenuEntry_02041b70(buffer, entryIndex, *(const char**)((char*)destination + 4));
            if (i != pageEndIndex - 1) {
                AppendText_02042058(buffer, *(char**)(menu + 0x1000 + RG(0xbdc, 0xaa4)));
            }
        }
    }

#if defined(jpn)
    int var8 = *(int*)(windowManager + 0x58);
    title = *(int*)(windowManager + 0x68);
    if (var8 > 1) {
        int var9 = GetMessageWindow_020421a0();
        SetMessageNumber_020465c0((Struct_ov002_02157d40_2*)var9, 0, title + 1);
        SetMessageNumber_020465c0((Struct_ov002_02157d40_2*)var9, 1, var8);
        SetMessageNumberWidth_020465f0((unsigned char*)var9, 0, 1);
        SetMessageNumberWidth_020465f0((unsigned char*)var9, 1, 1);
        SetMessageNumberAlignment_020465d8((unsigned char*)var9, 0, 1);
        SetMessageNumberAlignment_020465d8((unsigned char*)var9, 1, 0);
        AppendText_02042058(buffer, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu + 8)))->GetString(0x579)));
    }
#else
    int pageCount = *(int*)(windowManager + 0x58);
    if (pageCount > 1) {
        int page = *(int*)(windowManager + 0x68);
        char pageText[4];
        __clear(pageText, 4);
        sprintf(pageText, (const char*)&data_ov002_0216d2a8, page + 1, pageCount);
        int pageTextWidth = func_020420e8(pageText, 0);
        int evenPageTextWidth = pageTextWidth + (pageTextWidth & 1);
        int pageTextX = (0x78 - evenPageTextWidth) >> 1;
        AppendPositionTag_02041a90(buffer, pageTextX, 0x63);
        AppendText_02042058(buffer, pageText);
    }
#endif
}
