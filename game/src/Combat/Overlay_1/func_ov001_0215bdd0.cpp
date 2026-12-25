#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" int ResolveEventObjectIndex_ov001_0215ad2c(int scriptObjectId);
extern "C" void ResetEventObjectSlot_ov001_0215acb4(void* eventObjectSlot);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int func_ov001_02164214(void* arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" int func_ov001_02164248(void* arg0, int arg1, int arg2, int arg3, int arg4);

#include "Combat/EntryGetterTypes.h"
struct NPCManager_0203dce4_2;
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" struct NPC_0203dce4* GetNPCByIndex_0203dce4(struct NPCManager_0203dce4_2* npcManager, int index);

struct Struct_ov001_02165880_10 { void* unknown_0_; char* unknown_4_; };
extern Struct_ov001_02165880_10 data_ov001_02165880;

// USA: func_ov001_0215bdd0
extern "C" ARM int func_ov001_0215bdd0(char* arg0) {
    GameState* var0 = GameState::GetInstance();
    int var1;
    int var2 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    var1 = GetScriptValueAsInt_ov017_021d60f4(arg0 + 0x8);
    int var3 = GetScriptValueAsInt_ov017_021d60f4(arg0 + 0x10);
    var1 = ResolveEventObjectIndex_ov001_0215ad2c(var1);

    ResetEventObjectSlot_ov001_0215acb4(data_ov001_02165880.unknown_4_ + (var2 << 4));

    if (var3 == 0 || var3 == 1 || (unsigned)(var3 - 4) <= 1) {
        GameObject* var4 = NULL;
        if (var3 == 0) {
            var4 = var0->GetGameObjectByIndex(GetProtagonistObjectIndex_020100a8(var0));
        } else if (var3 == 1) {
            var4 = var0->GetGameObjectByIndex(var1);
        } else if (var3 == 4) {
            var4 = var0->GetGameObjectByIndex(0);
        } else if (var3 == 5) {
            var4 = var0->GetGameObjectByIndex(var1);
        }
        if (var4 == NULL) return 0;
        return func_ov001_02164214(data_ov001_02165880.unknown_4_, var2, var3, var1, (int)var4);
    }

    if (var3 == 2 || var3 == 6) {
        struct NPC_0203dce4* var5 = GetNPCByIndex_0203dce4((struct NPCManager_0203dce4_2*)GetNPCManager_0203cf4c(), var1);
        if (var5 == NULL) return 0;
        var5->flags_0_ |= 0x10000;
        return func_ov001_02164248(data_ov001_02165880.unknown_4_, var2, var3, var1, (int)var5);
    }
    return 0;
}
