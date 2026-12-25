#pragma once

struct Struct_0203cdd0 {
    char unknown_0_[0x60];
    int angle_60_;
};

struct NPC_0203e0a0 {
    char unknown_0_[0xc];
    void *pPlacement_c_;
};

struct NPC_0203dce4 {
    int flags_0_;
    unsigned char unknown_4_[0x10];
    void* pSprite_14_;
    void* pModelObject_18_;
    void* pGameObject_1c_;
};

extern "C" void SetNPCFacing_02040af0(NPC_0203dce4* npc, int angle);
extern "C" int GetNPCTargetFacing_020409e0(NPC_0203dce4* npc);
extern "C" int GetNPCFacing_02040a20(NPC_0203dce4* npc);

extern "C" int GetSpriteFacing_0203cdd0(Struct_0203cdd0 *sprite);
extern "C" int GetNPCData_02040528(int *npc);
extern "C" void *GetNPCPlacement_02040538(NPC_0203e0a0 *npc);
