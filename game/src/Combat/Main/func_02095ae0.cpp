#include <globaldefs.h>

struct FlagManager_0205faf4_3;
extern "C" int GetQuestState_0206e120(struct FlagManager_0205faf4_3* flagManager, int questId);

// USA: IsQuestNotYetAccepted_02095ae0
extern "C" ARM int IsQuestNotYetAccepted_02095ae0(struct FlagManager_0205faf4_3* flagManager, int questId) {
    int isNotYetAccepted = 1;
    int isStateMatched = (GetQuestState_0206e120(flagManager, questId) == 0);
    if (!isStateMatched) {
        isStateMatched = (GetQuestState_0206e120(flagManager, questId) == 1);
        if (!isStateMatched) {
            isNotYetAccepted = 0;
        }
    }
    return isNotYetAccepted;
}
