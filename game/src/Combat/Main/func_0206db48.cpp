#include <globaldefs.h>

#include "Combat/NodeLookup.h"
#include "Combat/WorkRecord.h"

// USA: AddNPCPlacement_0206db48
extern "C" ARM void AddNPCPlacement_0206db48(void *placementList, NPCPlacement_0206bf2c *placement) {
    NPCPlacement_0206bf2c *otherPlacement = (NPCPlacement_0206bf2c *) FindNPCPlacement_0206db20(placementList, placement->npcId_0_);
    int rank;
    if (placement->hasFlagConditions_a_2_) {
        rank = 0;
    } else if (placement->hasQuestAndStoryRange_a_6_) {
        rank = 1;
    } else if (placement->questId_46_ >= 0) {
        rank = 2;
    } else if (placement->startStoryStep_5_ && !placement->endStoryStep_8_) {
        rank = 3;
    } else if (placement->endStoryStep_8_) {
        rank = 4;
    } else {
        rank = 5;
    }
    if (otherPlacement != 0) {
        while (otherPlacement != 0) {
            int otherRank;
            if (otherPlacement->hasFlagConditions_a_2_) {
                otherRank = 0;
            } else if (otherPlacement->hasQuestAndStoryRange_a_6_) {
                otherRank = 1;
            } else if (otherPlacement->questId_46_ >= 0) {
                otherRank = 2;
            } else if (otherPlacement->startStoryStep_5_ && !otherPlacement->endStoryStep_8_) {
                otherRank = 3;
            } else if (otherPlacement->endStoryStep_8_) {
                otherRank = 4;
            } else {
                otherRank = 5;
            }
            bool isBefore = false;
            if (rank < otherRank) {
                isBefore = true;
            } else if (rank == otherRank) {
                if (rank == 4 || rank == 1) {
                    int storyStart      = placement->startStoryChapter_4_ * 1000 + placement->startStoryStep_5_ * 10 + placement->startStorySubStep_6_;
                    int otherStoryStart = otherPlacement->startStoryChapter_4_ * 1000 + otherPlacement->startStoryStep_5_ * 10 + otherPlacement->startStorySubStep_6_;
                    if (storyStart == otherStoryStart && placement->scriptOrder_44_ < otherPlacement->scriptOrder_44_) {
                        isBefore = true;
                    } else if (storyStart < otherStoryStart) {
                        isBefore = true;
                    }
                } else if (placement->scriptOrder_44_ < otherPlacement->scriptOrder_44_) {
                    isBefore = true;
                }
            }
            if (isBefore) {
                break;
            }
            otherPlacement = otherPlacement->pNextForNPC_70_;
        }
        if (otherPlacement == 0) {
            return;
        }
        if (otherPlacement->pPreviousForNPC_6c_ == 0) {
            if (otherPlacement->pPrevious_64_ != 0) {
                otherPlacement->pPrevious_64_->pNext_68_ = placement;
            }
            if (otherPlacement->pNext_68_ != 0) {
                otherPlacement->pNext_68_->pPrevious_64_ = placement;
            }
            placement->pPrevious_64_ = otherPlacement->pPrevious_64_;
            placement->pNext_68_ = otherPlacement->pNext_68_;
            otherPlacement->pPrevious_64_   = 0;
            otherPlacement->pNext_68_   = 0;
            if (placement->pPrevious_64_ == 0) {
                *(NPCPlacement_0206bf2c **) placementList = placement;
            }
        }
        if (otherPlacement->pPreviousForNPC_6c_ != 0) {
            otherPlacement->pPreviousForNPC_6c_->pNextForNPC_70_ = placement;
        }
        placement->pPreviousForNPC_6c_ = otherPlacement->pPreviousForNPC_6c_;
        placement->pNextForNPC_70_ = otherPlacement;
        otherPlacement->pPreviousForNPC_6c_   = placement;
    } else {
        if (*(NPCPlacement_0206bf2c **) placementList != 0) {
            (*(NPCPlacement_0206bf2c **) placementList)->pPrevious_64_ = placement;
        }
        placement->pNext_68_            = *(NPCPlacement_0206bf2c **) placementList;
        *(NPCPlacement_0206bf2c **) placementList = placement;
    }
}
