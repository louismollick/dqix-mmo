#ifndef COMBAT_WORK_RECORD_H
#define COMBAT_WORK_RECORD_H

struct NPCPlacement_0206bf2c {
    unsigned char npcId_0_;
    unsigned char unknown_1_;
    unsigned short zoneId_2_;
    unsigned char startStoryChapter_4_;
    unsigned char startStoryStep_5_;
    unsigned char startStorySubStep_6_;
    unsigned char endStoryChapter_7_;
    unsigned char endStoryStep_8_;
    unsigned char endStorySubStep_9_;
    unsigned char timeOfDayCondition_a_0_ : 2;
    unsigned char hasFlagConditions_a_2_ : 1;
    unsigned char unknown_a_3_ : 3;
    unsigned char hasQuestAndStoryRange_a_6_ : 1;
    unsigned char unknown_a_7_ : 1;
    unsigned char unknown_b_;
    unsigned int unknown_c_;
    union {
        unsigned char unknown_10_[0xc];
        int position_10_[3];
    };
    unsigned short angle_1c_;
    unsigned char animationIndex_1e_;
    unsigned char unknown_1f_;
    unsigned short unknown_20_;
    unsigned char unknown_22_[2];
    unsigned char unknown_24_[0x10];
    unsigned int unknown_34_;
    unsigned int unknown_38_;
    unsigned int unknown_3c_;
    unsigned int unknown_40_;
    unsigned short scriptOrder_44_;
    short questId_46_;
    unsigned char unknown_48_[0xc];
    unsigned int unknown_54_;
    unsigned int unknown_58_;
    unsigned int unknown_5c_;
    unsigned int unknown_60_;
    NPCPlacement_0206bf2c *pPrevious_64_;
    NPCPlacement_0206bf2c *pNext_68_;
    NPCPlacement_0206bf2c *pPreviousForNPC_6c_;
    NPCPlacement_0206bf2c *pNextForNPC_70_;
};

extern "C" void InitNPCPlacement_0206bf2c(NPCPlacement_0206bf2c *placement);
extern "C" void AddNPCPlacement_0206db48(void *placementList, NPCPlacement_0206bf2c *placement);

#endif
