#include <globaldefs.h>

struct Struct_0205faf4_8;
struct QuestManager_0205faf4_7;
extern "C" struct Struct_0205faf4_8* FindAcceptedQuest_02096134(struct QuestManager_0205faf4_7* questManager, int questId);

struct Struct_0209618c {
    unsigned int unknown_0_0_ : 11;
    unsigned int stage_1_3_ : 3;
    unsigned int unknown_1_6_ : 18;
};

// USA: GetAcceptedQuestStage_0209618c
extern "C" ARM unsigned char GetAcceptedQuestStage_0209618c(struct QuestManager_0205faf4_7* questManager, int questId) {
    struct Struct_0205faf4_8* acceptedQuest = FindAcceptedQuest_02096134(questManager, questId);
    if (acceptedQuest != NULL) {
        return ((struct Struct_0209618c*)acceptedQuest)->stage_1_3_;
    }
    return 0;
}
