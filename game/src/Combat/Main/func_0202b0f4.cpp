#include <globaldefs.h>

extern "C" void SaveAndDisableVCounterInterrupt_020d8654();
extern "C" void ResetLocalWirelessLink_0202dd28();
extern "C" int WaitForLocalWirelessLinkIdle_0202b1f4(int* wireless, int arg1);
extern "C" void ResetLocalWireless_0202aec0(void* wireless);
extern "C" void RestoreVCounterInterrupt_020d8694(void);
void SleepCurrentContext(unsigned int);
extern "C" int GetLocalWirelessLinkState_0202d6a8(void);
extern "C" void StopLocalWirelessLink_0202dd98(void);
extern "C" int ShutDownLocalWirelessLink_0202df10();

// USA: StopLocalWireless_0202b0f4
extern "C" ARM unsigned char StopLocalWireless_0202b0f4(int* wireless) {
    int status = 0;
    SaveAndDisableVCounterInterrupt_020d8654();
    if (*wireless != 0) {
        int waitCount = 0;
        while (GetLocalWirelessLinkState_0202d6a8() == 3) {
            waitCount++;
            if (waitCount > 5000) {
                ResetLocalWirelessLink_0202dd28();
                status = WaitForLocalWirelessLinkIdle_0202b1f4(wireless, 1);
                if (status == 3) {
                    ResetLocalWireless_0202aec0(wireless);
                    RestoreVCounterInterrupt_020d8694();
                    return (unsigned char)status;
                }
                break;
            }
            SleepCurrentContext(1);
        }

        StopLocalWirelessLink_0202dd98();
        status = WaitForLocalWirelessLinkIdle_0202b1f4(wireless, 1);
        if (status == 3) {
            ResetLocalWireless_0202aec0(wireless);
            RestoreVCounterInterrupt_020d8694();
            return (unsigned char)status;
        }
        if (status != 0) {
            ResetLocalWirelessLink_0202dd28();
            status = WaitForLocalWirelessLinkIdle_0202b1f4(wireless, 1);
            if (status == 3) {
                ResetLocalWireless_0202aec0(wireless);
                RestoreVCounterInterrupt_020d8694();
                return (unsigned char)status;
            }
        }
        ShutDownLocalWirelessLink_0202df10();
    }
    ResetLocalWireless_0202aec0(wireless);
    RestoreVCounterInterrupt_020d8694();
    return (unsigned char)status;
}
