#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov001_02159f94 { char unknown_0_[0x3c]; void* pNext_3c_; };

extern "C" void* FindFreeActorCommand_ov001_02159eb0(void* actorState);

// USA: AppendActorAnimationCommand_ov001_02159f94
extern "C" ARM void* AppendActorAnimationCommand_ov001_02159f94(char* actorState) {
    Struct_ov001_02159f94* command = (Struct_ov001_02159f94*)FindFreeActorCommand_ov001_02159eb0(actorState);
    if (command == NULL) return NULL;
    Struct_ov001_02159f94** lastCommandLink = (Struct_ov001_02159f94**)(actorState + 0x1c);
    if (*lastCommandLink != NULL) (*lastCommandLink)->pNext_3c_ = command;
    *lastCommandLink = command;
    command->pNext_3c_ = NULL;
    Struct_ov001_02159f94** firstCommandLink = (Struct_ov001_02159f94**)(actorState + 0x18);
    if (*firstCommandLink == NULL) *firstCommandLink = command;
    return command;
}
