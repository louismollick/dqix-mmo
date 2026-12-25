#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/Object3D.h"

struct Struct_02000c9c_37 { int unknown_0_; int unknown_4_; int unknown_8_; int unknown_c_; };
struct Struct_ov001_02165880_7 { char unknown_0_[4]; Struct_02000c9c_37* pEventObjectSlots_4_; };
extern Struct_ov001_02165880_7 data_ov001_02165880;

struct Struct_ov001_0215ab54 { char unknown_0_[0x90]; fix32_t radius_90_; };

struct NPC_0203dce4;
struct NPCManager_0203dce4_2;
extern "C" NPCManager_0203dce4_2* GetNPCManager_0203cf4c(void);
extern "C" NPC_0203dce4* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2* npcManager, int index);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void func_ov001_02164214(void* arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void func_ov001_02164248(void* arg0, int arg1, int arg2, int arg3, int arg4);

extern "C" void ResetEventObjectSlot_ov001_0215acb4(Struct_02000c9c_37* eventObjectSlot);
extern "C" Struct_ov001_0215ab54* GetEventActorState_ov001_0215ab20(int actorIndex);
extern "C" void ResetEventActorState_ov001_02159d9c(void* actorState);
extern "C" void func_ov001_02159ea8(void* arg0, int arg1);

// USA: BindEventActor_ov001_0215ab54
extern "C" ARM void BindEventActor_ov001_0215ab54(int objectType, int objectIndex, int actorIndex) {
    GameState* gameState = GameState::GetInstance();
    fix32_t radius = 0x1000;
    ResetEventObjectSlot_ov001_0215acb4(&data_ov001_02165880.pEventObjectSlots_4_[actorIndex]);

    if (objectType == 0 || objectType == 1 || objectType == 4 || objectType == 5) {
        GameObject* object = NULL;
        if (objectType == 0) {
            object = gameState->GetGameObjectByIndex(GetProtagonistObjectIndex_020100a8(gameState));
        } else if (objectType == 1) {
            object = gameState->GetGameObjectByIndex(objectIndex);
        } else if (objectType == 4) {
            object = gameState->GetGameObjectByIndex(0);
        } else if (objectType == 5) {
            object = gameState->GetGameObjectByIndex(objectIndex);
        }
        if (object == NULL) return;
        func_ov001_02164214(data_ov001_02165880.pEventObjectSlots_4_, actorIndex, objectType, objectIndex, (int)object);
        radius = object->obj3D_.GetRadius();
    } else if (objectType == 2 || objectType == 6) {
        NPC_0203dce4* npc = GetNPCByIndex_0203dce4(GetNPCManager_0203cf4c(), objectIndex);
        if (npc == NULL) return;
        func_ov001_02164248(data_ov001_02165880.pEventObjectSlots_4_, actorIndex, objectType, objectIndex, (int)npc);
    }

    Struct_ov001_0215ab54* actorState = GetEventActorState_ov001_0215ab20(actorIndex);
    if (actorState == NULL) return;
    ResetEventActorState_ov001_02159d9c(actorState);
    func_ov001_02159ea8(actorState, actorIndex);
    actorState->radius_90_ = radius;
}
