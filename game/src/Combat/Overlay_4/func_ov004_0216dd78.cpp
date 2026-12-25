#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/MessageSystem.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" unsigned short func_ov023_021f6f10(void*);
extern "C" void* GetMenuObjectStringList_ov023_021fa598(void*);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* func_020d6c00(void);
extern "C" int CopySaveOverOtherCopy_020ab7a8(void* progress, int isSecondCopySource);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" void SetTitleIdleTimeoutEnabled_02012028(void* gameState, unsigned char isEnabled);

struct Struct_ov004_02171034_3 {
    #if defined(jpn)
    unsigned char unknown_0_[0xc];
#else
    unsigned char unknown1_0_[0x10];
#endif
    unsigned char* pSaveProgress_10_;
};
extern struct Struct_ov004_02171034_3 data_ov004_02171034;

// USA: RecoverAdventureLog_ov004_0216dd78
extern "C" ARM int RecoverAdventureLog_ov004_0216dd78(void* menu) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, 0x192);
    if (!stringListObject) return 0;
    if (func_ov023_021f6f10(stringListObject) != 4) return 0;

    void* stringList = GetMenuObjectStringList_ov023_021fa598(stringListObject);
    void* gameState = GameState::GetInstance();
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    struct GlobalFlags_02038598_4* globalFlags = (struct GlobalFlags_02038598_4*)func_020d6c00();
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    int isRunning = 1;
    void* busyIndicator = FindMenuObjectById_ov023_021f6880(objectList, 2);
    if (!busyIndicator) return 0;
    if (func_ov023_021f6f10(busyIndicator) != 0xb) return 0;

    *(unsigned char*)((char*)busyIndicator + 0xc) &= ~8;
    messageWindow->hasNextPageMarker_19ca_ = 0;
    messageWindow->isNextPageMarkerVisible_19af_ = 0;

    int recoveryResult = CopySaveOverOtherCopy_020ab7a8((void*)data_ov004_02171034.pSaveProgress_10_, isRunning);
    if (recoveryResult == 5) {
        ClearGlobalFlags_020466f4(globalFlags, 0x80);
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x194);
        isRunning = 0;
    } else if (recoveryResult == 1) {
        ClearGlobalFlags_020466f4(globalFlags, 0x80);
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        void* accessErrorText = FindStringInList_02072a68((struct StringList_02072a68_2*)stringList, 0x5dc);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, (const char*)accessErrorText, 0);
#else
        StartMessage_0204500c(messageWindow, (const char*)accessErrorText, 0, 0xe3);
#endif
        SetTitleIdleTimeoutEnabled_02012028(gameState, 0);
        isRunning = 0;
    } else if (recoveryResult == 2) {
        ClearGlobalFlags_020466f4(globalFlags, 0x80);
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        void* accessErrorText = FindStringInList_02072a68((struct StringList_02072a68_2*)stringList, 0x5dd);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, (const char*)accessErrorText, 0);
#else
        StartMessage_0204500c(messageWindow, (const char*)accessErrorText, 0, 0xe3);
#endif
        SetTitleIdleTimeoutEnabled_02012028(gameState, 0);
        isRunning = 0;
    } else if (recoveryResult == 3) {
        ClearGlobalFlags_020466f4(globalFlags, 0x80);
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x195);
        isRunning = 0;
    }

    if (isRunning == 0) {
        *(unsigned char*)((char*)busyIndicator + 0xc) |= 8;
    }
    BackgroundLoader::RemoveLockGlobal();
    return isRunning;
}
