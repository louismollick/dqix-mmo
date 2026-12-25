#include <globaldefs.h>

struct QuestManager_02065990_3 { unsigned char unknown_0_[0xac]; unsigned char unknown_ac_[0xcc]; };

// USA: GetQuestIdByNumber_020965ac
extern "C" ARM unsigned char GetQuestIdByNumber_020965ac(QuestManager_02065990_3* questManager, unsigned char questNumber) {
    if (questNumber < 0xcc) {
        return questManager->unknown_ac_[questNumber];
    }
    return 0xff;
}
