#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4 {
    unsigned int bits_0_;
};
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);

struct Struct_020d9e44 {
    char unknown_0_[0xc];
    int loadTaskIds_c_[1];
};

// USA: EndQuestCancelTask_020d9fc8
extern "C" ARM void EndQuestCancelTask_020d9fc8(struct Struct_020d9e44* task) {
    int loader = (int)BackgroundLoader::GetInstance();
    int i;
    for (i = 0; i < 1; i++) {
        if (task->loadTaskIds_c_[i] != -1) {
            ((BackgroundLoader*)(loader))->RemoveTask((int)(task->loadTaskIds_c_[i]));
            task->loadTaskIds_c_[i] = -1;
        }
    }
    EnablePlayerControl_020397c0(GameState::GetInstance()->GetUnknownGameObject());
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x1e);
    *((unsigned char*)task + 1) = 1;
}
