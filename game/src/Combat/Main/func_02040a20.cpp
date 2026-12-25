#include <globaldefs.h>
#include "Combat/EntryGetterTypes.h"

struct Struct_02040a20 { unsigned int components_0_[3]; };

// USA: GetNPCFacing_02040a20
extern "C" ARM int GetNPCFacing_02040a20(NPC_0203dce4* npc) {
    void* object;

    object = npc->pSprite_14_;
    if (object != NULL) {
        return GetSpriteFacing_0203cdd0((struct Struct_0203cdd0*)object);
    }

    object = npc->pModelObject_18_;
    if (object != NULL) {
        struct Struct_02040a20 modelRotation;
        modelRotation = *(struct Struct_02040a20*)((char*)object + 0x50);
        return (int)modelRotation.components_0_[1];
    }

    object = npc->pGameObject_1c_;
    if (object != NULL) {
        struct Struct_02040a20 objectRotation;
        objectRotation = *(struct Struct_02040a20*)((char*)object + 0x50);
        return (int)objectRotation.components_0_[1];
    }

    return 0;
}
