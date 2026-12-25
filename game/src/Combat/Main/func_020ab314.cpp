#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct Struct_020a94f8_2 { int checksum_0_; char unknown_4_[4]; char formatVersion_8_[12]; };
struct Struct_020ab314_4 {
    int checksum_0_;
    char partyData_4_[0x2ca8];
    char storyData_2cac_[0x344];
    char questState_2ff0_[0xa0];
    char questRecords_3090_[0x330];
    unsigned char fieldItemSpotData_33c0_[0x194];
    char monsterListEntries_3554_[0x4d0];
    char alchemyData_3a24_[0x3b4];
    char records_3dd8_[0xec];
    char questersRestData_3ec4_[0x1b40];
    char messages_5a04_[0x404];
    char treasureMaps_5e08_[0xad8];
    char profile_68e0_[0x7c];
    char zoneEntry_695c_[0x1c];
    char playTimeRecords_6978_[0x2c4];
    char dqvcBlock_6c3c_[0x110];
    char unknown_6d4c_[0x214];
};
struct Struct_020ab314_5 {
    char unknown_0_[0x10];
    Struct_020a94f8_2 header_10_;
    char wifiSaveBlock_24_[0x54];
    char unknown_78_[0xc];
    Struct_020ab314_4 body_84_;
    char unknown_6fe4_[0x101c];
};
struct Struct_020ab314 { char unknown_0_[0x28000]; Struct_020ab314_5 saveImage_28000_; };
struct Struct_020ab314_2 {
    char unknown_0_[RG(0x569c, 0x543c)];
    char profile_569c_[0x7c];
    char unknown_5718_[RG(0x5cc8 - 0x5718, 0x5a68 - 0x54b8)];
    unsigned char errorType_5cc8_;
    char unknown_5cc9_[RG(0x5e6c - 0x5cc9, 0x5c0c - 0x5a69)];
    char dqvcBlock_5e6c_[0x110];
    char unknown_5f7c_[RG(0x6380 - 0x5f7c, 0x6120 - 0x5d1c)];
    char wifiSaveBlock_6380_[0x54];
    char unknown_63d4_[RG(0x71fc - 0x63d4, 0x6fbc - 0x6174)];
    char playTimeRecords_71fc_[0x2c4];
    char unknown_74c0_[0x44];
    char records_7504_[0xec];
    char monsterListEntries_75f0_[0x4d0];
    char alchemyData_7ac0_[0x3b4];
};
struct Struct_020ab314_3 { char unknown_0_[0xa0]; char unknown_a0_[0xd8]; char questRecords_178_[0x330]; };
struct Struct_02011544;
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
extern const char data_020f1bf0[];
extern "C" int ReadSaveMemory_02075910(int, void*, unsigned int, int);
extern "C" int func_020a94f8(Struct_020a94f8_2*, int);
extern "C" int LoadWifiSaveBlock_020ac864(int);
extern "C" void RequestErrorScreen_02011544(Struct_02011544*);
extern "C" int ComputeCRC32_01ff85b8(void*, int);
extern "C" void* func_0205ec34();
extern "C" Struct_020ab314_3* GetQuestManager_02094d6c();
extern "C" void* GetPartyMemberDataByIndex_020108d8(char*, int);
#if defined(jpn)
extern "C" int func_020a95a4(void*, void*);
#else
extern "C" int func_020a95a4(void*, void*, unsigned char*);
#endif
extern "C" int LoadStoryData_020a9a50(void*, void*, int);
extern "C" void func_020a9af8(unsigned char*);
extern "C" void func_020a9b2c(void*);
extern "C" void func_020a9ba4(void*);
extern "C" void RestoreTreasureMaps_020a9c14(void*);
extern "C" void func_020a9d78(void*);
extern "C" void func_020a9e30(void*);

