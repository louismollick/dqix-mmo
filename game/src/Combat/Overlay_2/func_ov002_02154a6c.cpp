#include "GameState/GameState.h"
#include "World/Object3D.h"
#include <globaldefs.h>

extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *gameState, int index);

// USA: ArePartyMembersInSameZone_ov002_02154a6c
extern "C" ARM int ArePartyMembersInSameZone_ov002_02154a6c(void *arg0, int targetIndex, int casterIndex) {
    GameState *gameState = GameState::GetInstance();
    GameObject *target = GetPartyMemberBaseByIndex_0200ff1c(gameState, targetIndex);
    if (target == NULL) return 0;
    GameObject *caster = GetPartyMemberBaseByIndex_0200ff1c(gameState, casterIndex);
    if (caster == NULL) return 0;

    if (target->obj3D_.GetField06() == caster->obj3D_.GetField06()) return 1;

    if ((target->obj3D_.GetField06() == 10000 && caster->obj3D_.GetField06() == 5900) ||
        (target->obj3D_.GetField06() == 5900 && caster->obj3D_.GetField06() == 10000))
    {
        return 1;
    }

    if ((target->obj3D_.GetField06() == 10100 && caster->obj3D_.GetField06() == 6401) ||
        (target->obj3D_.GetField06() == 6401 && caster->obj3D_.GetField06() == 10100))
    {
        return 1;
    }

    return 0;
}
