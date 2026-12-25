#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);

struct MenuObjectList_021f6bb8 { int unknown_0_; int loadTaskId_4_; };
extern "C" int GetMenuLoadTaskId_ov023_021f6bb8(struct MenuObjectList_021f6bb8* objectList);
extern "C" void SetMenuLoadTaskId_ov023_021f6bb0(void* objectList, int taskId);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);

extern "C" void* __clear(void* arg0, int arg1);

extern char gDataPathPrefix_ov023_021feb30[];

struct Struct_ov023_021fa370 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov023_021fa370_2 {
    char unknown_0_[0x10];
    char* pFileName_10_;
    char unknown_14_[0x28 - 0x14];
#if defined(jpn)

#else
    char* pArchiveFileName_28_;
#endif

    char unknown_2c_[0x2c - 0x2c];
    unsigned char genderMode_2c_;
};

struct Struct_ov023_021fa370_3 {
    char unknown_0_[0x1c];
    int state_1c_;
};

struct Struct_ov023_021fa370_4 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif

    struct Struct_ov023_021fa370* pPartyMemberData_150_;
};

// USA: QueueStringListMenuObjectLoad_ov023_021fa370
extern "C" ARM int QueueStringListMenuObjectLoad_ov023_021fa370(struct Struct_ov023_021fa370_2* object, void* menu) {
    void* objectList;
    int loadTaskId;
    int loaderAddress;
    int gender;
    char fileName[0x20];
    char path[0x40];

    objectList = GetMenuObjectList_ov011_021849c8(menu);
    loadTaskId = GetMenuLoadTaskId_ov023_021f6bb8((struct MenuObjectList_021f6bb8*)objectList);
    if (loadTaskId >= 0) goto earlyOut;

    loaderAddress = (int)BackgroundLoader::GetInstance();
    gender = 0;
    if (object->genderMode_2c_ == 1) {
        GameState* gameState = GameState::GetInstance();
        int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
        struct Struct_ov023_021fa370_4* protagonist = (struct Struct_ov023_021fa370_4*)gameState->GetPartyMemberByIndex(protagonistIndex);
        if (protagonist != 0) {
            gender = protagonist->pPartyMemberData_150_->gender_49c_0_;
        }
    } else if (object->genderMode_2c_ == 2) {
    } else if (object->genderMode_2c_ == 3) {
        gender = 1;
    }

#if defined(jpn)
    sprintf(fileName, object->pFileName_10_, gender);

#else
    if (object->pArchiveFileName_28_ != 0) {
        sprintf(fileName, object->pArchiveFileName_28_, gender);
    } else {
        sprintf(fileName, object->pFileName_10_, gender);
    }

#endif
    __clear(path, 0x40);
    if (strncmp(path, gDataPathPrefix_ov023_021feb30, 5) != 0) {
        strcpy(path, gDataPathPrefix_ov023_021feb30);
    }
    strcat(path, fileName);

    {
        int queuedTaskId;
#if defined(jpn)
        queuedTaskId = ((BackgroundLoader*)(loaderAddress))->QueueLoadFile(path, (SafeAllocator*)0);

#else
        if (object->pArchiveFileName_28_ != 0) {
            memset(fileName, 0, 0x20);
            sprintf(fileName, object->pFileName_10_, gender);
            queuedTaskId = ((BackgroundLoader*)(loaderAddress))->QueueLoadFileInGP2((const char*)((int)path), (const char*)((int)fileName), (SafeAllocator*)(0));
        } else {
            queuedTaskId = ((BackgroundLoader*)(loaderAddress))->QueueLoadFile((const char*)((int)path), (SafeAllocator*)(0));
        }

#endif
        SetMenuLoadTaskId_ov023_021f6bb0(objectList, queuedTaskId);
    }
    return 1;

earlyOut:
    return ((struct Struct_ov023_021fa370_3*)object)->state_1c_;
}
