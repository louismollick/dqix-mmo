#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;
extern "C" unsigned short GetWirelessChannelMask_020d4aa8();
extern "C" void SetLocalWirelessLinkError_0202c848(int);
extern "C" int func_020d6b34(int, short, short, unsigned short, unsigned short);
extern "C" void func_0202d840(void*);

// USA: MeasureNextWirelessChannel_0202d788
extern "C" ARM int MeasureNextWirelessChannel_0202d788(unsigned short firstChannel) {
    int channelMask;
    unsigned short channel;

    channelMask = GetWirelessChannelMask_020d4aa8();
    if (channelMask == 0x8000) {
        SetLocalWirelessLinkError_0202c848(3);
        *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 9;
        return 3;
    }
    if (channelMask == 0) {
        SetLocalWirelessLinkError_0202c848(0x16);
        *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 9;
        return 0x18;
    }
    channel = firstChannel;
    while (!(channelMask & (1 << (channel - 1)))) {
        channel = channel + 1;
        if (channel > 0x10) {
            return 0x18;
        }
    }
    return (unsigned short)func_020d6b34((int)&func_0202d840, 3, 0x11, channel, 0x1e);
}
