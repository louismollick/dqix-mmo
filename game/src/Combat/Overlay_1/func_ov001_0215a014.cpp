#include <globaldefs.h>

struct Struct_ov001_0215a014 { char unknown_0_[0x3c]; void* pNext_3c_; };

extern "C" void* FindFreeActorCommand_ov001_02159eb0(void* actorState);

// USA: AppendActorSoundCommand_ov001_0215a014
extern "C" ARM void* AppendActorSoundCommand_ov001_0215a014(char* actorState) {
    Struct_ov001_0215a014* command = (Struct_ov001_0215a014*)FindFreeActorCommand_ov001_02159eb0(actorState);
    if (command == NULL) return NULL;
    Struct_ov001_0215a014** lastCommandLink = (Struct_ov001_0215a014**)(actorState + 0x3c);
    if (*lastCommandLink != NULL) (*lastCommandLink)->pNext_3c_ = command;
    *lastCommandLink = command;
    command->pNext_3c_ = NULL;
    Struct_ov001_0215a014** firstCommandLink = (Struct_ov001_0215a014**)(actorState + 0x38);
    if (*firstCommandLink == NULL) *firstCommandLink = command;
    return command;
}
