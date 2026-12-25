#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/LightingManager.h"
#include "std_library_functions.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



struct Struct_020a94f8_2 {
    int checksum_0_;
    unsigned char unknown_4_;
    unsigned char unknown_5_;
    unsigned char unknown_6_[2];
    char formatVersion_8_[8];
    float dayTimer_10_;
};

struct Struct_02087574_2 {
    unsigned char unknown_0_[0x14];
};

struct Struct_020a9eb8_12 {
    unsigned short hasRecords_0_;
    short recordCount_2_;
    Struct_02087574_2 records_4_[3];
};

struct Struct_020aaf84_7 {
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
    Struct_020a9eb8_12 unknown_6d4c_;
};

struct Struct_020aaf84 {
    char unknown_0_[0x28000];
    Struct_020aaf84_7 body_28000_;
};

struct Struct_020aaf84_2 {
    char unknown_0_[0x569c];
    char profile_569c_[0x7c];
    char unknown_5718_[0x5cc8 - 0x5718];
    unsigned char errorType_5cc8_;
    char unknown_5cc9_[0x5e6c - 0x5cc9];
    char dqvcBlock_5e6c_[0x110];
    char unknown_5f7c_[0x71fc - 0x5f7c];
    char playTimeRecords_71fc_[0x2c4];
    char unknown_74c0_[0x44];
    char records_7504_[0xec];
    char monsterListEntries_75f0_[0x4d0];
    char alchemyData_7ac0_[0x3b4];
};

struct Struct_020aaf84_3 {
    char unknown_0_[0xf2c];
    Struct_02087574_2 guestRecords_f2c_[3];
};

struct Struct_020aaf84_4 {
    char unknown_0_[0x8c];
    unsigned char flags_8c_[1];
};

struct Struct_020aaf84_5 { char unknown_0_[0xa0]; char unknown_a0_[0xd8]; char questRecords_178_[0x330]; };
struct Struct_02011544;
struct GlobalFlags_02038598_4;

extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
extern const char data_020f1bf0[];
extern "C" int ReadSaveMemory_02075910(int, void*, unsigned int, int);
extern "C" int ComputeCRC32_01ff85b8(void*, int);
extern "C" Struct_020aaf84_4* func_0205ec34();
#if defined(jpn)
extern "C" int func_020a95a4(void*, void*);
#else
extern "C" int func_020a95a4(void*, void*, unsigned char*);
#endif
extern "C" int LoadStoryData_020a9a50(void*, void*, int);
extern "C" void func_020a9b2c(void*);
extern "C" void RestoreTreasureMaps_020a9c14(void*);
extern "C" void func_020a9e30(void*);
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" int func_020a94f8(Struct_020a94f8_2*, int);
extern "C" void* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" void RequestErrorScreen_02011544(Struct_02011544*);
extern "C" Struct_020aaf84_5* GetQuestManager_02094d6c();
extern "C" void* GetPartyMemberDataByIndex_020108d8(char*, int);
extern "C" void func_020a9af8(unsigned char*);
extern "C" void func_020a9ba4(void*);
extern "C" void func_020a9d78(void*);
extern "C" void* GetParty_02010828(GameState*);
extern "C" void func_020865ec(char*);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);

// USA: LoadSaveData_020aaf84
#if defined(jpn)
struct Struct_020aaf84_6 {
    char unknown_0_[0x543c];
    char unknown_543c_[0x7c];
    char unknown_54b8_[0x5a68 - 0x54b8];
    unsigned char unknown_5a68_;
    char unknown_5a69_[0x5c0c - 0x5a69];
    char unknown_5c0c_[0x110];
    char unknown_5d1c_[0x6fbc - 0x5d1c];
    char unknown_6fbc_[0x2c4];
    char unknown_7280_[0x44];
    char unknown_72c4_[0xec];
    char unknown_73b0_[0x4d0];
    char unknown_7880_[0x3b4];
};

