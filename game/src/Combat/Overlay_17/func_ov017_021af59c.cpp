#if defined(jpn)
enum { Enum_ov017_021af59c_640 = 0x210, Enum_ov017_021af59c_644 = 0x214, Enum_ov017_021af59c_648 = 0x218 };
#else
enum { Enum_ov017_021af59c_640 = 0x280, Enum_ov017_021af59c_644 = 0x284, Enum_ov017_021af59c_648 = 0x288 };
#endif

#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);
extern "C" void InitChoiceList_0205c790(char* choiceList);
extern "C" unsigned char IsControllable_02039820(void* object);

// USA: ResetPlayerJoinTask_ov017_021af59c
extern "C" ARM void ResetPlayerJoinTask_ov017_021af59c(char* task) {
    ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
    task[0] = 0x26;
    task[0x9] = 0;
    task[0xa] = 0;
    task[0xb] = 0;
    memset(task + 0x1b, 0, 4);
    task[0x1f] = 0;
    task[0x20] = 0;
    *(int*)(task + 0x28) = 0;
    *(int*)(task + 0x30) = 0;
    task[0x25] = 0;
    task[0x26] = 0;
    *(int*)(task + 0x34) = 0;
    task[0x27] = 0;
    task[0x2c] = 0;
    memset(task + 0x43, 0, 5);
    *(int*)(task + 0x3c) = 0;
    *(int*)(task + 0x38) = 0;
    *(short*)(task + 0x40) = 0;
    task[0x42] = 0;
    InitChoiceList_0205c790(task + 0x48);
    *(int*)(task + Enum_ov017_021af59c_640) = (*(unsigned int*)0x4000000 & 0x1f00) >> 8;
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    if (currentLeader != 0) {
        task[Enum_ov017_021af59c_644] = IsControllable_02039820(currentLeader) != 0 ? 1 : 0;
    } else {
        task[Enum_ov017_021af59c_644] = 1;
    }
    *(int*)(task + Enum_ov017_021af59c_648) = 0;
    task[0x8] = 0;
}
