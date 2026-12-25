#include <globaldefs.h>
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_02042764(char* arg0, void* arg1, int arg2);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
extern "C" void func_02046608(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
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
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);

// USA: OpenPlayerConnectingWindow_ov017_021afb8c
extern "C" ARM void OpenPlayerConnectingWindow_ov017_021afb8c(char* joinTask, char* joiningPlayerName) {
#if defined(jpn)
 enum {Enum_ov017_021afb8c_636=0x20c, Enum_ov017_021afb8c_635=0x20b};
#else
 enum {Enum_ov017_021afb8c_636=0x27c, Enum_ov017_021afb8c_635=0x27b};
#endif
    if ((unsigned char)joinTask[2] != 0 && (unsigned char)joinTask[9] != 2) {
#if defined(jpn)
        char connectingText[0x64];
        sprintf(connectingText,data_ov017_021d8104,joiningPlayerName);

#else
        void* messageWindow = (void*)GetMessageWindow_020421a0();
        char decodedName[0x30];
        __clear(decodedName, 0x30);
        func_02042764(joiningPlayerName, decodedName, 1);
        SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, decodedName);

        int messageFormat = ((int)GetGameString((eGameString)(0x24)));
        char connectingText[0x64];
        func_02046608(messageWindow, 0xc, messageFormat, connectingText, 0x100, 0, 1);

#endif
        InitChoiceList_0205c790(joinTask + 0x48);
        SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(joinTask + 0x68), 1, 1, 0);
        SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(joinTask + 0xb8), 1, 1, 0);
        SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(joinTask + 0x68), 1);
        SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(joinTask + 0xb8), 1);

        AddChoiceListEntry_0205cb74(joinTask + 0x48, (int)connectingText);

        *(short*)(joinTask + 0xfc) = 0xc;
        *(short*)(joinTask + 0xfe) = 0x40;
#if defined(jpn)
        func_0205dfa8(joinTask + 0x48);
#else
        func_0205cc50(joinTask + 0x48, 0, -4);
#endif

        joinTask[Enum_ov017_021afb8c_636] = 1;
        func_0205c77c((struct Struct_0205c77c*)(joinTask + 0x4c), 1);
        joinTask[Enum_ov017_021afb8c_635] = 1;
        joinTask[Enum_ov017_021afb8c_636] = 1;
        func_0205c77c((struct Struct_0205c77c*)(joinTask + 0x4c), 1);

        short frameWidth = *(short*)(joinTask + 0x100);
        *(short*)(joinTask + 0xfc) = (0x100 - frameWidth) / 2;
        *(short*)(joinTask + 0xfe) = 0x40;

        OpenChoiceList_0205cd28((unsigned char*)(joinTask + 0x48));
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x800000);
    }
}
