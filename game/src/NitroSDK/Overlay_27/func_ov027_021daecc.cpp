#include <globaldefs.h>

extern "C" unsigned int func_ov027_021dd024(void);
extern "C" unsigned short func_ov027_021dd038(void);
extern "C" void func_ov027_021dae1c(void);
extern "C" int SetWirelessHostInfo_020d69cc(int callback, int hostInfo, int hostInfoSize, int gameId, unsigned short sessionId, unsigned char hostFlags);

struct Struct_ov027_021daecc {
    unsigned char unknown_0_[0x4b4];
    unsigned char unknown_4b4_;
    unsigned char unknown_4b5_[0x4bc - 0x4b5];
    Struct_ov027_021daecc* unknown_4bc_;
};

struct Struct_ov027_021dd940_5 {
    unsigned char unknown_0_[0x18];
    Struct_ov027_021daecc* pFirstHostInfo_18_;
    Struct_ov027_021daecc* pCurrentHostInfo_1c_;
    unsigned char unknown_20_[0x24 - 0x20];
    unsigned char unknown_24_;
    unsigned char unknown_25_;
    unsigned char consoleListRevision_26_;
};

extern Struct_ov027_021dd940_5 gMultibootHostInfoSender_ov027_021dd940;
extern int gMultibootHostInfoBuffer_ov027_021dd980;

// USA: func_ov027_021daecc
#pragma optimize_for_size off
extern "C" ARM int func_ov027_021daecc(void) {
    Struct_ov027_021daecc* var0 = gMultibootHostInfoSender_ov027_021dd940.pFirstHostInfo_18_;
    if (var0 == 0) {
        unsigned int var1 = func_ov027_021dd024();
        SetWirelessHostInfo_020d69cc(0, (int)&gMultibootHostInfoBuffer_ov027_021dd980, 0x70, var1, func_ov027_021dd038(), 8);
        return 0;
    }
    Struct_ov027_021daecc* var2 = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_;
    if (var2 == 0 || var2->unknown_4bc_ == 0) {
        var2 = *(Struct_ov027_021daecc* *)&gMultibootHostInfoSender_ov027_021dd940.pFirstHostInfo_18_;
    } else {
        var2 = var2->unknown_4bc_;
    }
    gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_ = var2;
    func_ov027_021dae1c();
    gMultibootHostInfoSender_ov027_021dd940.consoleListRevision_26_ = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_->unknown_4b4_;
    gMultibootHostInfoSender_ov027_021dd940.unknown_24_ = 2;
    return 1;
}
