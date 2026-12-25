#include <globaldefs.h>

struct Struct_ov027_021dd940_6 {
    unsigned char unknown_0_[0x1c];
    void* pCurrentHostInfo_1c_;
    void* pChunkData_20_;
    unsigned char unknown_24_;
    unsigned char unknown_25_[0x28 - 0x25];
    unsigned char chunkCount_28_;
};

extern Struct_ov027_021dd940_6 gMultibootHostInfoSender_ov027_021dd940;

// USA: func_ov027_021daf6c
extern "C" ARM void func_ov027_021daf6c(void) {
    if (gMultibootHostInfoSender_ov027_021dd940.unknown_24_ != 2) return;
    void* var0 = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_;
    switch (*((unsigned char*)var0 + 0x4b2)) {
        case 0:
            gMultibootHostInfoSender_ov027_021dd940.chunkCount_28_ = 9;
            gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_ = var0;
            break;
        default:
            gMultibootHostInfoSender_ov027_021dd940.chunkCount_28_ = 4;
            gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_ = (char*)var0 + 0x220;
            break;
    }
    gMultibootHostInfoSender_ov027_021dd940.unknown_24_ = 3;
}
