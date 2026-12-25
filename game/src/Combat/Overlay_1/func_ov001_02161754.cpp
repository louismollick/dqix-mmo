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

struct Struct_ov001_02161754 { int unknown_0_; int unknown_4_; char unknown_8_[8]; };
struct Struct_ov001_02165880_47 { char unknown_0_[4]; struct Struct_ov001_02161754* unknown_4_; };
extern Struct_ov001_02165880_47 data_ov001_02165880;

// USA: func_ov001_02161754
extern "C" ARM int func_ov001_02161754(void* arg0) {
    int var0 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    if (var0 < 0) {
        return 0;
    }
    if (data_ov001_02165880.unknown_4_[var0].unknown_0_ != 6 && data_ov001_02165880.unknown_4_[var0].unknown_0_ != 2) {
        return 0;
    }

    void* var1 = GetNPCManager_0203cf4c();
    struct NPCManager_0203dce4_2* var2 = (struct NPCManager_0203dce4_2*)var1;
    struct NPC_0203dce4* var3 = GetNPCByIndex_0203dce4(var2, data_ov001_02165880.unknown_4_[var0].unknown_4_);
    if (var3 == NULL) {
        return 0;
    }

    if (*(int*)((char*)var3 + 0x14) != 0) {
        int var4 = GetNPCData_02040528(&var3->flags_0_);
        struct NPCSpriteCache_0204027c_2* var5 = (struct NPCSpriteCache_0204027c_2*)GetNPCSpriteCache_0203d004(var1);
        char var6[0x10];
#if defined(jpn)
        sprintf(var6, gNPCSpriteFileNameFormat_ov001_021657d4, var4 + 16);
#else
        sprintf(var6, gNPCSpriteFileNameFormat_ov001_021657d4, var4 + 4);
#endif
        int var7 = FindNPCSpriteSlotByName_02040404(var5, var6);
        ReleaseNPCSpriteSlot_0204039c((struct Struct_0204039c*)var5, var7);
    } else {
        if (var3->pModelObject_18_ != 0) {
            ((Object3D*)((unsigned char*)var3->pModelObject_18_))->Destroy();
            func_0204128c((struct Struct_0203d028_10*)var3->pModelObject_18_);
        }
    }

    ResetNPC_02040504(&var3->flags_0_);
    SetNPCByIndex_0203dd10((Struct_0203dd10*)var2, data_ov001_02165880.unknown_4_[var0].unknown_4_, 0);
    return 1;
}
