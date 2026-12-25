#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_ov025_021dc694_680 = 0x224, Enum_ov025_021dc694_332 = 0x138, Enum_ov025_021dc694_668 = 0x218, Enum_ov025_021dc694_3756 = 0xe28, Enum_ov025_021dc694_22308 = 0x5914 };
#else
enum { Enum_ov025_021dc694_680 = 0x2a8, Enum_ov025_021dc694_332 = 0x14c, Enum_ov025_021dc694_668 = 0x29c, Enum_ov025_021dc694_3756 = 0xeac, Enum_ov025_021dc694_22308 = 0x5724 };
#endif

extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" void ResetBACTResources_ov025_021e88d8(void* bactResources);
extern "C" void func_ov025_021e8a40(char* arg0, int arg1, int arg2);
extern "C" void func_ov025_021e8a4c(char* arg0, int arg1);
extern "C" void StartBACTEntry_ov025_021e8d20(void* bactResources, int entry);
extern "C" void StageBattleAction_ov025_021db8d8(void* battleScene);
extern "C" void* func_ov000_02169a58(char* arg0, int arg1);

struct Struct_02013fb4;
extern "C" ARM void ParseBACTData_ov000_0216d1c4(int allocator, struct Struct_02013fb4* bactData, int bactSize, int* outFirstEntry);

extern int data_ov025_021ef404;
extern char data_ov025_021ef454[];
extern "C" char _ZZ21inline_ov025_021dcf14vE1s[];

struct Struct_ov025_021dc694 {
    char unknown_0_[4];
    unsigned int id_4_0_ : 12;
    char unknown_6_[0x18 - 0x8];
    unsigned int : 5;
    unsigned int effect_16_5_ : 7;
};

// USA: StartLoadedBACTEntry_ov025_021dc694
extern "C" ARM void StartLoadedBACTEntry_ov025_021dc694(void* battleScene) {
    char* sceneBytes = (char*)battleScene;
    void* action = GetCurrentBattleAction_ov000_02160f20(sceneBytes);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();

    if (backgroundLoader->GetTaskStatus(data_ov025_021ef404) == 0) {
        return;
    }

    void* archiveFile = 0;
    unsigned int archiveSize = 0;
    backgroundLoader->GetLoadedFileByID(data_ov025_021ef404, &archiveFile, &archiveSize);

    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    struct Struct_ov025_021dc694* actionData = (struct Struct_ov025_021dc694*)FindActionData_02079e2c((char*)actionTables, *(short*)action);

    if (archiveFile != 0 && archiveSize != 0 && actionData != 0) {
        char fileName[0x50];
        sprintf(fileName, data_ov025_021ef454, actionData->id_4_0_);

        const void* scriptData = 0;
        unsigned int scriptSize = 0;
        if (GetFileInNarc(archiveFile, fileName, &scriptData, &scriptSize, 0)) {
            int bactEntry = 0;
            ParseBACTData_ov000_0216d1c4((int)(sceneBytes + 0x30), (struct Struct_02013fb4*)scriptData, scriptSize, &bactEntry);
            if (bactEntry != 0) {
                ResetBACTResources_ov025_021e88d8(sceneBytes + Enum_ov025_021dc694_680);
                func_ov025_021e8a40(sceneBytes + Enum_ov025_021dc694_680, (int)(sceneBytes + 0x30), (int)(sceneBytes + Enum_ov025_021dc694_332));
                func_ov025_021e8a4c(sceneBytes + Enum_ov025_021dc694_680, *(int*)(sceneBytes + Enum_ov025_021dc694_668));
                StartBACTEntry_ov025_021e8d20(sceneBytes + Enum_ov025_021dc694_680, bactEntry);
                StageBattleAction_ov025_021db8d8(sceneBytes);
            }
        }
    }

    int step = *(int*)(sceneBytes + Enum_ov025_021dc694_3756);
    if (step != 3 && step != 2 && step != 6) {
        int effect = actionData->effect_16_5_;
        int entryId = actionData->id_4_0_;
        if (effect == 0xc) {
            entryId = 0x158;
        }
        char* firstBACTEntry = *(char**)(sceneBytes + Enum_ov025_021dc694_22308);
        int fallbackEntry = (int)func_ov000_02169a58(firstBACTEntry, entryId);
        if (fallbackEntry != 0) {
            ResetBACTResources_ov025_021e88d8(sceneBytes + Enum_ov025_021dc694_680);
            func_ov025_021e8a40(sceneBytes + Enum_ov025_021dc694_680, (int)(sceneBytes + 0x30), (int)(sceneBytes + Enum_ov025_021dc694_332));
            func_ov025_021e8a4c(sceneBytes + Enum_ov025_021dc694_680, *(int*)(sceneBytes + Enum_ov025_021dc694_668));
            StartBACTEntry_ov025_021e8d20(sceneBytes + Enum_ov025_021dc694_680, fallbackEntry);
            StageBattleAction_ov025_021db8d8(sceneBytes);
        } else {
            *(int*)(sceneBytes + Enum_ov025_021dc694_3756) = 5;
            *(int*)(_ZZ21inline_ov025_021dcf14vE1s + 0x10) = 0;
            *(int*)(_ZZ21inline_ov025_021dcf14vE1s + 8) = 0;
        }
    }

    backgroundLoader->RemoveTask(data_ov025_021ef404);
    data_ov025_021ef404 = -1;
}
