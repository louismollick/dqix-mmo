#include <globaldefs.h>
extern "C" void ClearSoundStreamHandle_020bec74(int*);
extern "C" void ClearSoundHandle_020bc078(int*);

// USA: ResetSoundManager_0203a914
extern "C" ARM void ResetSoundManager_0203a914(void* manager) {
    char* managerBytes = (char*)manager;
    *(int*)(managerBytes + 0x0) = 0;
    ClearSoundHandle_020bc078((int*)(managerBytes + 0x98));
    ClearSoundStreamHandle_020bec74((int*)(managerBytes + 0x9c));
    *(short*)(managerBytes + 0xa4) = -1;
    *(int*)(managerBytes + 0xa8) = 0;
    *(short*)(managerBytes + 0xac) = -1;
    *(short*)(managerBytes + 0xae) = -1;
}
