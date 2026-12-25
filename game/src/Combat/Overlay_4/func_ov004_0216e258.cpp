#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" int CopySaveOverOtherCopy_020ab7a8(void* progress, int isSecondCopySource);
extern "C" void SetGameMode_0200fb94(char* gameState, unsigned char mode);
extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void* FindMenuWindowById_ov004_0216ae9c(void* menu, int id);
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char* window, short characterSpacing, unsigned short lineSpacing);

struct Struct_ov004_02171034_3 {
#if defined(jpn)
#else
    unsigned char unknown_0_[2];
#endif
    unsigned char isReturningToTitle_2_;
#if defined(jpn)
    unsigned char unknown_1_[4];
#else
#endif
    unsigned char titleState_3_;
#if defined(jpn)
    unsigned char unknown_6_[6];
#else
    unsigned char unknown_4_[0xc];
#endif
    unsigned char* pSaveProgress_10_;
};
extern struct Struct_ov004_02171034_3 data_ov004_02171034;

// USA: BackUpAdventureLog_ov004_0216e258
extern "C" ARM int BackUpAdventureLog_ov004_0216e258(void* menu) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    int backupResult = CopySaveOverOtherCopy_020ab7a8((void*)data_ov004_02171034.pSaveProgress_10_, 0);
    int isRunning = 1;
    if (backupResult == 5) {
        SetGameMode_0200fb94((char*)gameState, 5);
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x80);
        data_ov004_02171034.isReturningToTitle_2_ = 0;
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x3e7);
        isRunning = 0;
    } else if (backupResult == 1) {
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x80);
        void* window = FindMenuWindowById_ov004_0216ae9c(menu, 0xd4);
        SetMenuWindowTextSpacing_ov023_021f8960((char*)window, 0, 7);
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x1f4);
        isRunning = 0;
    } else if (backupResult == 2) {
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x80);
        void* window = FindMenuWindowById_ov004_0216ae9c(menu, 0xd4);
        SetMenuWindowTextSpacing_ov023_021f8960((char*)window, 0, 7);
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x1f5);
        isRunning = 0;
    } else if (backupResult == 3) {
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        data_ov004_02171034.titleState_3_ = 4;
        data_ov004_02171034.pSaveProgress_10_[1] = 0;
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x80);
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x190);
        isRunning = 0;
    }
    BackgroundLoader::RemoveLockGlobal();
    return isRunning;
}