// USA: LoadSaveDataAndImage_020ab314
extern "C" ARM int LoadSaveDataAndImage_020ab314(int* arg0, int arg1, int isQuickSave) {
    GameState* gameState = GameState::GetInstance();
    Struct_020ab314_2* gameStateView = (Struct_020ab314_2*)gameState;
    gameStateView->errorType_5cc8_ = 0;
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    int isLoadSucceeded;
    int bodyOffset;
    Struct_020ab314_5* saveImage;
    isLoadSucceeded = 1;
    if (isQuickSave) bodyOffset = 0x8084;
    else bodyOffset = 0x84;
    saveImage = &((Struct_020ab314*)g_fileScratchSpace)->saveImage_28000_;
    VectorizedMemset(saveImage, 0, 0x8000);
    if (!ReadSaveMemory_02075910(0, saveImage, 0x10, 0)) isLoadSucceeded = 0;
    Struct_020a94f8_2 header;
    if (!func_020a94f8(&header, isQuickSave != 0)) isLoadSucceeded = 0;
    VectorizedInvertedMemcpy(&header, &saveImage->header_10_, 0x14);
    LoadWifiSaveBlock_020ac864(isQuickSave ? 1 : 0);
    VectorizedInvertedMemcpy(gameStateView->wifiSaveBlock_6380_, saveImage->wifiSaveBlock_24_, 0x54);
    if (!ReadSaveMemory_02075910(bodyOffset, &saveImage->body_84_, 0x6f60, 0)) isLoadSucceeded = 0;
    Struct_020ab314_4* body = &saveImage->body_84_;
    if (!strcmp(header.formatVersion_8_, data_020f1bf0) && isLoadSucceeded) {
        if (ComputeCRC32_01ff85b8(body->partyData_4_, 0x6f5c) != body->checksum_0_) {
            gameStateView->errorType_5cc8_ = isQuickSave ? 3 : 2;
            isLoadSucceeded = 0;
        }
    }
    if (!isLoadSucceeded) {
        RequestErrorScreen_02011544((Struct_02011544*)gameState);
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    void* flagManager = func_0205ec34();
    Struct_020ab314_3* questManager = GetQuestManager_02094d6c();
#if defined(jpn)
    func_020a95a4(body->partyData_4_, GetPartyMemberDataByIndex_020108d8((char*)gameState, 0));
#else
    unsigned char isGuestSave = 0;
    func_020a95a4(body->partyData_4_, GetPartyMemberDataByIndex_020108d8((char*)gameState, 0), &isGuestSave);
#endif
    LoadStoryData_020a9a50(body->storyData_2cac_, flagManager, 0);
    memcpy(questManager, body->questState_2ff0_, 0xa0);
    memcpy(GetQuestManager_02094d6c()->questRecords_178_, body->questRecords_3090_, 0x330);
    func_020a9af8(body->fieldItemSpotData_33c0_);
    memcpy(gameStateView->monsterListEntries_75f0_, body->monsterListEntries_3554_, 0x4d0);
    memcpy(gameStateView->alchemyData_7ac0_, body->alchemyData_3a24_, 0x3b4);
    memcpy(gameStateView->records_7504_, body->records_3dd8_, 0xec);
    func_020a9b2c(body->questersRestData_3ec4_);
    func_020a9ba4(body->messages_5a04_);
    RestoreTreasureMaps_020a9c14(body->treasureMaps_5e08_);
    memcpy(((Struct_020ab314_2*)GameState::GetInstance())->profile_569c_, body->profile_68e0_, 0x7c);
    if (isQuickSave) {
        func_020a9d78(body->zoneEntry_695c_);
        func_020a9e30(body->unknown_6d4c_);
    }
    memcpy(((Struct_020ab314_2*)GameState::GetInstance())->playTimeRecords_71fc_, body->playTimeRecords_6978_, 0x2c4);
    memcpy(((Struct_020ab314_2*)GameState::GetInstance())->dqvcBlock_5e6c_, body->dqvcBlock_6c3c_, 0x110);
    BackgroundLoader::RemoveLockGlobal();
    return 1;
}
