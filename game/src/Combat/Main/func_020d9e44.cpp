#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define data_020f2838 data_020f2a30
#define data_020ee678 data_020ee784
#endif

struct Struct_020d9e44;
extern "C" void EndQuestCancelTask_020d9fc8(struct Struct_020d9e44* task);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);

extern const char data_020f2838[];

struct Struct_020d9e44_2 {
    unsigned char unknown_0_[8];
    unsigned short pendingFileMask_8_;
    unsigned char step_a_;
    unsigned char unknown_b_;
    int loadTaskIds_c_[1];
};

typedef void (Struct_020d9e44_2::*Type_02000c9c_13)();
struct Struct_020ee678 { Type_02000c9c_13 fileHandlers_0_[2]; };
extern Struct_020ee678 data_020ee678;
extern Type_02000c9c_13 gNullMemberFunctionPointer_020e6d5c;

// USA: UpdateQuestCancelTask_020d9e44
extern "C" ARM void UpdateQuestCancelTask_020d9e44(Struct_020d9e44_2* task) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (task->step_a_ == 0) {
        if (task->pendingFileMask_8_ == 0) {
            EndQuestCancelTask_020d9fc8((struct Struct_020d9e44*)task);
            return;
        }
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)GameState::GetInstance()->GetUnknownGameObject(), 1);
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x1e);
        if (task->pendingFileMask_8_ & 1) {
            task->loadTaskIds_c_[0] = loader->QueueLoadFile(data_020f2838, NULL);
        }
        task->step_a_++;
    } else if (task->step_a_ == 1) {
        int i;
        int idleFileCount = 0;
        for (i = 0; i < 1; i++) {
            if (task->loadTaskIds_c_[i] == -1) { idleFileCount++; continue; }
            if (loader->GetTaskStatus(task->loadTaskIds_c_[i]) == 0) continue;
            if (loader->GetDetailedTaskStatus(task->loadTaskIds_c_[i]) == 2) break;
            loader->RemoveTask(task->loadTaskIds_c_[i]);
            task->loadTaskIds_c_[i] = -1;
        }
        if (idleFileCount == 1) { task->step_a_ = 0; return; }
        if (i == 1) return;
        Struct_020ee678 handlerTable;
        handlerTable = data_020ee678;
        handlerTable.fileHandlers_0_[1] = gNullMemberFunctionPointer_020e6d5c;
        (task->*handlerTable.fileHandlers_0_[i])();
    }
}
