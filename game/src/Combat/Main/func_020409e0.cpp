#include <globaldefs.h>
#include "Combat/EntryGetterTypes.h"

#if defined(jpn)
enum { Enum_020409e0_724 = 0x2c8 };
#else
enum { Enum_020409e0_724 = 0x2d4 };
#endif
extern "C" int func_0203cdf8(struct Struct_0203cdf8*);

// USA: GetNPCTargetFacing_020409e0
extern "C" ARM int GetNPCTargetFacing_020409e0(NPC_0203dce4* npc) {
    if (npc->pSprite_14_) {
        return func_0203cdf8((struct Struct_0203cdf8*)(npc->pSprite_14_));
    }
    if (npc->pModelObject_18_) {
        return *(int*)((char*)npc->pModelObject_18_ + 0xb0);
    }
    if (npc->pGameObject_1c_) {
        return *(int*)((char*)npc->pGameObject_1c_ + Enum_020409e0_724);
    }
    return 0;
}
