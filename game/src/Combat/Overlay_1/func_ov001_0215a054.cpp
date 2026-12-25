#include <globaldefs.h>

struct Struct_ov001_0215a054 { char unknown_0_[0x3c]; void* pNext_3c_; };

extern "C" void* FindFreeActorCommand_ov001_02159eb0(void* actorState);

// USA: AppendActorAlphaRadiusCommand_ov001_0215a054
extern "C" ARM void* AppendActorAlphaRadiusCommand_ov001_0215a054(char* actorState) {
    Struct_ov001_0215a054* command = (Struct_ov001_0215a054*)FindFreeActorCommand_ov001_02159eb0(actorState);
    if (command == NULL) return NULL;
    Struct_ov001_0215a054** lastCommandLink = (Struct_ov001_0215a054**)(actorState + 0x44);
    if (*lastCommandLink != NULL) (*lastCommandLink)->pNext_3c_ = command;
    *lastCommandLink = command;
    command->pNext_3c_ = NULL;
    Struct_ov001_0215a054** firstCommandLink = (Struct_ov001_0215a054**)(actorState + 0x40);
    if (*firstCommandLink == NULL) *firstCommandLink = command;
    return command;
}
