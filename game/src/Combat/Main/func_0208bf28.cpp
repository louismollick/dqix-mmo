#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


struct QuestDisplay_02065990_2 {
    char unknown_0_[0xbc];
    int loadTaskId_bc_;              // 0xbc
    char unknown_c0_[0x12];         // 0xc0..0xd1
    short questNumber_d2_;          // 0xd2
    char unknown_d4_[2];            // 0xd4..0xd5
    unsigned char loadStep_d6_;  // 0xd6
    char unknown_d7_[3];            // 0xd7..0xd9
    unsigned short displayFlags_da_; // 0xda
    char unknown_dc_[1];            // 0xdc
    unsigned char isExtraQuest_dd_;  // 0xdd
};

// USA: ReloadQuestDisplay_0208bf28
extern "C" ARM void ReloadQuestDisplay_0208bf28(struct QuestDisplay_02065990_2* display, int questNumber, unsigned char isExtraQuest) {
    if (questNumber < 0) return;
    display->questNumber_d2_ = questNumber;
    display->isExtraQuest_dd_ = isExtraQuest;
    if (display->loadTaskId_bc_ >= 0) {
        int backgroundLoader = (int)BackgroundLoader::GetInstance();
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(display->loadTaskId_bc_));
        display->loadTaskId_bc_ = -1;
    }
    display->displayFlags_da_ |= 0x20;
    display->loadStep_d6_ = 0;
}
