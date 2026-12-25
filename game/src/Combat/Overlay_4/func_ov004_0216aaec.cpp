#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov004_0216aaec_2400 = 0x800, Enum_ov004_0216aaec_4 = 9 };
#define func_02046608 func_020474a8
#else
enum { Enum_ov004_0216aaec_2400 = 0x960, Enum_ov004_0216aaec_4 = 4 };
#endif

#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov004_02170138 {
    int fyggFlagIndices_0_[7];
};

struct Struct_ov004_0216aaec {
    char unknown_0_[0x8c];
    unsigned char flags_8c_[0x234];
};

struct Struct_ov004_0216aaec_2 {
    char unknown_0_[4];
    SafeAllocator allocator_4_;
};

struct Struct_ov004_0216aaec_3 {
    char unknown_0_[0x20];
    void* pText_20_;
};

struct StringList_02072a68_2;
struct MessageWindow_020465c0;
struct Struct_02021410;
struct Struct_020213fc;

extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int GetStoryProgress_0201081c(char* gameState);
extern "C" struct Struct_ov004_0216aaec_2* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" struct Struct_ov004_0216aaec_3* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" struct StringList_02072a68_2* GetMenuObjectStringList_ov023_021fa598(void* object);
extern "C" struct MessageWindow_020465c0* GetMessageWindow_020421a0(void);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void ClearMessageParams_02046380(struct MessageWindow_020465c0* window);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
#if defined(jpn)
extern "C" void func_02046608(struct MessageWindow_020465c0* arg0, int arg1, void* arg2, void* arg3);
#else
extern "C" void func_02046608(struct MessageWindow_020465c0* arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
#endif
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char* window, short characterSpacing, unsigned short lineSpacing);
extern "C" void func_02021410(struct Struct_02021410* arg0, int arg1, int arg2);
extern "C" void SetSubScreenFadeInHeld_020213fc(struct Struct_020213fc* subScreenDisplay, int isHeld);

extern struct Struct_ov004_02170138 data_ov004_02170138;

// USA: ShowStorySoFar_ov004_0216aaec
extern "C" ARM int ShowStorySoFar_ov004_0216aaec(void* menu) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov004_0216aaec* flagManager = (struct Struct_ov004_0216aaec*)func_0205ec34();
    struct Struct_ov004_02170138 fyggFlagIndices = data_ov004_02170138;
    unsigned char fyggCount = 0;
    int i;
    for (i = 0; i < 7; i++) {
        if (func_0206dfb0((int)flagManager, flagManager->flags_8c_, fyggFlagIndices.fyggFlagIndices_0_[i])) {
            fyggCount++;
        }
    }
    int storyProgress = GetStoryProgress_0201081c((char*)gameState);

    struct Struct_ov004_0216aaec_2* heap = func_ov011_021845f8(menu, 4);
    if (heap == 0) {
        return 0;
    }
    heap->allocator_4_.GetSizeWithLargestBlockRemoved();
#if defined(jpn)
    void* textBuffer = heap->allocator_4_.Allocate(4);
#endif

    struct Struct_ov004_0216aaec_3* stringListObject = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x192);
    if (stringListObject == 0) {
        return 0;
    }
    if (func_ov023_021f6f10(stringListObject) != 4) {
        return 0;
    }
    struct StringList_02072a68_2* stringList = GetMenuObjectStringList_ov023_021fa598(stringListObject);
    struct MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
#if !defined(jpn)
    void* textBuffer = heap->allocator_4_.Allocate(4);
#endif
    if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0) {
        storyProgress = 1000;
    }
    memset(textBuffer, 0, Enum_ov004_0216aaec_2400);
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0(messageWindow, 0, fyggCount);
#if defined(jpn)
    func_02046608(messageWindow, 0xc, FindStringInList_02072a68(stringList, (short)storyProgress), textBuffer);
#else
    func_02046608(messageWindow, 0xc, FindStringInList_02072a68(stringList, (short)storyProgress), textBuffer, 0xd7, 0, 1);
#endif

    struct Struct_ov004_0216aaec_3* textLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x32);
    if (textLabel != 0) {
        textLabel->pText_20_ = textBuffer;
    }

    struct Struct_ov004_0216aaec_3* window = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xc8);
    if (window != 0 && func_ov023_021f6f10(window) == 6) {
        SetMenuWindowTextSpacing_ov023_021f8960((char*)window, 0, Enum_ov004_0216aaec_4);
    }

    struct Struct_02021410* subScreenDisplay = (struct Struct_02021410*)GetGameResources()->unknown_ptr_36d0;
    func_02021410(subScreenDisplay, 1, 0);
    SetSubScreenFadeInHeld_020213fc((struct Struct_020213fc*)subScreenDisplay, 0);
    return 0;
}
