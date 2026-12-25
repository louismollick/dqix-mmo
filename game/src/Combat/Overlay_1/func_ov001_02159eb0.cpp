#include <globaldefs.h>

// USA: FindFreeActorCommand_ov001_02159eb0
extern "C" ARM void* FindFreeActorCommand_ov001_02159eb0(void* actorState) {
    char* command = *(char**)actorState;
    int i;
    for (i = 0; i < *(int*)((char*)actorState + 4); i++, command += 0x40) {
        if (*(int*)command == 0) {
            *(int*)(command + 0x3c) = 0;
            return command;
        }
    }
    return NULL;
}
