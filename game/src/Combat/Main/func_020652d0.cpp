#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020652d0_564 = 0x1c4, Enum_020652d0_563 = 0x1c3 };
#else
enum { Enum_020652d0_564 = 0x234, Enum_020652d0_563 = 0x233 };
#endif

extern "C" void InitChoiceList_0205c790(char* choiceList);

struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);

struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);

extern "C" void AddChoiceListEntry_0205cb74(char* choiceList, int text);

#if defined(jpn)
extern "C" void func_0205dfa8(void* arg0);
extern "C" void func_0206cfd4(char*);
#else
extern "C" void func_0205cc50(void* arg0, int arg1, int arg2);
#endif

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void func_0206b7b0(char* arg0);

struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);

extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);

struct Struct_0205c77c;
extern "C" void func_0205c77c(struct Struct_0205c77c* arg0, int arg1);

extern "C" void OpenChoiceList_0205cd28(unsigned char* choiceList);

// JPN: func_020665bc
// USA: OpenMessageWindowChoiceList_020652d0
#if defined(jpn)
extern "C" ARM void func_020665bc(char* choiceList, int defaultCursorIndex, const char* firstEntryText, const char* secondEntryText) {
#else
extern "C" ARM void OpenMessageWindowChoiceList_020652d0(char* choiceList, int defaultCursorIndex, int firstEntryText, int secondEntryText) {
#endif
    InitChoiceList_0205c790(choiceList);

    choiceList[0xb1] = 1;
    choiceList[0xb0] = 1;
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(choiceList + 0x20), 1, 2, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(choiceList + 0x70), 1, 2, 0);

    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(choiceList + 0x20), 2);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(choiceList + 0x70), 2);

#if defined(jpn)
    AddChoiceListEntry_0205cb74(choiceList, (int)firstEntryText);
    AddChoiceListEntry_0205cb74(choiceList, (int)secondEntryText);
#else
    AddChoiceListEntry_0205cb74(choiceList, firstEntryText);
    AddChoiceListEntry_0205cb74(choiceList, secondEntryText);
#endif

    *(short*)(choiceList + 0xb4) = 0;
    *(short*)(choiceList + 0xb6) = 0;

#if defined(jpn)
    func_0205dfa8(choiceList);
    func_0206cfd4((char*)GetMessageWindow_020421a0());
    func_0205dfa8(choiceList);
#else
    func_0205cc50(choiceList, 1, -4);
    func_0206b7b0((char*)GetMessageWindow_020421a0());
    func_0205cc50(choiceList, 1, -4);
#endif

    SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(choiceList + 0x20), defaultCursorIndex);
    SetMenuCursorIndex_0205bb04(choiceList + 0x70, defaultCursorIndex);

    choiceList[Enum_020652d0_564] = 1;
    func_0205c77c((struct Struct_0205c77c*)(choiceList + 0x4), 1);

    choiceList[Enum_020652d0_563] = 1;
    choiceList[Enum_020652d0_564] = 1;
    func_0205c77c((struct Struct_0205c77c*)(choiceList + 0x4), 1);

    OpenChoiceList_0205cd28((unsigned char*)choiceList);

    int isMainScreenOnTop = (*(volatile unsigned short*)0x4000304 & 0x8000) >> 15;
    if (isMainScreenOnTop == 1) {
        choiceList[0xb0] = 0;
    }
}
