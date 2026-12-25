#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct FlagManager_0205faf4_3 {
    unsigned char unknown_0_[0x2CC];
    unsigned char questStates_2cc_[1];
};

extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendFlagManagerChange_ov017_021d0924(unsigned char changeType, unsigned char slot, unsigned short index, unsigned short value);

// USA: SetQuestState_0206e164
extern "C" ARM void SetQuestState_0206e164(struct FlagManager_0205faf4_3* flagManager, int questId, int state) {
    if (questId >= 0xCC || questId < 0) {
        return;
    }
    int byteIndex = questId / 2;
    if (questId % 2) {
        unsigned char highNibble = flagManager->questStates_2cc_[byteIndex] >> 4;
        highNibble = (highNibble & 0xc) | state;
        flagManager->questStates_2cc_[byteIndex] &= 0xf;
        flagManager->questStates_2cc_[byteIndex] |= highNibble << 4;
    } else {
        unsigned char lowNibble = flagManager->questStates_2cc_[byteIndex] & 0xf;
        lowNibble = (lowNibble & 0xc) | state;
        flagManager->questStates_2cc_[byteIndex] &= 0xf0;
        flagManager->questStates_2cc_[byteIndex] |= lowNibble;
    }
    if (IsNotLocalWirelessGuest_0202c508(func_0202ae18()) == 0) {
        return;
    }
    if (questId < 0xAE) {
        return;
    }
    SendFlagManagerChange_ov017_021d0924(7, 0, questId, state);
}
