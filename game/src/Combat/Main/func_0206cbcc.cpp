#include <globaldefs.h>
#include "Resource/Script.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Combat/WorkRecord.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct FlagManager_0205faf4_3;
struct Struct_0205faf4_4;
struct FlagManager_0205faf4_13;
extern "C" int GetQuestState_0206e120(FlagManager_0205faf4_3*, int);
extern "C" int IsQuestMarkedCancelled_0206e260(Struct_0205faf4_4*, int);
extern "C" int IsQuestUnlocked_0206e2dc(FlagManager_0205faf4_13*, int);
extern "C" FlagManager_0205faf4_3* func_0205ec34();
extern "C" void RemoveNPCPlacement_0206dd68(void*, int);
struct Struct_02108cec {
    int unknown_0_;
    short questStoryPlacementQuestId_4_;
    short npcId_6_;
    short questPlacementQuestId_8_;
    unsigned short placementCount_a_;
    unsigned short unknown_c_;
    unsigned short unknown_e_;
    void* pPlacementList_10_;
    SafeAllocator* pAllocator_14_;
};
extern Struct_02108cec gNPCPlacementParseState_02108cec;
static inline int inline_0206cbcc(FlagManager_0205faf4_3* arg0, int arg1, int arg2) {
    return GetQuestState_0206e120(arg0, arg1) == arg2;
}

// USA: RunQuestNPCPlacementCommand_0206cbcc
extern "C" ARM int RunQuestNPCPlacementCommand_0206cbcc(Script::Parameter* params, int numParams) {
    gNPCPlacementParseState_02108cec.placementCount_a_++;
    FlagManager_0205faf4_3* flagManager;
    int questId = params[0].ToInt();
    int questCondition = params[1].ToInt();
    int timeOfDayCondition = params[2].ToInt();
    int zoneId = params[3].ToInt();
    int npcId = params[4].ToInt();
    if (gNPCPlacementParseState_02108cec.npcId_6_ != npcId) {
        gNPCPlacementParseState_02108cec.npcId_6_ = npcId;
        gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ = -1;
        gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ = -1;
    }
    if (gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ > 0) return 1;
    flagManager = func_0205ec34();
    if (gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ != questId && gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ > -1 &&
        !inline_0206cbcc(flagManager, questId, 1) && !inline_0206cbcc(flagManager, questId, 2) &&
        inline_0206cbcc(flagManager, gNPCPlacementParseState_02108cec.questPlacementQuestId_8_, 3) && inline_0206cbcc(flagManager, questId, 3)) {
        if (gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ > questId) return 1;
    }
    switch (questCondition) {
    case -1: if (!inline_0206cbcc(flagManager, questId, 0)) return 1; break;
    case 3: if (!inline_0206cbcc(flagManager, questId, 1)) return 1; break;
    case 0: if (!inline_0206cbcc(flagManager, questId, 2)) return 1; break;
    case 1: if (!IsQuestMarkedCancelled_0206e260((Struct_0205faf4_4*)flagManager, questId)) return 1; break;
    case 2: if (!inline_0206cbcc(flagManager, questId, 3)) return 1; break;
    case 4: if (!IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)flagManager, questId) || !inline_0206cbcc(flagManager, questId, 0)) return 1; break;
    }
    GameState* gameState = GameState::GetInstance();
    if (timeOfDayCondition == 1) { if (gameState->IsMorningDayOrEvening()) return 1; }
    else if (timeOfDayCondition == 0) { if (!gameState->IsMorningDayOrEvening()) return 1; }
    if (zoneId != gNPCPlacementParseState_02108cec.unknown_c_) {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, npcId);
        return 1;
    }
    NPCPlacement_0206bf2c* placement = (NPCPlacement_0206bf2c*)gNPCPlacementParseState_02108cec.pAllocator_14_->Allocate(0x78);
    if (!placement) return 0;
    InitNPCPlacement_0206bf2c(placement);
    placement->questId_46_ = questId;
    placement->timeOfDayCondition_a_0_ = (unsigned char)timeOfDayCondition;
    placement->zoneId_2_ = zoneId;
    placement->npcId_0_ = npcId;
    if (numParams < 6) {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, npcId);
        gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ = questId;
        return 1;
    }
    Script::Parameter* angleParam = params[5].ToVec3fix((Vector3fix*)placement->position_10_);
    placement->angle_1c_ = (int)(4096.0f * angleParam->ToFloat());
    if (numParams > 9) placement->animationIndex_1e_ = angleParam[1].ToInt();
    placement->scriptOrder_44_ = gNPCPlacementParseState_02108cec.placementCount_a_;
    AddNPCPlacement_0206db48(gNPCPlacementParseState_02108cec.pPlacementList_10_, placement);
    gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ = questId;
    return 1;
}
