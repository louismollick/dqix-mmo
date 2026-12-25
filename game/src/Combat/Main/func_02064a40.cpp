#include <globaldefs.h>
extern "C" void* GetOccupiedTriggerFeature_02053ccc(unsigned char*);
#include "GameState/GameState.h"

extern "C" int RunTrigger_020649b0(void* flagManager, int triggerType, void* triggerResult);

// USA: func_02064a40
extern "C" ARM int func_02064a40(void* arg0, void* arg1) {
    void* var0 = GetOccupiedTriggerFeature_02053ccc((unsigned char*)(GameState::GetInstance()->GetProtagonist()));
    if (var0 != NULL) {
        if (*(int*)((char*)var0 + 4) == 3) {
            *(int*)((char*)arg1 + 4) = *(unsigned char*)((char*)var0 + 0x2c);
        }
    } else {
        signed char var1 = *(signed char*)((char*)arg0 + 0x491);
        if (var1 > -1) {
            *(int*)((char*)arg1 + 4) = var1;
        }
    }
    return RunTrigger_020649b0(arg0, 9, arg1);
}
