#include <globaldefs.h>
#include "Resource/GameStrings.h"

struct Struct_0214e34c;
extern "C" struct Struct_0214e34c* GetTimedMessageQueue_020d7a50();
struct TimedMessageQueue_020d7aa0_2;
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void InitChoiceList_0205c790(char* choiceList);

struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);
extern "C" void AddChoiceListEntry_0205cb74(char* choiceList, int text);
extern "C" void func_0205cc50(void* arg0, int arg1, int arg2);
#if defined(jpn)
extern "C" void func_0205dfa8(void*);
extern "C" int sprintf(char*,const char*,...);
extern char data_ov017_021d7f74[];
extern char data_ov017_021d8104[];
#endif
struct Struct_0205c77c;
extern "C" void func_0205c77c(struct Struct_0205c77c* arg0, int arg1);
extern "C" void OpenChoiceList_0205cd28(unsigned char* choiceList);

// USA: OpenCommunicationErrorWindow_ov017_021adb50
extern "C" ARM void OpenCommunicationErrorWindow_ov017_021adb50(char* task) {
#if defined(jpn)
 enum {Enum_ov017_021adb50_632=0x208, Enum_ov017_021adb50_631=0x207};
#else
 enum {Enum_ov017_021adb50_632=0x278, Enum_ov017_021adb50_631=0x277};
#endif
    ClearTimedMessageQueue_020d7aa0((struct TimedMessageQueue_020d7aa0_2*)GetTimedMessageQueue_020d7a50());
    ResetMessageWindow_02043204((char*)GetMessageWindow_020421a0());
    InitChoiceList_0205c790(task + 0x44);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(task + 0x64), 1, 1, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(task + 0xb4), 1, 1, 0);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(task + 0x64), 1);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(task + 0xb4), 1);
#if defined(jpn)
    int errorMessage = (int)data_ov017_021d7f74;
#else
    int errorMessage = ((int)GetGameString((eGameString)(0x1f)));
#endif

    AddChoiceListEntry_0205cb74(task + 0x44, errorMessage);
    *(short*)(task + 0xf8) = 8;
    *(short*)(task + 0xfa) = 0x40;
#if defined(jpn)
    func_0205dfa8(task + 0x44);
#else
    func_0205cc50(task + 0x44, 0, -4);
#endif

    task[Enum_ov017_021adb50_632] = 1;
    func_0205c77c((struct Struct_0205c77c*)(task + 0x48), 1);
    task[Enum_ov017_021adb50_631] = 1;
    task[Enum_ov017_021adb50_632] = 1;
    func_0205c77c((struct Struct_0205c77c*)(task + 0x48), 1);
#if defined(jpn)

#else
    short frameWidth = *(short*)(task + 0xfc);
    *(short*)(task + 0xf8) = (0x100 - frameWidth) / 2;
    *(short*)(task + 0xfa) = 0x40;

#endif
    OpenChoiceList_0205cd28((unsigned char*)(task + 0x44));
}
