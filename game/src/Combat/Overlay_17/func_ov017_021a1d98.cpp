#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include "Resource/Brightness.h"

struct ActiveZone_020fdd44 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 2;
};

struct Struct_ov017_021a1d98_2 {
#if defined(jpn)
    char unknown_0_[0x58];
#else
    char unknown1_0_[0x38];
#endif
    unsigned short shadowColor_38_;
    unsigned int shadowAlpha_3c_;
};

struct Struct_ov017_021a1d98 {
    char unknown_0_[0x12];
    short shadowScale_12_;
};

struct Struct_ov017_021a1d98_3 : GameObject {
    char unknown_13c_[0x180 - 0x13c];
    Struct_ov017_021a1d98* pMonsterData_180_;
};

struct Struct_ov017_021a1d98_4 {
    int distance_0_;
    unsigned char isPicked_4_;
    Struct_ov017_021a1d98_4() : distance_0_(0x0270f000), isPicked_4_(0) {}
};

extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" ActiveZone_020fdd44* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" Struct_ov017_021a1d98_2* GetZone3D_02012fe4();
extern "C" int func_02076bec(GameObject*, void*);
struct Struct_0203402c;
extern "C" int IsInPitfall_0203402c(Struct_0203402c*);
extern "C" void DrawShadow_0208f87c(const void* position, int color, int scale, int alpha, int polygonId);

// USA: DrawFieldMonsters_ov017_021a1d98
extern "C" ARM void DrawFieldMonsters_ov017_021a1d98(unsigned int* gameResources, int zoneId) {
    GameState* gameState = GameState::GetInstance();
    ActiveZone_020fdd44* activeZone = FindActiveZone_02028bd0(GetActiveZones_02027ca4(), zoneId);
    if (!activeZone) return;
    Struct_ov017_021a1d98_2* zone = GetZone3D_02012fe4();
    unsigned short shadowColor = zone->shadowColor_38_;
    unsigned int shadowAlpha = zone->shadowAlpha_3c_;
    int isClippingApplied = 1;
    if (TestFlags04((GameResources*)gameResources, 0x1000)) isClippingApplied = 0;
    int memberCount = 0;
    for (int i = 0; i < 4; i++) {
        GameObject* member = gameState->GetPartyMemberByIndex(i);
        if (member && zoneId == member->obj3D_.GetField06()) memberCount++;
    }
    int drawnMonsterLimit = 7 - memberCount;
    Vector3fix leaderPosition = gameState->GetUnknownGameObject()->obj3D_.position_;
    Struct_ov017_021a1d98_4 candidates[12];
    for (int i = 0; i < 12; i++) {
        Struct_ov017_021a1d98_3* monster = (Struct_ov017_021a1d98_3*)gameState->GetMaybeFieldMonsterByIndex(activeZone->unknown_2_0_ * 12 + 0x70 + i);
        if (monster && monster->obj3D_.IsVisible()) {
            Vector3fix monsterPosition = monster->obj3D_.position_;
            candidates[i].distance_0_ = Vector3fix_Distance(&leaderPosition, &monsterPosition);
        }
    }
    int nearestDistance, k, nearestIndex;
    for (k = 0; k < drawnMonsterLimit; k++) {
        nearestIndex = -1;
        nearestDistance = 0x0270f000;
        for (int j = 0; j < 12; j++) {
            if (!candidates[j].isPicked_4_ && candidates[j].distance_0_ <= nearestDistance) {
                nearestDistance = candidates[j].distance_0_;
                nearestIndex = j;
            }
        }
        if (nearestIndex != -1) candidates[nearestIndex].isPicked_4_ = 1;
    }
    for (int i = 0; i < 12; i++) {
        if (!candidates[i].isPicked_4_) continue;
        Struct_ov017_021a1d98_3* drawnMonster = (Struct_ov017_021a1d98_3*)gameState->GetMaybeFieldMonsterByIndex(activeZone->unknown_2_0_ * 12 + 0x70 + i);
        if (drawnMonster && drawnMonster->obj3D_.IsVisible()
            && func_02076bec(drawnMonster, (void*)isClippingApplied)
            && !IsInPitfall_0203402c((Struct_0203402c*)drawnMonster)) {
            int combinedAlpha = drawnMonster->obj3D_.GetCombinedAlpha();
            int alpha = (int)((float)shadowAlpha / 31.0f * (float)combinedAlpha);
            int shadowScale = drawnMonster->pMonsterData_180_ ? drawnMonster->pMonsterData_180_->shadowScale_12_ : 0x1000;
            fix32_t scale = FIX32_MULTIPLY(shadowScale, drawnMonster->obj3D_.GetScale().x * 15);
            const Vector3fix& shadowPosition = drawnMonster->obj3D_.MaybeGetShadowSource();
            DrawShadow_0208f87c(&shadowPosition, shadowColor, scale, alpha, 8);
        }
    }
}
