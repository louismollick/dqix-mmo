#include <globaldefs.h>
#include "Resource/Script.h"
#include "GameState/GameState.h"
#include "Combat/WorkRecord.h"
#include "Combat/NodeLookup.h"
#include "Memory/SafeAllocator.h"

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
static inline int inline_0206cf58(FlagManager_0205faf4_3* arg0, int arg1, int arg2)
{
    return GetQuestState_0206e120(arg0, arg1) == arg2;
}
struct Struct_02108cec_5
{
    unsigned char storySubStep_0_;
    unsigned char storyStep_1_;
    unsigned char storyChapter_2_;
    char unknown_3_;
    short questStoryPlacementQuestId_4_;
    short npcId_6_;
    short questPlacementQuestId_8_;
    unsigned short placementCount_a_;
    unsigned short zoneId_c_;
    char unknown_e_[2];
    void* pPlacementList_10_;
    SafeAllocator* pAllocator_14_;
};
extern Struct_02108cec_5 gNPCPlacementParseState_02108cec;

// USA: RunQuestStoryNPCPlacementCommand_0206cf58
extern "C" ARM int RunQuestStoryNPCPlacementCommand_0206cf58(Script::Parameter* params, int numParams)
{
    FlagManager_0205faf4_3* flagManager;
    NPCPlacement_0206bf2c* placement;
    gNPCPlacementParseState_02108cec.placementCount_a_++;
    int questId = params[0].ToInt();
    int questCondition = params[1].ToInt();
    int startStoryChapter = params[2].ToInt();
    int startStoryStep = params[3].ToInt();
    int startStorySubStep = params[4].ToInt();
    int endStoryChapter = params[5].ToInt();
    int endStoryStep = params[6].ToInt();
    int endStorySubStep = params[7].ToInt();
    int timeOfDayCondition = params[8].ToInt();
    int zoneId = params[9].ToInt();
    int npcId = params[10].ToInt();
    if (gNPCPlacementParseState_02108cec.npcId_6_ != npcId)
    {
        gNPCPlacementParseState_02108cec.npcId_6_ = npcId;
        gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ = -1;
        gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ = -1;
    }
    flagManager = func_0205ec34();
    if (gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ != questId && gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ > -1)
    {
        if (inline_0206cf58(flagManager, questId, 1) || inline_0206cf58(flagManager, questId, 2))
        {
        }
        else if (inline_0206cf58(flagManager, gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_, 3) && inline_0206cf58(flagManager, questId, 3))
        {
            if (gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ > questId)
                return 1;
        }
    }
    switch (questCondition)
    {
    case -1:
        if (!inline_0206cf58(flagManager, questId, 0)) return 1;
        break;
    case 3:
        if (!inline_0206cf58(flagManager, questId, 1)) return 1;
        break;
    case 0:
        if (!inline_0206cf58(flagManager, questId, 2)) return 1;
        break;
    case 1:
        if (!IsQuestMarkedCancelled_0206e260((Struct_0205faf4_4*)flagManager, questId)) return 1;
        break;
    case 2:
        if (!inline_0206cf58(flagManager, questId, 3)) return 1;
        break;
    case 4:
        if (IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)flagManager, questId) && inline_0206cf58(flagManager, questId, 0))
        {
        }
        else return 1;
        break;
    }
    int endStoryProgress = endStorySubStep + (endStoryChapter * 1000 + endStoryStep * 10);
    int storyProgress = gNPCPlacementParseState_02108cec.storySubStep_0_ + (gNPCPlacementParseState_02108cec.storyChapter_2_ * 1000 + (short)gNPCPlacementParseState_02108cec.storyStep_1_ * (short)10);
    int startStoryProgress = startStorySubStep + (startStoryChapter * 1000 + startStoryStep * 10);
    if (storyProgress < startStoryProgress || endStoryProgress < storyProgress)
        return 1;
    GameState* gameState = GameState::GetInstance();
    if (timeOfDayCondition == 1)
    {
        if (gameState->IsMorningDayOrEvening())
            return 1;
    }
    else if (timeOfDayCondition == 0)
    {
        if (!gameState->IsMorningDayOrEvening())
            return 1;
    }
    if (zoneId != gNPCPlacementParseState_02108cec.zoneId_c_)
    {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, npcId);
        return 1;
    }
    placement = (NPCPlacement_0206bf2c*)gNPCPlacementParseState_02108cec.pAllocator_14_->Allocate(0x78);
    if (placement == NULL)
        return 0;
    InitNPCPlacement_0206bf2c(placement);
    placement->questId_46_ = questId;
    placement->startStoryChapter_4_ = startStoryChapter;
    placement->startStoryStep_5_ = startStoryStep;
    placement->startStorySubStep_6_ = startStorySubStep;
    placement->endStoryChapter_7_ = endStoryChapter;
    placement->endStoryStep_8_ = endStoryStep;
    placement->endStorySubStep_9_ = endStorySubStep;
    placement->timeOfDayCondition_a_0_ = (unsigned char)timeOfDayCondition;
    placement->zoneId_2_ = zoneId;
    placement->npcId_0_ = npcId;
    if (gNPCPlacementParseState_02108cec.npcId_6_ != npcId)
        gNPCPlacementParseState_02108cec.npcId_6_ = npcId;
    if (numParams < 12)
    {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, npcId);
        gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ = questId;
        return 1;
    }
    Script::Parameter* angleParam = params[11].ToVec3fix((Vector3fix*)placement->position_10_);
    placement->angle_1c_ = (int)(4096.0f * angleParam->ToFloat());
    if (numParams > 15)
        placement->animationIndex_1e_ = angleParam[1].ToInt();
    placement->scriptOrder_44_ = gNPCPlacementParseState_02108cec.placementCount_a_;
    placement->hasQuestAndStoryRange_a_6_ = 1;
    AddNPCPlacement_0206db48(gNPCPlacementParseState_02108cec.pPlacementList_10_, placement);
    gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ = questId;
    return 1;
}
