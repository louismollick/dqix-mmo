#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void ClearQuestBit_020960cc(int questManager, unsigned char* questBits, int questId);

struct Struct_0209645c {
    unsigned int questId_0_0_ : 9;
    unsigned char unknown_2_[12];
};

struct Struct_0209645c_2 {
    unsigned char acceptedQuestCount_0_;
    unsigned char unknown_1_[3];
    Struct_0209645c acceptedQuests_4_[9];
};

// USA: RemoveAcceptedQuest_0209645c
extern "C" ARM int RemoveAcceptedQuest_0209645c(Struct_0209645c_2* questManager, int questId) {
    if (questId < 0 || questManager->acceptedQuestCount_0_ == 0) return 0;
    int i;
    for (i = 0; i < questManager->acceptedQuestCount_0_; i++) {
        if (questId == (int)questManager->acceptedQuests_4_[i].questId_0_0_) break;
    }
    if (i == questManager->acceptedQuestCount_0_) return 0;
    ClearQuestBit_020960cc((int)questManager, (unsigned char*)questManager + 0x4a8, questId);
    Struct_0209645c acceptedQuestsCopy[9];
    memset(acceptedQuestsCopy, 0, sizeof(acceptedQuestsCopy));
    memcpy(acceptedQuestsCopy, questManager->acceptedQuests_4_, 0x80);
    memcpy(&questManager->acceptedQuests_4_[i], &acceptedQuestsCopy[i + 1], (questManager->acceptedQuestCount_0_ - i) * 16);
    questManager->acceptedQuestCount_0_ = questManager->acceptedQuestCount_0_ - 1;
    return 1;
}
