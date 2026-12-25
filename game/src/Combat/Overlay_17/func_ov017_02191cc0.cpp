#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;
extern "C" GlobalFlags_02012de8* func_020d6c00();
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" int GetCombatantAppearanceFlags_ov017_02191b58(void*, int);
extern "C" void func_ov017_02191e5c(int, int, short, unsigned char, unsigned short);
extern "C" void RefreshCombatantTint_ov017_02191f4c(int, int);
static inline int inline_ov017_02191cc0(GameObject* arg0) { return arg0->obj3D_.GetField06(); }
extern "C" void SetPartyMemberPolygonID_ov017_0219230c(unsigned char* gameResources, int memberIndex, int polygonID);
extern "C" void RestorePartyMemberPolygonIDs_ov017_02192400(unsigned char* gameResources, int memberIndex);
extern "C" unsigned char* FindCombatantAppearanceFlags_ov017_0219219c(unsigned char* gameResources, int combatantIndex);

// USA: UpdateCombatantAppearances_ov017_02191cc0
extern "C" ARM void UpdateCombatantAppearances_ov017_02191cc0(unsigned char* gameResources) {
#if defined(jpn)
 enum {Enum_ov017_02191cc0_15184=0x3930};
#else
 enum {Enum_ov017_02191cc0_15184=0x3b50};
#endif
    if (func_02046708(func_020d6c00(), 0x20000)) return;
    GameState* gameState = GameState::GetInstance();
    GameObject* protagonist = gameState->GetProtagonist();
    if (protagonist == 0) return;
    unsigned short protagonistZoneId = inline_ov017_02191cc0(protagonist);

    for (int i = 0; i <= 199; i++) {
        int appearanceFlags = GetCombatantAppearanceFlags_ov017_02191b58(gameResources, i);
        if (!(appearanceFlags & 1)) continue;
        GameObject* combatant = gameState->GetGameObjectByIndex(i);
        if (combatant != 0 && protagonistZoneId != inline_ov017_02191cc0(combatant)) continue;

        int hasSuperHighTensionLook = appearanceFlags & 4;
        int hasVanishLook = appearanceFlags & 2;
        if (hasSuperHighTensionLook && hasVanishLook) {
            func_ov017_02191e5c((int)gameResources, i, 0x999, 1, 0x65ff);
            SetPartyMemberPolygonID_ov017_0219230c(gameResources, i, 8);
        } else if (hasSuperHighTensionLook) {
            func_ov017_02191e5c((int)gameResources, i, 0x1000, 0, 0x282f);
            RestorePartyMemberPolygonIDs_ov017_02192400(gameResources, i);
        } else if (hasVanishLook) {
            unsigned char* abbeyTask = *(unsigned char**)(gameResources + Enum_ov017_02191cc0_15184);
            short alphaScale = 0x999;
            if (abbeyTask[3] != 0 && abbeyTask[1] == 0) alphaScale = 0x1000;
            func_ov017_02191e5c((int)gameResources, i, alphaScale, 1, 0x79e8);
            SetPartyMemberPolygonID_ov017_0219230c(gameResources, i, 8);
        } else {
            RefreshCombatantTint_ov017_02191f4c((int)gameResources, i);
            RestorePartyMemberPolygonIDs_ov017_02192400(gameResources, i);
        }
        unsigned char* storedAppearanceFlags = FindCombatantAppearanceFlags_ov017_0219219c(gameResources, i);
        if (storedAppearanceFlags != 0) *storedAppearanceFlags &= ~1;
    }
}
