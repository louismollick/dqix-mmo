#include <globaldefs.h>
#if defined(jpn)
enum { Enum_0202b000_1342 = 0x753e - 0x6fc0 };
#else
enum { Enum_0202b000_1342 = 0x74fe - 0x6fc0 };
#endif
#include "GameState/GameState.h"
#include "NitroSDK/ProcessorContext.h"

struct PlayerId_0202b000 { unsigned char bytes_0_[6]; };
struct LocalWireless_0202b000_2 {
    int state_0_;
    unsigned short sessionId_4_;
    char unknown_6_[0x102c - 6];
    PlayerId_0202b000 playerId_102c_;
};
extern "C" void ResetLocalWireless_0202aec0(LocalWireless_0202b000_2*);
extern "C" void SaveAndDisableVCounterInterrupt_020d8654();
extern "C" int GetNextClockSeededSequenceNumber_020d4dd4();
extern "C" int func_0202d9e0();
extern "C" int SetWirelessNotificationCallback_020d472c(void*);
extern "C" void func_0202d688(int);
extern "C" int WaitForLocalWirelessLinkIdle_0202b1f4(LocalWireless_0202b000_2*, int);
extern "C" void ResetLocalWirelessLink_0202dd28();
extern "C" int func_020d5974(void*, int, int);
extern "C" void RestoreVCounterInterrupt_020d8694();
extern "C" void func_0202ae30(void*);

// USA: StartLocalWireless_0202b000
extern "C" ARM unsigned char StartLocalWireless_0202b000(LocalWireless_0202b000_2* wireless) {
    ResetLocalWireless_0202aec0(wireless);
    SaveAndDisableVCounterInterrupt_020d8654();
    wireless->sessionId_4_ = GetNextClockSeededSequenceNumber_020d4dd4();
    int waitCount = 0;
    while (!func_0202d9e0()) {
        waitCount++;
        if (waitCount > 5000) break;
        SleepCurrentContext(1);
    }
    SetWirelessNotificationCallback_020d472c((void*)func_0202ae30);
    func_0202d688(0x785);
    wireless->state_0_ = 1;
    int status = WaitForLocalWirelessLinkIdle_0202b1f4(wireless, 1);
    if (status) {
        ResetLocalWirelessLink_0202dd28();
        WaitForLocalWirelessLinkIdle_0202b1f4(wireless, 1);
    }
    func_020d5974(0, 255, 235);
    GameState* gameState = GameState::GetInstance();
    PlayerId_0202b000 playerId = *(PlayerId_0202b000*)&gameState->unk_6fc0[Enum_0202b000_1342];
    wireless->playerId_102c_ = playerId;
    RestoreVCounterInterrupt_020d8694();
    return status;
}
