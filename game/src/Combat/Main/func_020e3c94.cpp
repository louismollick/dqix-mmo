#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct GameObject;
struct VocationLevelTask_020e3b8c_2;
extern "C" void ResetVocationLevelTask_020e3c34(VocationLevelTask_020e3b8c_2* task);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int SetVocationLevel_020897b4(int memberIndex, int level, int vocation, int isSentToOtherConsoles, int isFullRestore, int levelFileData, int levelFileSize, int spellTableFileData, int spellTableFileSize);
extern "C" int QueuePartyMemberModelLoad_ov017_0218f5a4(char* gameResources, int memberIndex, int isForced, int useAlternateAnimationPackage, int isFullReload);
extern char* data_020ee9cc[];
extern char gVocationLevelDataPathFormat_020f2cbc;

struct VocationLevelTask_020e3b8c_2 {
    unsigned char type_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_[6];
    unsigned char isSentToOtherConsoles_8_;
    signed char memberIndex_9_;
    short level_a_;
    int vocation_c_;
    int experience_10_;
    int loadTaskIds_14_[2];
    int step_1c_;
    int flags_20_;
    unsigned char isFullRestore_24_;
};

// USA: UpdateVocationLevelTask_020e3c94
extern "C" ARM void UpdateVocationLevelTask_020e3c94(VocationLevelTask_020e3b8c_2* task) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_9_);
    unsigned char* memberData = 0;

    if (partyMember) {
        memberData = (unsigned char*)func_02053c6c((unsigned char*)partyMember);
    }

    if (task->step_1c_ == 0) {
        if (partyMember == 0) {
            ResetVocationLevelTask_020e3c34(task);
            task->unknown_1_ = 1;
            return;
        }
        char levelDataPath[80];
        sprintf(levelDataPath, &gVocationLevelDataPathFormat_020f2cbc, task->vocation_c_);
        const char* filePaths[2];
        filePaths[0] = levelDataPath;
        filePaths[1] = data_020ee9cc[1];
        for (int i = 0; i < 2; i++) {
            task->loadTaskIds_14_[i] = backgroundLoader->QueueLoadFile(filePaths[i], 0);
        }
        task->step_1c_ = 1;
    }

    if (task->step_1c_ != 1) {
        return;
    }

    for (int i = 0; i < 2; i++) {
        if (backgroundLoader->GetTaskStatus(task->loadTaskIds_14_[i]) == 0) {
            return;
        }
    }

    void* levelFileData;
    void* spellTableFileData;
    unsigned int levelFileSize;
    unsigned int spellTableFileSize;
    backgroundLoader->GetLoadedFileByID(task->loadTaskIds_14_[0], &levelFileData, &levelFileSize);
    backgroundLoader->GetLoadedFileByID(task->loadTaskIds_14_[1], &spellTableFileData, &spellTableFileSize);

    unsigned short savedSkillPoints = 0;
    if (memberData) {
        if (task->flags_20_ & 1) {
            savedSkillPoints = *(unsigned short*)(memberData + 0x564);
        }
    }

    SetVocationLevel_020897b4(task->memberIndex_9_, task->level_a_, task->vocation_c_, task->isSentToOtherConsoles_8_,
                 task->isFullRestore_24_, (int)levelFileData, (int)levelFileSize, (int)spellTableFileData, (int)spellTableFileSize);

    if (memberData) {
        if ((task->flags_20_ & 1) && (task->memberIndex_9_ == GetProtagonistObjectIndex_020100a8(gameState))) {
            *(unsigned short*)(memberData + 0x564) = savedSkillPoints;
        }
        if (task->flags_20_ & 2) {
            *(int*)((memberData + task->vocation_c_ * 4) + 0x138) = task->experience_10_;
        }
        if (task->flags_20_ & 4) {
            QueuePartyMemberModelLoad_ov017_0218f5a4((char*)GetGameResources(), task->memberIndex_9_, 0, 0, 1);
        }
    }

    for (int i = 0; i < 2; i++) {
        backgroundLoader->RemoveTask(task->loadTaskIds_14_[i]);
    }

    ResetVocationLevelTask_020e3c34(task);
    task->unknown_1_ = 1;
}
