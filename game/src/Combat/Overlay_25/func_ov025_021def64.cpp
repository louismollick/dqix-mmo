#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02049c08_2;
struct Struct_02033834;
struct Struct_ov025_021def64;

struct Struct_ov025_021def64_2 {
    int coordinate_0_;
    struct Struct_ov025_021def64_2* unknown_4_;
    struct Struct_ov025_021def64_2* pNext_8_;
    GameObject* pCombatant_c_;
};

extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" Vector3fix func_02049c08(struct Struct_02049c08_2* arg0);
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" void ResetSortedListNode_ov025_021df554(void* node);
extern "C" struct Struct_ov025_021def64_2* func_ov025_021df568(struct Struct_ov025_021def64_2* arg0, struct Struct_ov025_021def64_2* arg1);
extern "C" struct Struct_ov025_021def64* FindSortedListTail_ov025_021df5cc(struct Struct_ov025_021def64* node);
extern "C" fix32_t fix32_Divide(fix32_t arg0, fix32_t arg1);

static inline int inline_02061c04_5(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

struct Struct_ov025_021def64_3 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    void* pBattle_29c_;
};

// USA: GatherCombatantsAtCenter_ov025_021def64
extern "C" ARM void GatherCombatantsAtCenter_ov025_021def64(struct Struct_ov025_021def64_3* battleScene, int action, int selector) {
    struct Struct_ov025_021def64_2 xNodes[16];
    struct Struct_ov025_021def64_2 zNodes[16];
    int combatantIndices[16];
    GameObject* combatants[16];
    GameState* gameState = GameState::GetInstance();
    int combatantCount = CollectObjectIndicesBySelector_ov000_021820bc(battleScene->pBattle_29c_, action, selector, (int)combatantIndices);
    if (combatantCount == 0) return;

    int placedCount = 0;
    int i;
    for (i = 0; i < combatantCount; i++) {
        combatants[placedCount] = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (combatants[placedCount] == NULL) continue;
        GameObject* placedCombatant = combatants[i];
        placedCombatant->obj3D_.position_ = func_02049c08((struct Struct_02049c08_2*)placedCombatant);
        SetFacingInstantly_02033874((struct Struct_02033834*)placedCombatant, 0);
        placedCount++;
    }
    combatantCount = placedCount;

    {
        int xGapIndex;
        int xGapSum;
        int xRadiusSum;
        struct Struct_ov025_021def64_2* firstXNode;
        struct Struct_ov025_021def64_2* nextXNode;
        fix32_t xGapScale;
        int xCursor;
        int xNodeRadius;
        int xGap;
        struct Struct_ov025_021def64_2* xNode;
        struct Struct_ov025_021def64_2* lastXNode;
        int xSpan;
        int xInsertIndex;
        for (i = 0; i < combatantCount; i++) {
            ResetSortedListNode_ov025_021df554(&xNodes[i]);
            GameObject* xCombatant = combatants[i];
            xNodes[i].coordinate_0_ = func_02049c08((struct Struct_02049c08_2*)xCombatant).x;
            xNodes[i].pCombatant_c_ = xCombatant;
        }
        firstXNode = &xNodes[0];
        for (xInsertIndex = 1; xInsertIndex < combatantCount; xInsertIndex++) {
            firstXNode = func_ov025_021df568(firstXNode, &xNodes[xInsertIndex]);
        }
        lastXNode = (struct Struct_ov025_021def64_2*)FindSortedListTail_ov025_021df5cc((struct Struct_ov025_021def64*)firstXNode);
        xSpan = (lastXNode->coordinate_0_ + lastXNode->pCombatant_c_->obj3D_.GetRadius() / 2) - (firstXNode->coordinate_0_ - firstXNode->pCombatant_c_->obj3D_.GetRadius() / 2);
        if (xSpan > 0x4000 && placedCount > 1) {
            int xGaps[16];
            xGapSum = 0;
            xRadiusSum = 0;
            xNode = firstXNode;
            xGapIndex = 0;
            for (; (nextXNode = xNode->pNext_8_) != NULL; xNode = xNode->pNext_8_) {
                xNodeRadius = xNode->pCombatant_c_->obj3D_.GetRadius();
                xGap = (nextXNode->coordinate_0_ - xNode->coordinate_0_) - (nextXNode->pCombatant_c_->obj3D_.GetRadius() / 2 + xNodeRadius / 2);
                xGaps[xGapIndex] = xGap;
                xGapSum += xGap;
                xGapIndex++;
            }
            for (xNode = firstXNode; xNode != NULL; xNode = xNode->pNext_8_) {
                xRadiusSum += xNode->pCombatant_c_->obj3D_.GetRadius();
            }
            xGapScale = 0;
            if (xRadiusSum < 0x4000 && xGapSum != 0) {
                xGapScale = fix32_Divide(0x4000 - xRadiusSum, xGapSum);
            }
            xGapIndex = 0;
            xNode = firstXNode;
            xGapSum = 0;
            while ((xNode = xNode->pNext_8_) != NULL) {
                xGaps[xGapIndex] = inline_02061c04_5(xGaps[xGapIndex], xGapScale);
                xGapSum += xGaps[xGapIndex];
                xGapIndex++;
            }
            xCursor = -((xRadiusSum + xGapSum) / 2);
            xGapIndex = 0;
            for (xNode = firstXNode; xNode != NULL; xNode = xNode->pNext_8_, xGapIndex++) {
                xCursor += xNode->pCombatant_c_->obj3D_.GetRadius() / 2;
                Vector3fix xSpreadPosition = xNode->pCombatant_c_->obj3D_.position_;
                xSpreadPosition.x = xCursor;
                xNode->coordinate_0_ = xCursor;
                xNode->pCombatant_c_->obj3D_.position_ = xSpreadPosition;
                xCursor += xNode->pCombatant_c_->obj3D_.GetRadius() / 2;
                xCursor += xGaps[xGapIndex];
            }
        } else {
            int xOffset = -((firstXNode->coordinate_0_ - firstXNode->pCombatant_c_->obj3D_.GetRadius() / 2) + xSpan / 2);
            for (; firstXNode != NULL; firstXNode = firstXNode->pNext_8_) {
                Vector3fix xShiftedPosition = firstXNode->pCombatant_c_->obj3D_.position_;
                xShiftedPosition.x += xOffset;
                firstXNode->pCombatant_c_->obj3D_.position_ = xShiftedPosition;
            }
        }
    }

    {
        int zGapIndex;
        int zGapSum;
        int zRadiusSum;
        struct Struct_ov025_021def64_2* firstZNode;
        struct Struct_ov025_021def64_2* lastZNode;
        int zSpan;
        struct Struct_ov025_021def64_2* nextZNode;
        fix32_t zGapScale;
        int zCursor;
        int zNodeRadius;
        int zGap;
        struct Struct_ov025_021def64_2* zNode;
        int zInsertIndex;
        for (i = 0; i < combatantCount; i++) {
            ResetSortedListNode_ov025_021df554(&zNodes[i]);
            GameObject* zCombatant = combatants[i];
            zNodes[i].coordinate_0_ = func_02049c08((struct Struct_02049c08_2*)zCombatant).z;
            zNodes[i].pCombatant_c_ = zCombatant;
        }
        firstZNode = &zNodes[0];
        for (zInsertIndex = 1; zInsertIndex < combatantCount; zInsertIndex++) {
            firstZNode = func_ov025_021df568(firstZNode, &zNodes[zInsertIndex]);
            for (struct Struct_ov025_021def64_2* walkedZNode = firstZNode; walkedZNode != NULL; walkedZNode = walkedZNode->pNext_8_) {
            }
        }
        lastZNode = (struct Struct_ov025_021def64_2*)FindSortedListTail_ov025_021df5cc((struct Struct_ov025_021def64*)firstZNode);
        zSpan = (lastZNode->coordinate_0_ + lastZNode->pCombatant_c_->obj3D_.GetRadius() / 2) - (firstZNode->coordinate_0_ - firstZNode->pCombatant_c_->obj3D_.GetRadius() / 2);
        if (zSpan > 0x4000 && placedCount > 1) {
            int zGaps[16];
            zGapSum = 0;
            zRadiusSum = 0;
            zNode = firstZNode;
            zGapIndex = 0;
            for (; (nextZNode = zNode->pNext_8_) != NULL; zNode = zNode->pNext_8_) {
                zNodeRadius = zNode->pCombatant_c_->obj3D_.GetRadius();
                zGap = (nextZNode->coordinate_0_ - zNode->coordinate_0_) - (nextZNode->pCombatant_c_->obj3D_.GetRadius() / 2 + zNodeRadius / 2);
                zGaps[zGapIndex] = zGap;
                zGapSum += zGap;
                zGapIndex++;
            }
            for (zNode = firstZNode; zNode != NULL; zNode = zNode->pNext_8_) {
                zRadiusSum += zNode->pCombatant_c_->obj3D_.GetRadius();
            }
            zGapScale = 0;
            if (zRadiusSum < 0x4000 && zGapSum != 0) {
                zGapScale = fix32_Divide(0x4000 - zRadiusSum, zGapSum);
            }
            zGapIndex = 0;
            zNode = firstZNode;
            zGapSum = 0;
            while ((zNode = zNode->pNext_8_) != NULL) {
                zGaps[zGapIndex] = inline_02061c04_5(zGaps[zGapIndex], zGapScale);
                zGapSum += zGaps[zGapIndex];
                zGapIndex++;
            }
            zCursor = -((zRadiusSum + zGapSum) / 2);
            zGapIndex = 0;
            for (zNode = firstZNode; zNode != NULL; zNode = zNode->pNext_8_) {
                zCursor += zNode->pCombatant_c_->obj3D_.GetRadius() / 2;
                Vector3fix zSpreadPosition = zNode->pCombatant_c_->obj3D_.position_;
                zSpreadPosition.z = zCursor;
                zNode->coordinate_0_ = zCursor;
                zNode->pCombatant_c_->obj3D_.position_ = zSpreadPosition;
                zCursor += zNode->pCombatant_c_->obj3D_.GetRadius() / 2;
                zCursor += zGaps[zGapIndex];
                zGapIndex++;
            }
        } else {
            int zOffset = -((firstZNode->coordinate_0_ - firstZNode->pCombatant_c_->obj3D_.GetRadius() / 2) + zSpan / 2);
            for (; firstZNode != NULL; firstZNode = firstZNode->pNext_8_) {
                Vector3fix zShiftedPosition = firstZNode->pCombatant_c_->obj3D_.position_;
                zShiftedPosition.z += zOffset;
                firstZNode->pCombatant_c_->obj3D_.position_ = zShiftedPosition;
            }
        }
    }
}
