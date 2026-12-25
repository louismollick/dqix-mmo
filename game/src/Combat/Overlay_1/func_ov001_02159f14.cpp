#include <globaldefs.h>

struct Struct_ov001_02159f14 { char unknown_0_[0x3c]; void* pNext_3c_; };

extern "C" void* FindFreeActorCommand_ov001_02159eb0(void* actorState);

// USA: AppendActorPositionCommand_ov001_02159f14
extern "C" ARM void* AppendActorPositionCommand_ov001_02159f14(char* actorState) {
    Struct_ov001_02159f14* command = (Struct_ov001_02159f14*)FindFreeActorCommand_ov001_02159eb0(actorState);
    if (command == NULL) return NULL;
    Struct_ov001_02159f14** lastCommandLink = (Struct_ov001_02159f14**)(actorState + 0xc);
    if (*lastCommandLink != NULL) (*lastCommandLink)->pNext_3c_ = command;
    *lastCommandLink = command;
    command->pNext_3c_ = NULL;
    Struct_ov001_02159f14** firstCommandLink = (Struct_ov001_02159f14**)(actorState + 0x8);
    if (*firstCommandLink == NULL) *firstCommandLink = command;
    return command;
}
