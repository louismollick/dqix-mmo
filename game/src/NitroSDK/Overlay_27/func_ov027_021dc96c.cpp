#include <globaldefs.h>

extern "C" unsigned int func_ov027_021dcee8(unsigned int arg0);
extern "C" int StartWirelessDriver_020d4f7c(int wirelessDriver, int callback, int dmaChannel);
extern "C" void* SetWirelessNotificationCallback_020d472c(void* callback);
extern "C" void BeginMultibootWirelessSetup_ov027_021db490(void);

struct Struct_ov027_021e33e0_8 {
    unsigned short dmaChannel_0_;
    unsigned char unknown_2_[4 - 2];
    unsigned int pWirelessDriver_4_;
    char* pWirelessWork_8_;
    char* pMultibootParent_c_;
};

extern Struct_ov027_021e33e0_8 gMultibootWireless_ov027_021e33e0;

// USA: func_ov027_021dc96c
extern "C" ARM int func_ov027_021dc96c(void) {
    *(unsigned short*)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x500 + 0x28) = 0;
    *(unsigned short*)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x500 + 0x2a) = 0;
    *(unsigned short*)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x500 + 0x26) = 0;
    *(unsigned short*)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x500 + 0x48) = 0;
    func_ov027_021dcee8(0xa);

    if (*(int*)(gMultibootWireless_ov027_021e33e0.pMultibootParent_c_ + 0x1000 + 0x320) == 0) {
        int var0;
        do {
            var0 = StartWirelessDriver_020d4f7c(gMultibootWireless_ov027_021e33e0.pWirelessDriver_4_, *(int*)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x508), gMultibootWireless_ov027_021e33e0.dmaChannel_0_);
        } while (var0 == 4);
        if (var0 != 2) return 8;
        void* var1 = *(void**)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x508);
        SetWirelessNotificationCallback_020d472c(var1);
        gMultibootWireless_ov027_021e33e0.pWirelessWork_8_[0x50d] = 1;
        return 0;
    }

    void* var2 = *(void**)(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_ + 0x508);
    SetWirelessNotificationCallback_020d472c(var2);
    gMultibootWireless_ov027_021e33e0.pWirelessWork_8_[0x50d] = 1;
    BeginMultibootWirelessSetup_ov027_021db490();
    return 0;
}
