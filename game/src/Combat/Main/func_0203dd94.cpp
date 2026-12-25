#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void FlushNPCSpriteTexture_0203f2b0(void* sprite);

// USA: FlushNPCSpriteTextures_0203dd94
extern "C" ARM void FlushNPCSpriteTextures_0203dd94(char* npcManager) {
    int i;
    if (*(int*)(npcManager + 0x98) & 1) return;
    GameState::GetInstance();
    for (i = 0; i < 0x20; i++) {
        char* npc = *(char**)(npcManager + i * 4 + 0xc);
        if (npc != NULL && *(void**)(npc + 0x14) != NULL) {
            FlushNPCSpriteTexture_0203f2b0(*(void**)(npc + 0x14));
        }
    }
}
