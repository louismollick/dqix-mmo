#include <globaldefs.h>
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#if defined(jpn)
enum { Enum_02040910_752 = 0x2e4 };
#else
enum { Enum_02040910_752 = 0x2f0 };
#endif

struct Struct_0203de84_4 {
    char unknown_0_[0x10];
    void* pHalo_10_;
    void* pSprite_14_;
    void* pModelObject_18_;
    void* pGameObject_1c_;
};

struct Struct_02040910 {
    char unknown_0_[0xd4];
    unsigned char unknown_d4_0_ : 1;
};

extern "C" void DrawPartyMember_ov017_0218eafc(int gameResources, int memberIndex);
extern "C" int func_0203cd64(char* arg0, int arg1);

// USA: DrawNPC_02040910
extern "C" ARM int DrawNPC_02040910(struct Struct_0203de84_4* npc, int camera) {
    if (npc->pHalo_10_) {
        ((Object3D*)npc->pHalo_10_)->Draw(1);
    }
    if (npc->pSprite_14_) {
        return func_0203cd64((char*)npc->pSprite_14_, camera);
    }
    if (npc->pModelObject_18_) {
        struct Struct_02040910* modelObject = (struct Struct_02040910*)npc->pModelObject_18_;
        if (modelObject->unknown_d4_0_) {
            return 1;
        }
        return ((Object3D*)modelObject)->Draw(1);
    }
    if (npc->pGameObject_1c_) {
        void* gameObject = npc->pGameObject_1c_;
        if (*(unsigned char*)((char*)gameObject + Enum_02040910_752) != 0) {
            return 1;
        }
        signed short memberIndex = *(signed short*)((char*)gameObject + 4);
        int gameResources = (int)GetGameResources();
        DrawPartyMember_ov017_0218eafc(gameResources, memberIndex);
        return 1;
    }
    return 0;
}
