#include <globaldefs.h>
#include "Combat/EntryGetterTypes.h"

struct Struct_0203cdd8;
extern "C" void SetSpriteFacing_0203cdd8(Struct_0203cdd8*, int);

// USA: SetNPCFacing_02040af0
extern "C" ARM void SetNPCFacing_02040af0(NPC_0203dce4* npc, int angle) {
    if (npc->pSprite_14_) {
        SetSpriteFacing_0203cdd8((Struct_0203cdd8*)npc->pSprite_14_, angle);
        return;
    }
    if (npc->pModelObject_18_) {
        *(int*)((char*)npc->pModelObject_18_ + 0xb0) = angle;
        return;
    }
    if (npc->pGameObject_1c_) {
#if defined(jpn)
        *(int*)((char*)npc->pGameObject_1c_ + 0x2c8) = angle;
#else
        *(int*)((char*)npc->pGameObject_1c_ + 0x2d4) = angle;
#endif
    }
}
