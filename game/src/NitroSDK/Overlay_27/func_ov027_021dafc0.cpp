#include <globaldefs.h>

#if defined(jpn)
#define func_020ca390 func_020cbe5c
#endif



extern "C" void func_020ca390(int arg0, void* arg1, unsigned int arg2);
extern "C" int Memcpy16Bit_020ca3b8(int src, int dst, int nBytes);
extern "C" unsigned short func_ov027_021dab38(unsigned short* arg0, int arg1);
extern "C" int SetWirelessHostInfo_020d69cc(int callback, int hostInfo, int hostInfoSize, int gameId, unsigned short sessionId, unsigned char hostFlags);

struct Struct_ov027_021dd940_7 {
    unsigned char unknown_0_[0x1c];
    unsigned char* pCurrentHostInfo_1c_;
    unsigned char* pChunkData_20_;
    unsigned char unknown_24_;
    unsigned char unknown_25_[0x26 - 0x25];
    unsigned char consoleListRevision_26_;
    unsigned char chunkIndex_27_;
    unsigned char chunkCount_28_;
    unsigned char nextSequenceNumber_29_;
    unsigned char unknown_2a_[0x40 - 0x2a];
    unsigned int unknown_40_;
    unsigned char unknown_44_0_:2;
    unsigned char unknown_44_2_:6;
    unsigned char unknown_45_;
    unsigned char consoleListRevision_46_;
    unsigned char sequenceNumber_47_;
    unsigned short checksum_48_;
    unsigned char chunkIndex_4a_;
    unsigned char unknown_4b_;
    unsigned char chunkSize_4c_;
};

extern Struct_ov027_021dd940_7 gMultibootHostInfoSender_ov027_021dd940;
extern int gMultibootHostInfoBuffer_ov027_021dd980;
extern unsigned short data_ov027_021dd988;
extern unsigned char data_ov027_021dd98e;

#pragma opt_common_subs off
#pragma optimize_for_size off
// USA: func_ov027_021dafc0
extern "C" ARM int func_ov027_021dafc0(int arg0, unsigned short arg1, int arg2) {
    unsigned char* var0 = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_ + 0x358;
    if (gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_ + 0x62 <= var0) {
        gMultibootHostInfoSender_ov027_021dd940.chunkSize_4c_ = 0x62;
    } else {
        gMultibootHostInfoSender_ov027_021dd940.chunkSize_4c_ = var0 - gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_;
        {
            unsigned int var1 = gMultibootHostInfoSender_ov027_021dd940.chunkSize_4c_;
            func_020ca390(0, &data_ov027_021dd98e + var1, 0x62 - var1);
        }
    }

    Memcpy16Bit_020ca3b8((int)gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_, (int)&data_ov027_021dd98e, gMultibootHostInfoSender_ov027_021dd940.chunkSize_4c_);

    gMultibootHostInfoSender_ov027_021dd940.chunkIndex_4a_ = gMultibootHostInfoSender_ov027_021dd940.chunkIndex_27_;
    gMultibootHostInfoSender_ov027_021dd940.unknown_4b_ = gMultibootHostInfoSender_ov027_021dd940.chunkCount_28_;
    gMultibootHostInfoSender_ov027_021dd940.unknown_44_0_ = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_[0x4b2];
    gMultibootHostInfoSender_ov027_021dd940.unknown_45_ = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_[0x4b3];
    gMultibootHostInfoSender_ov027_021dd940.consoleListRevision_46_ = gMultibootHostInfoSender_ov027_021dd940.consoleListRevision_26_;
    gMultibootHostInfoSender_ov027_021dd940.unknown_40_ = *(unsigned int*)(gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_ + 0x4b8);
    gMultibootHostInfoSender_ov027_021dd940.unknown_44_2_ = gMultibootHostInfoSender_ov027_021dd940.pCurrentHostInfo_1c_[0x4b5];
    gMultibootHostInfoSender_ov027_021dd940.sequenceNumber_47_ = gMultibootHostInfoSender_ov027_021dd940.nextSequenceNumber_29_++;
    gMultibootHostInfoSender_ov027_021dd940.checksum_48_ = 0;
    gMultibootHostInfoSender_ov027_021dd940.checksum_48_ = func_ov027_021dab38(&data_ov027_021dd988, 0x68);

    gMultibootHostInfoSender_ov027_021dd940.chunkIndex_27_ = gMultibootHostInfoSender_ov027_021dd940.chunkIndex_27_ + 1;
    if (gMultibootHostInfoSender_ov027_021dd940.chunkIndex_27_ < gMultibootHostInfoSender_ov027_021dd940.chunkCount_28_) {
        gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_ = gMultibootHostInfoSender_ov027_021dd940.pChunkData_20_ + 0x62;
    } else {
        gMultibootHostInfoSender_ov027_021dd940.unknown_24_ = 4;
    }

    return SetWirelessHostInfo_020d69cc(0, (int)&gMultibootHostInfoBuffer_ov027_021dd980, 0x70, arg0, arg1, (arg2 | 3) & 0xff);
}
