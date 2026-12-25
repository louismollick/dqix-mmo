#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);

#include "Combat/EntryGetterTypes.h"
#include "World/Object3D.h"
struct NPCManager_0203dce4_2 { char unknown_0_[0xc]; struct NPC_0203dce4* npcs_c_[0x20]; };
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" struct NPC_0203dce4* GetNPCByIndex_0203dce4(struct NPCManager_0203dce4_2* npcManager, int index);
extern "C" int GetNPCData_02040528(int* npc);
extern "C" void* GetNPCSpriteCache_0203d004(void*);
extern const char gNPCSpriteFileNameFormat_ov001_021657d4[];

struct NPCSpriteCache_0204027c_2;
extern "C" int FindNPCSpriteSlotByName_02040404(struct NPCSpriteCache_0204027c_2* spriteCache, const char* name);
struct Struct_0204039c;
extern "C" void ReleaseNPCSpriteSlot_0204039c(struct Struct_0204039c* spriteCache, int spriteSlotIndex);

struct Struct_0203d028_10;
extern "C" void func_0204128c(struct Struct_0203d028_10* arg0);
extern "C" void ResetNPC_02040504(int* npc);

struct Struct_0203dd10;
extern "C" void SetNPCByIndex_0203dd10(Struct_0203dd10* npcManager, unsigned int index, int npc);

struct Struct_ov001_0215f740 { int objectType_0_; int objectIndex_4_; int unknown_8_; int unknown_c_; };
extern "C" void ResetEventObjectSlot_ov001_0215acb4(Struct_ov001_0215f740* eventObjectSlot);

struct Struct_ov001_02165880_38 { char unknown_0_[4]; Struct_ov001_0215f740* pEventObjectSlots_4_; };
extern Struct_ov001_02165880_38 data_ov001_02165880;

// USA: RunRemoveNPCScriptCommand_ov001_0215f740
extern "C" ARM int RunRemoveNPCScriptCommand_ov001_0215f740(void* args) {
    int npcIndex = GetScriptValueAsInt_ov017_021d60f4(args);
    if (npcIndex >= 0x20) {
        return 0;
    }
    struct NPCManager_0203dce4_2* npcManager = (struct NPCManager_0203dce4_2*)GetNPCManager_0203cf4c();
    struct NPC_0203dce4* npc = GetNPCByIndex_0203dce4(npcManager, npcIndex);
    if (npc == NULL) {
        return 0;
    }
    if (*(int*)((char*)npc + 0x14) != 0) {
        int npcData = GetNPCData_02040528(&npc->flags_0_);
        struct NPCSpriteCache_0204027c_2* spriteCache = (struct NPCSpriteCache_0204027c_2*)GetNPCSpriteCache_0203d004(npcManager);
        char spriteFileName[0x10];
#if defined(jpn)
        sprintf(spriteFileName, gNPCSpriteFileNameFormat_ov001_021657d4, npcData + 16);
#else
        sprintf(spriteFileName, gNPCSpriteFileNameFormat_ov001_021657d4, npcData + 4);
#endif
        int spriteSlotIndex = FindNPCSpriteSlotByName_02040404(spriteCache, spriteFileName);
        ReleaseNPCSpriteSlot_0204039c((struct Struct_0204039c*)spriteCache, spriteSlotIndex);
    } else {
        if (npc->pModelObject_18_ != 0) {
            ((Object3D*)((unsigned char*)npc->pModelObject_18_))->Destroy();
            func_0204128c((struct Struct_0203d028_10*)npc->pModelObject_18_);
        }
    }
    ResetNPC_02040504(&npc->flags_0_);
    SetNPCByIndex_0203dd10((Struct_0203dd10*)npcManager, npcIndex, 0);

    if (data_ov001_02165880.pEventObjectSlots_4_ != NULL) {
        for (int i = 0; i < 0x20; i++) {
            if (data_ov001_02165880.pEventObjectSlots_4_[i].objectType_0_ == 2 || data_ov001_02165880.pEventObjectSlots_4_[i].objectType_0_ == 6) {
                if (data_ov001_02165880.pEventObjectSlots_4_[i].objectIndex_4_ == npcIndex) {
                    ResetEventObjectSlot_ov001_0215acb4(&data_ov001_02165880.pEventObjectSlots_4_[i]);
                }
            }
        }
    }
    return 1;
}
