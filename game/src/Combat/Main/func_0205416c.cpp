#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0205416c_448 = 0x1b4 };
#else
enum { Enum_0205416c_448 = 0x1c0 };
#endif

#include "GameState/GameState.h"

extern "C" void func_02054028(void* arg0, int arg1);

// USA: UpdateNoTextureTimer_0205416c
extern "C" ARM void UpdateNoTextureTimer_0205416c(void* partyMember) {
    unsigned int deltaTime = (unsigned int)((GameState*)(GameState::GetInstance()))->GetEffectiveDeltaTime();
    unsigned short noTextureTimer = *(unsigned short*)((char*)partyMember + Enum_0205416c_448);
    if (noTextureTimer >= deltaTime) {
        *(unsigned short*)((char*)partyMember + Enum_0205416c_448) = noTextureTimer - deltaTime;
        return;
    }
    func_02054028(partyMember, 0);
}
