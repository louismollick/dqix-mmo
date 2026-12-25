#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0203e2c4_32376 = 0x7c38 };
#else
enum { Enum_0203e2c4_32376 = 0x7e78 };
#endif

#include "Combat/EntryGetterTypes.h"
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

struct SavedNPCState_0203e0a0_2 {
    short x_0_;
    short y_2_;
    short z_4_;
    short angle_6_;
    unsigned short npcId_8_0_ : 9;
    unsigned short unknown_9_1_ : 1;
    unsigned short activeNodeIndex_9_2_ : 5;
    unsigned short unknown_9_7_ : 1;
};

struct NPCManager_0203e0a0_3 {
    unsigned char unknown_0_[0xc];
    NPC_0203dce4 *npcs_c_[32];
    unsigned int npcCount_8c_;
    unsigned char unknown_90_[0xe];
    SavedNPCState_0203e0a0_2 savedStates_9e_[32];
    unsigned short savedZoneId_1de_;
    unsigned short savedNPCCount_1e0_;
    unsigned short unknown_1e2_;
    unsigned int unknown_1e4_;
};

struct Struct_0203e0a0_4 {
    unsigned char unknown_0_[0xc];
    unsigned int unknown_c_;
    Struct_0203e0a0_4 *unknown_10_;
};

struct Struct_0203e0a0_5 {
    unsigned char unknown_0_[0xa];
    unsigned char unknown_a_0_ : 3;
    unsigned char unknown_a_3_ : 3;
    unsigned char unknown_a_6_ : 2;
    unsigned char unknown_b_[0x29];
    Struct_0203e0a0_4 *unknown_34_;
};

struct Struct_0203e2c4 {
    short unknown_0_;
    short unknown_2_;
    short unknown_4_;
    unsigned char unknown_6_;
};

struct Struct_02033834;
struct NPC_0203e2c4_2;
struct NPC_0203d028_15;

extern "C" void *FindNPCById_0203df78(void *npcManager, int id);
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834 *object, int angle);
extern "C" void SetNPCFacingInstantly_02040b2c(struct NPC_0203e2c4_2 *npc, int angle);
extern "C" void SetNPCPosition_02040774(struct NPC_0203d028_15 *npc, int x, int y, int z);

// USA: func_0203e2c4
extern "C" ARM void func_0203e2c4(void *arg0, unsigned short arg1) {
    NPCManager_0203e0a0_3 *var0 = static_cast<NPCManager_0203e0a0_3 *>(arg0);
    if (var0->savedZoneId_1de_ == arg1) {
        SavedNPCState_0203e0a0_2 *var1 = var0->savedStates_9e_;
        for (int var2 = 0; var2 < var0->savedNPCCount_1e0_; ++var1, ++var2) {
            NPC_0203dce4 **var3 = var0->npcs_c_;
            for (unsigned int var4 = 0; var4 < var0->npcCount_8c_; ++var3, ++var4) {
                NPC_0203dce4 *var5 = *var3;
                unsigned short *var6 = (unsigned short *) GetNPCData_02040528(&var5->flags_0_);
                void *var7 = GetNPCPlacement_02040538((NPC_0203e0a0 *) var5);
                if (var6 == NULL || var7 == NULL) {
                    continue;
                }
                if (*var6 != var1->npcId_8_0_) {
                    continue;
                }
                Vector3i var8;
                var8.x = var1->x_0_ << 4;
                var8.y = var1->y_2_ << 4;
                var8.z = var1->z_4_ << 4;
                short var9 = var1->angle_6_;
                if (var5->pSprite_14_ != NULL) {
                    *(Vector3i *) ((char*)var5->pSprite_14_ + 4) = var8;
                } else if (var5->pModelObject_18_ != NULL) {
                    *(Vector3i *) ((char*)var5->pModelObject_18_ + 0x44) = var8;
                } else if (var5->pGameObject_1c_ != NULL) {
                    *(Vector3i *) ((char*)var5->pGameObject_1c_ + 0x44) = var8;
                    SetFacingInstantly_02033874((struct Struct_02033834 *) var5->pGameObject_1c_, var9);
                }
                SetNPCFacingInstantly_02040b2c((struct NPC_0203e2c4_2 *) var5, var9);
                SetNPCFacing_02040af0(var5, var9);
                if (var1->unknown_9_1_) {
                    var5->flags_0_ |= 0x8000;
                }
                Struct_0203e0a0_5 *var10 = (Struct_0203e0a0_5 *) GetNPCPlacement_02040538((NPC_0203e0a0 *) var5);
                if (var10 != NULL) {
                    Struct_0203e0a0_4 *var11 = var10->unknown_34_;
                    while (var11 != NULL) {
                        if (var1->activeNodeIndex_9_2_ == 0) {
                            var11->unknown_c_ = 1;
                        } else {
                            var11->unknown_c_ = 0;
                        }
                        var1->activeNodeIndex_9_2_--;
                        var11 = var11->unknown_10_;
                        if (var11 == var10->unknown_34_) {
                            break;
                        }
                    }
                }
                if (var1->unknown_9_7_) {
                    var10->unknown_a_3_ = 3;
                }
                if (var0->unknown_1e4_ & (1U << var4)) {
                    var5->flags_0_ |= 0x40000;
                }
                break;
            }
        }
    }
    var0->savedZoneId_1de_ = 0;
    var0->unknown_1e4_ = 0;
    GameState *var12 = GameState::GetInstance();
    Struct_0203e2c4 *var13 = (Struct_0203e2c4 *) ((char *) var12 + Enum_0203e2c4_32376);
    if (var13->unknown_6_ != 0xff) {
        struct NPC_0203d028_15 *var14 = (struct NPC_0203d028_15 *) FindNPCById_0203df78(var0, var13->unknown_6_);
        if (var14 != NULL) {
            SetNPCPosition_02040774(var14, var13->unknown_0_ << 4, var13->unknown_2_ << 4, var13->unknown_4_ << 4);
        }
        var13->unknown_6_ = 0xff;
    }
}
