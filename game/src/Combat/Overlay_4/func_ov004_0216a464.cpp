#include <globaldefs.h>
#if defined(jpn)
enum{Enum_ov004_0216a464_400=0x10,Enum_ov004_0216a464_2456=0x868};
#else
enum{Enum_ov004_0216a464_400=0x190,Enum_ov004_0216a464_2456=0x998};
#endif
#if defined(jpn)
#define func_ov023_021f6524 func_ov004_02168f08
#define func_ov023_021f65d4 func_ov004_02168eac
#endif

#include "std_library_functions.h"
#include "Resource/GameResources.h"

extern "C" void* func_ov023_021f6524(void* arg0, int arg1);
struct StringList_02072a68_2;
extern "C" StringList_02072a68_2* FindMenuStringList_ov004_02168b08(void* menu, int id);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(char* grid);
extern "C" void func_ov004_0216950c(void* arg0);
extern "C" void RefreshPalsList_ov004_0216920c(void* menu);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void func_02042764(void* arg0, void* arg1, int arg2);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, void*, int);
#else
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2, int arg3);
#endif
extern "C" void func_ov023_021f65d4(void* arg0, int arg1, int arg2);
struct Menu_ov004_02158dcc;
extern "C" void SetActiveMenuGrid_ov011_021849e0(struct Menu_ov004_02158dcc* menu, unsigned short gridId);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

struct StringList_02072a68_2 { struct StringListEntry_02072a68* unknown_0_; short capacity_4_; };
extern void* gPalsMenu_ov004_02171030;

struct Struct_ov004_0216a464 {
    unsigned char unknown_0_[6];
    char unknown_6_[11];
    unsigned char unknown_11_;
    unsigned short unknown_12_0_ : 14;
    unsigned short isInUse_13_6_ : 1;
    unsigned short unknown_13_7_ : 1;
    unsigned char unknown_14_[0x18];
};
struct Struct_ov004_0216a464_2 {
    unsigned char palCount_0_;
    unsigned char unknown_1_[3];
    Struct_ov004_0216a464 palRecords_4_[16];
};

// USA: ReplaceSelectedPal_ov004_0216a464
extern "C" ARM int ReplaceSelectedPal_ov004_0216a464(void* menu) {
    if (!*(void**)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_0216a464_400)) return 0;

    void* gridOrTask = func_ov023_021f6524(menu, 0x64);
    StringList_02072a68_2* stringList = FindMenuStringList_ov004_02168b08(menu, 3);
    int messageWindow = GetMessageWindow_020421a0();
    GetMenuGridCursorIndex_ov023_021f9bc8((char*)gridOrTask);
    func_ov004_0216950c(menu);

    GameResources* gameResources = GetGameResources();
    gridOrTask = gameResources->unknown_ptr_array_3afc[34];
    Struct_ov004_0216a464_2* palsList = *(Struct_ov004_0216a464_2**)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_0216a464_400);

    Struct_ov004_0216a464* palRecord = palsList->palRecords_4_;
    int i;
    for (i = 0; i < 16; palRecord++, i++) {
        if (!palRecord->isInUse_13_6_) {
            memcpy(palRecord, (char*)gridOrTask + 0x28, sizeof(*palRecord));
            Struct_ov004_0216a464_2* currentPalsList = *(Struct_ov004_0216a464_2**)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_0216a464_400);
            ++currentPalsList->palCount_0_;
            break;
        }
    }

    RefreshPalsList_ov004_0216920c(menu);

#if !defined(jpn)
    char nameText[0x30];
    __clear(nameText, 0x30);
#endif

    void* messageText = FindStringInList_02072a68(stringList, 0xd);
    ClearMessageParams_02046380((void*)messageWindow);
#if defined(jpn)
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, (char*)gridOrTask+0x2e);
    StartMessage_0204500c((void*)messageWindow, messageText, 0);
#else
    func_02042764((char*)gridOrTask + 0x2e, nameText, 1);
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, nameText);
    StartMessage_0204500c((void*)messageWindow, messageText, 0, 0xe3);
#endif
    *(int*)((char*)messageWindow + Enum_ov004_0216a464_2456) = 1;

    func_ov023_021f65d4(menu, 0x1e, 8);
    func_ov023_021f65d4(menu, 0x1f, 8);
    func_ov023_021f65d4(menu, 2, 8);
    SetActiveMenuGrid_ov011_021849e0((struct Menu_ov004_02158dcc*)menu, 0x66);
    QueueMenuScriptEntry_ov011_021848a0(menu, 0x68);
    return 0;
}