extern "C" ARM int LoadSaveData_020aaf84(int* arg0, int arg1, int isQuickSave, int isCheckOnly) {
    GameState* gameState;
    Struct_020a94f8_2 header;
    int isLoadSucceeded;
    Struct_020aaf84_6* gameStateView;
    Struct_020aaf84_4* flagManager;
    LightingManager* lightingManager;
    Struct_020aaf84_5* questManager;
    int bodyOffset;
    int recordIndex;
    int i;
    Struct_020aaf84_3* party;
    Struct_020a9eb8_12* guestRecords;
    Struct_020aaf84_7* body;
    gameState = GameState::GetInstance();
    gameStateView = (Struct_020aaf84_6*)gameState;
    gameStateView->unknown_5a68_ = 0;
    isLoadSucceeded = 1;
    if (!func_020a94f8(&header, isQuickSave != 0)) isLoadSucceeded = 0;
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    if (isQuickSave) bodyOffset = 0x8084;
    else bodyOffset = 0x84;
    body = &((Struct_020aaf84*)g_fileScratchSpace)->body_28000_;
    if (!ReadSaveMemory_02075910(bodyOffset, body, 0x6f60, 0)) isLoadSucceeded = 0;
    if (!strcmp(header.formatVersion_8_, data_020f1bf0) && isLoadSucceeded) {
        if (ComputeCRC32_01ff85b8(body->partyData_4_, 0x6f5c) != body->checksum_0_) {
            gameStateView->unknown_5a68_ = isQuickSave ? 3 : 2;
            isLoadSucceeded = 0;
        }
    }
    if (isCheckOnly) {
        BackgroundLoader::RemoveLockGlobal();
        return isLoadSucceeded;
    }
    if (!isLoadSucceeded) {
        RequestErrorScreen_02011544((Struct_02011544*)gameState);
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    flagManager = func_0205ec34();
    questManager = GetQuestManager_02094d6c();
    func_020a95a4(body->partyData_4_, GetPartyMemberDataByIndex_020108d8((char*)gameState, 0));
    LoadStoryData_020a9a50(body->storyData_2cac_, flagManager, 0);
    memcpy(questManager, body->questState_2ff0_, 0xa0);
    memcpy(GetQuestManager_02094d6c()->questRecords_178_, body->questRecords_3090_, 0x330);
    func_020a9af8(body->fieldItemSpotData_33c0_);
    memcpy(gameStateView->unknown_73b0_, body->monsterListEntries_3554_, 0x4d0);
    memcpy(gameStateView->unknown_7880_, body->alchemyData_3a24_, 0x3b4);
    memcpy(gameStateView->unknown_72c4_, body->records_3dd8_, 0xec);
    func_020a9b2c(body->questersRestData_3ec4_);
    func_020a9ba4(body->messages_5a04_);
    RestoreTreasureMaps_020a9c14(body->treasureMaps_5e08_);
    memcpy(((Struct_020aaf84_6*)GameState::GetInstance())->unknown_543c_, body->profile_68e0_, 0x7c);
    if (isQuickSave) {
        func_020a9d78(body->zoneEntry_695c_);
        func_020a9e30(&body->unknown_6d4c_);
    } else {
        guestRecords = &body->unknown_6d4c_;
        party = (Struct_020aaf84_3*)GetParty_02010828(GameState::GetInstance());
        for (i = 0; i < 3; i++) {
            func_020865ec((char*)&party->guestRecords_f2c_[i]);
        }
        if (guestRecords->hasRecords_0_ && guestRecords->recordCount_2_) {
            for (recordIndex = 0; recordIndex < guestRecords->recordCount_2_; recordIndex++) {
                memcpy(&party->guestRecords_f2c_[recordIndex], &guestRecords->records_4_[recordIndex], sizeof(Struct_02087574_2));
            }
        }
    }
    memcpy(((Struct_020aaf84_6*)GameState::GetInstance())->unknown_6fbc_, body->playTimeRecords_6978_, 0x2c4);
    memcpy(((Struct_020aaf84_6*)GameState::GetInstance())->unknown_5c0c_, body->dqvcBlock_6c3c_, 0x110);
    lightingManager = LightingManager::GetInstance();
    gameState->SetDayTimer(header.dayTimer_10_);
    lightingManager->dayNightTimer_ = header.dayTimer_10_;
    lightingManager->timeOfDayIndex_ = gameState->GetTimeOfDay();
    lightingManager->SetZone(GetZone3D_02012fe4());
    lightingManager->RecomputeAdvancedLighting();
    SetFlag_0206df6c(flagManager, flagManager->flags_8c_, 3, 0);
    BackgroundLoader::RemoveLockGlobal();
    return 1;
}
#else
extern "C" ARM int LoadSaveData_020aaf84(int* arg0, int arg1, int isQuickSave, int isCheckOnly) {
    GameState* gameState;
    Struct_020a94f8_2 header;
    int isLoadSucceeded;
    Struct_020aaf84_2* gameStateView;
    unsigned int* globalFlags;
    unsigned char isGuestSave;
    LightingManager* lightingManager;
    Struct_020aaf84_5* questManager;
    int bodyOffset;
    int recordIndex;
    int i;
    Struct_020aaf84_3* party;
    Struct_020a9eb8_12* guestRecords;
    Struct_020aaf84_4* flagManager;
    Struct_020aaf84_7* body;
    gameState = GameState::GetInstance();
    gameStateView = (Struct_020aaf84_2*)gameState;
    gameStateView->errorType_5cc8_ = 0;
    isLoadSucceeded = 1;
    if (!func_020a94f8(&header, isQuickSave != 0)) isLoadSucceeded = 0;
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    globalFlags = (unsigned int*)func_020d6c00();
    SetGlobalFlags_020466e4(globalFlags, 0x2000000);
    if (isQuickSave) bodyOffset = 0x8084;
    else bodyOffset = 0x84;
    body = &((Struct_020aaf84*)g_fileScratchSpace)->body_28000_;
    if (!ReadSaveMemory_02075910(bodyOffset, body, 0x6f60, 0)) isLoadSucceeded = 0;
    if (!strcmp(header.formatVersion_8_, data_020f1bf0) && isLoadSucceeded) {
        if (ComputeCRC32_01ff85b8(body->partyData_4_, 0x6f5c) != body->checksum_0_) {
            gameStateView->errorType_5cc8_ = isQuickSave ? 3 : 2;
            isLoadSucceeded = 0;
        }
    }
    if (isCheckOnly) {
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x2000000);
        BackgroundLoader::RemoveLockGlobal();
        return isLoadSucceeded;
    }
    if (!isLoadSucceeded) {
        RequestErrorScreen_02011544((Struct_02011544*)gameState);
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x2000000);
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    flagManager = func_0205ec34();
    questManager = GetQuestManager_02094d6c();
    isGuestSave = 0;
    func_020a95a4(body->partyData_4_, GetPartyMemberDataByIndex_020108d8((char*)gameState, 0), &isGuestSave);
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
    memcpy(((Struct_020aaf84_2*)GameState::GetInstance())->profile_569c_, body->profile_68e0_, 0x7c);
    if (isQuickSave) {
        func_020a9d78(body->zoneEntry_695c_);
        func_020a9e30(&body->unknown_6d4c_);
    } else if (isGuestSave) {
        guestRecords = &body->unknown_6d4c_;
        party = (Struct_020aaf84_3*)GetParty_02010828(GameState::GetInstance());
        for (i = 0; i < 3; i++) {
            func_020865ec((char*)&party->guestRecords_f2c_[i]);
        }
        if (guestRecords->hasRecords_0_ && guestRecords->recordCount_2_) {
            for (recordIndex = 0; recordIndex < guestRecords->recordCount_2_; recordIndex++) {
                memcpy(&party->guestRecords_f2c_[recordIndex], &guestRecords->records_4_[recordIndex], sizeof(Struct_02087574_2));
            }
        }
    }
    memcpy(((Struct_020aaf84_2*)GameState::GetInstance())->playTimeRecords_71fc_, body->playTimeRecords_6978_, 0x2c4);
    memcpy(((Struct_020aaf84_2*)GameState::GetInstance())->dqvcBlock_5e6c_, body->dqvcBlock_6c3c_, 0x110);
    lightingManager = LightingManager::GetInstance();
    gameState->SetDayTimer(header.dayTimer_10_);
    lightingManager->dayNightTimer_ = header.dayTimer_10_;
    lightingManager->timeOfDayIndex_ = gameState->GetTimeOfDay();
    lightingManager->SetZone(GetZone3D_02012fe4());
    lightingManager->RecomputeAdvancedLighting();
    SetFlag_0206df6c(flagManager, flagManager->flags_8c_, 3, 0);
    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x2000000);
    BackgroundLoader::RemoveLockGlobal();
    return 1;
}
#endif
