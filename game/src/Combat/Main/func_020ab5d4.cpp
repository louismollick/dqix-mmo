#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



extern "C" int LoadSaveData_020aaf84(void* arg0, int arg1, int isQuickSave, int isCheckOnly);
extern "C" void func_020a93e0(char* arg0);
extern "C" void* func_0205ec34(void);
extern "C" int LoadStoryData_020a9a50(void* storyData, char* flagManager, int isPartialRestore);
extern "C" void func_02042764(unsigned char* arg0, char* arg1, int arg2);
extern "C" void __clear(void* arg0, int arg1);

struct PattyMember_0201099c_16;
extern "C" int GetPattyMemberVocation_020865b0(struct PattyMember_0201099c_16* pattyMember);

extern "C" void* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int LoadWifiSaveBlock_020ac864(int isSecondCopy);

struct Struct_020ab5d4_5 {
    char name_0_[0x30];
    unsigned char vocation_30_;
    unsigned char revocationCount_31_;
    unsigned short level_32_;
};

struct Struct_020ab5d4 {
    struct Struct_020ab5d4_5 members_0_[4];
    int returnZoneId_d0_;
    unsigned char memberCount_d4_;
    unsigned char hasTitleStar_d5_;
    unsigned char storyChapter_d6_;
    unsigned char isStartingInEvent_d7_;
};

struct Struct_020ab5d4_2 {
    char unknown_0_[0x3c00];
};

// USA: LoadSaveSummary_020ab5d4
#if defined(jpn)
struct Struct_020ab5d4_3 {
    char name_0_[0xc];
    unsigned char vocation_c_;
    unsigned char revocationCount_d_;
    unsigned short level_e_;
};

struct Struct_020ab5d4_4 {
    struct Struct_020ab5d4_3 members_0_[4];
    int returnZoneId_40_;
    unsigned char memberCount_44_;
    unsigned char hasTitleStar_45_;
    unsigned char storyChapter_46_;
    unsigned char isStartingInEvent_47_;
};

extern "C" ARM int LoadSaveSummary_020ab5d4(void* saveProgress, int arg1, int arg2, void* playTime) {
    if (LoadSaveData_020aaf84(saveProgress, 0, 0, 1) == 0) {
        return 0;
    }
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    unsigned char* body = (unsigned char*)&g_fileScratchSpace[0] + 0x28000;
    GameState* gameState = GameState::GetInstance();
    unsigned char* partyData = body + 4;
    struct Struct_020ab5d4_4 saveSummary;
    saveSummary.memberCount_44_ = partyData[0x1d11];
    saveSummary.returnZoneId_40_ = *(unsigned short*)(partyData + 0x2c4c);
    int i;
    for (i = 0; i < saveSummary.memberCount_44_; i++) {
        unsigned char* pattyMember = partyData + (partyData[0x1d0c] + i) * 0x23c;
        if (pattyMember != 0) {
            struct Struct_020ab5d4_3* memberSummary = &saveSummary.members_0_[i];
            int vocation = GetPattyMemberVocation_020865b0((struct PattyMember_0201099c_16*)pattyMember);
            memberSummary->vocation_c_ = vocation;
            unsigned char* vocationBytes = pattyMember + vocation;
            memberSummary->revocationCount_d_ = vocationBytes[0xf];
            memberSummary->level_e_ = vocationBytes[2];
            memcpy(memberSummary->name_0_, pattyMember + 0x140, 0xc);
        }
    }
    unsigned char* storyData = body + 0x2cac;
    void* flagManager = func_0205ec34();
    LoadStoryData_020a9a50(storyData, (char*)flagManager, 0);
    saveSummary.hasTitleStar_45_ = func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x796);
    saveSummary.storyChapter_46_ = *(int*)storyData;
    saveSummary.isStartingInEvent_47_ = func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x1142) != 0;
    memcpy((char*)gameState + 0x7c40, &saveSummary, 0x48);
    memcpy(playTime, (char*)(((struct Struct_020ab5d4_2*)(body + 0x1d8)) + 1) + 0x3c, 4);
    if (LoadWifiSaveBlock_020ac864(0) == 0) {
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    BackgroundLoader::RemoveLockGlobal();
    return 1;
}
#else
extern "C" ARM int LoadSaveSummary_020ab5d4(void* saveProgress, int arg1, int arg2, void* playTime) {
    if (LoadSaveData_020aaf84(saveProgress, 0, 0, 1) == 0) {
        return 0;
    }
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    unsigned int* globalFlags = (unsigned int*)func_020d6c00();
    SetGlobalFlags_020466e4(globalFlags, 0x2000000);
    unsigned char* body = (unsigned char*)&g_fileScratchSpace[0] + 0x28000;
    GameState* gameState = GameState::GetInstance();
    unsigned char* partyData = body + 4;
    func_020a93e0((char*)partyData);
    char nameText[0x30];
    struct Struct_020ab5d4 saveSummary;
    saveSummary.memberCount_d4_ = partyData[0x1d11];
    saveSummary.returnZoneId_d0_ = *(unsigned short*)(partyData + 0x2c4c);
    int i;
    for (i = 0; i < saveSummary.memberCount_d4_; i++) {
        unsigned char* pattyMember = partyData + (partyData[0x1d0c] + i) * 0x23c;
        if (pattyMember != 0) {
            struct Struct_020ab5d4_5* memberSummary = &saveSummary.members_0_[i];
            int vocation = GetPattyMemberVocation_020865b0((struct PattyMember_0201099c_16*)pattyMember);
            memberSummary->vocation_30_ = vocation;
            unsigned char* vocationBytes = pattyMember + vocation;
            memberSummary->revocationCount_31_ = vocationBytes[0xf];
            memberSummary->level_32_ = vocationBytes[2];
            __clear(nameText, 0x30);
            func_02042764(pattyMember + 0x140, nameText, 1);
            memcpy(memberSummary->name_0_, nameText, 0x30);
        }
    }
    unsigned char* storyData = body + 0x2cac;
    void* flagManager = func_0205ec34();
    LoadStoryData_020a9a50(storyData, (char*)flagManager, 0);
    saveSummary.hasTitleStar_d5_ = func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x796);
    saveSummary.storyChapter_d6_ = *(int*)storyData;
    saveSummary.isStartingInEvent_d7_ = func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x1142) != 0;
    memcpy((char*)gameState + 0x7e80, &saveSummary, 0xd8);
    memcpy(playTime, (char*)(((struct Struct_020ab5d4_2*)(body + 0x1d8)) + 1) + 0x3c, 4);
    if (LoadWifiSaveBlock_020ac864(0) == 0) {
        BackgroundLoader::RemoveLockGlobal();
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x2000000);
        return 0;
    }
    BackgroundLoader::RemoveLockGlobal();
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x2000000);
    return 1;
}
#endif
