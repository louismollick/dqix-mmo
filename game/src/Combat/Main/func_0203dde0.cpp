#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void UploadNPCSpriteTexture_0203f370(void* sprite);

struct Struct_0203dde0 {
    char unknown_0_[0x14];
    void* pSprite_14_;
};

struct Struct_0203dde0_2 {
    char unknown_0_[0xc];
    struct Struct_0203dde0* npcs_c_[0x20];
    char unknown_8c_[0xc];
    unsigned int hideFlags_98_;
};

// USA: UploadNPCSpriteTextures_0203dde0
extern "C" ARM void UploadNPCSpriteTextures_0203dde0(struct Struct_0203dde0_2* npcManager) {
    int i;
    if (npcManager->hideFlags_98_ & 0x1) {
        return;
    }
    GameState::GetInstance();
    for (i = 0; i < 0x20; i++) {
        struct Struct_0203dde0* npc = npcManager->npcs_c_[i];
        if (npc != NULL && npc->pSprite_14_ != NULL) {
            UploadNPCSpriteTexture_0203f370(npc->pSprite_14_);
        }
    }
}
