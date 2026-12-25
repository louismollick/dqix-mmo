#include <globaldefs.h>
#include "NitroSDK/Memory.h"

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

struct Struct_ov016_0218e800_5 {
    virtual void inline_ov016_0218e800_7();
    virtual void inline_ov016_0218e800();
    virtual int inline_ov016_0218e800_2(int arg0);
    virtual int inline_ov016_0218e800_3(void* arg0, int arg1);
    virtual int inline_ov016_0218e800_4(void* arg0, int arg1);
    virtual int inline_ov016_0218e800_5();

    int inline_ov016_0218e800_6() { return unknown_8_; }

    int unknown_4_;
    int unknown_8_;
};

struct Struct_ov016_0218e800_3 {
    unsigned char unknown_0_[4];
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    unsigned char unknown_c_[0x30];
    void* unknown_3c_;
    void* unknown_40_;
    void* unknown_44_;
    unsigned char unknown_48_[0x454 - 0x48];
};

struct Struct_ov016_0218e800_4 {
    unsigned char unknown_0_[0x1cc];
    int unknown_1cc_;
    unsigned char unknown_1d0_[0x8c0 - 0x1d0];
    unsigned char unknown_8c0_[0xc34];
    int unknown_14f4_;
};

struct Struct_ov016_0218e800_6 {
    char unknown_0_[4];
    signed char unknown_4_;
    signed char unknown_5_;
    unsigned short unknown_6_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
    unsigned int unknown_14_;
    unsigned short unknown_18_;
    unsigned short unknown_1a_;
    unsigned int unknown_1c_;
    unsigned int unknown_20_;
    unsigned int unknown_24_;
    unsigned int unknown_28_;
    unsigned int unknown_2c_;
};

struct Struct_ov016_0218e800 {
    const unsigned char* unknown_0_;
    const unsigned char* unknown_4_;
    unsigned short* unknown_8_;
    unsigned int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    const unsigned char* unknown_18_;
};

struct Struct_ov016_0218e800_2 {
    Struct_ov016_0218e800_5* pReader_0_;
    Struct_ov016_0218e800_6 header_4_;
    Struct_ov016_0218e800_3* pDecodeContext_34_;
    int (*unknown_38_)(Struct_ov016_0218e800_3*);
    Struct_ov016_0218e800 colorConversion_3c_;
    Struct_ov016_0218e800_4* pAudioChannels_58_;
    unsigned char** pLumaBuffers_5c_;
    unsigned char** pChromaBuffers_60_;
    unsigned int* unknown_64_;
    unsigned char* unknown_68_;
    unsigned char* unknown_6c_;
    unsigned char* pFrameDataBuffers_70_[2];
    unsigned int frameDataSizes_78_[2];
    int frameDataOffsets_80_[2];
    unsigned int audioBlockCounts_88_[2];
    int frameDataBufferIndex_90_;
    void* unknown_94_;
    unsigned int loadedFrameCount_98_;
    unsigned int readFrameCount_9c_;
    unsigned int decodedFrameCount_a0_;
#if !defined(jpn)
    int unknown_a4_;
#endif
    unsigned int pictureBufferCount_a8_;
    unsigned int pictureBufferIndices_ac_[6];
    unsigned int frameReadIndex_c4_;
    unsigned char unknown_c8_[4];
    int unknown_cc_;
    int unknown_d0_;
    int startPosition_d4_;
};

extern "C" void* AllocateMovieMemory_ov016_0218bc8c(unsigned int);
extern "C" void* func_ov016_0218fcd4(void);
extern "C" void* func_ov016_0218fd50(void);
extern "C" void* func_ov016_0218fdc0(void);
extern "C" void* func_ov016_0218fe30(void);
extern "C" void func_020ca458(unsigned int arg0, void* arg1, unsigned int arg2);
extern unsigned char data_ov016_02191d78[];

// USA: func_ov016_0218e800
extern "C" ARM int func_ov016_0218e800(Struct_ov016_0218e800_2* arg0, Struct_ov016_0218e800_5* arg1, unsigned int arg2) {
    char var0[2];
    unsigned short var1;
    unsigned int var2;

    arg0->pReader_0_ = arg1;
    arg0->startPosition_d4_ = arg1->inline_ov016_0218e800_6();
    if (!arg0->pReader_0_->inline_ov016_0218e800_3(&arg0->header_4_, 0x30)) return 0;

    if (arg0->header_4_.unknown_0_[0] != 'M' || arg0->header_4_.unknown_0_[1] != 'O' || arg0->header_4_.unknown_0_[2] != 'D' ||
        arg0->header_4_.unknown_0_[3] != 'S' || arg0->header_4_.unknown_4_ != 'N' ||
        (arg0->header_4_.unknown_5_ != '2' && arg0->header_4_.unknown_5_ != '3') || arg0->header_4_.unknown_6_ != 10)
        return 0;

    if (arg0->header_4_.unknown_4_ == 'N' && arg0->header_4_.unknown_5_ == '3') {
        do {
            if (!arg0->pReader_0_->inline_ov016_0218e800_3(var0, 2)) return 0;
            if (!arg0->pReader_0_->inline_ov016_0218e800_3(&var1, 2)) return 0;
            if (!arg0->pReader_0_->inline_ov016_0218e800_2(arg0->pReader_0_->inline_ov016_0218e800_6() + var1 * 4)) return 0;
        } while (var0[0] != 'H' || var0[1] != 'E');
    }

    if (arg0->header_4_.unknown_18_ != 0 && arg0->header_4_.unknown_18_ != 1 && arg0->header_4_.unknown_18_ != 2
#if !defined(jpn)
        && arg0->header_4_.unknown_18_ != 3 && arg0->header_4_.unknown_18_ != 4
#endif
        )
        return 0;

    arg0->pDecodeContext_34_ = (Struct_ov016_0218e800_3*)AllocateMovieMemory_ov016_0218bc8c(sizeof(Struct_ov016_0218e800_3));
    func_020ca458(0, arg0->pDecodeContext_34_, sizeof(Struct_ov016_0218e800_3));
    arg0->unknown_38_ = (int (*)(Struct_ov016_0218e800_3*))func_ov016_0218fcd4();
    arg0->pDecodeContext_34_->unknown_3c_ = func_ov016_0218fd50();
    arg0->pDecodeContext_34_->unknown_40_ = data_ov016_02191d78;
    arg0->pDecodeContext_34_->unknown_44_ = (unsigned char*)func_ov016_0218fe30() + 0x40;
    arg0->colorConversion_3c_.unknown_10_ = arg0->header_4_.unknown_c_;
    arg0->colorConversion_3c_.unknown_14_ = arg0->header_4_.unknown_10_;
    arg0->colorConversion_3c_.unknown_18_ = (const unsigned char*)func_ov016_0218fdc0();
    arg0->pDecodeContext_34_->unknown_4_ = arg0->header_4_.unknown_c_;
    arg0->pDecodeContext_34_->unknown_8_ = arg0->header_4_.unknown_10_;

    if (arg0->header_4_.unknown_c_ > 0x100) return 0;
    if (arg2 < 6) return 0;

    arg0->pictureBufferCount_a8_ = arg2;
    arg0->pLumaBuffers_5c_ = (unsigned char**)AllocateMovieMemory_ov016_0218bc8c(arg2 * 4);
    if (!arg0->pLumaBuffers_5c_) return 0;
    arg0->pChromaBuffers_60_ = (unsigned char**)AllocateMovieMemory_ov016_0218bc8c(arg0->pictureBufferCount_a8_ * 4);
    if (!arg0->pChromaBuffers_60_) return 0;

    unsigned int var3;
    for (var3 = 0; var3 < arg0->pictureBufferCount_a8_; var3++) {
        arg0->pLumaBuffers_5c_[var3] = (unsigned char*)AllocateMovieMemory_ov016_0218bc8c(arg0->header_4_.unknown_10_ << 8);
        if (!arg0->pLumaBuffers_5c_[var3]) return 0;
        arg0->pChromaBuffers_60_[var3] = (unsigned char*)AllocateMovieMemory_ov016_0218bc8c((arg0->header_4_.unknown_10_ >> 1) << 8);
        if (!arg0->pChromaBuffers_60_[var3]) return 0;
        func_020ca458(0, arg0->pLumaBuffers_5c_[var3], arg0->header_4_.unknown_10_ << 8);
        VectorizedMemset(arg0->pChromaBuffers_60_[var3], 0x80, (arg0->header_4_.unknown_10_ >> 1) << 8);
    }

    arg0->unknown_64_ = (unsigned int*)AllocateMovieMemory_ov016_0218bc8c(arg0->pictureBufferCount_a8_ * 4);
    if (!arg0->unknown_64_) return 0;

    arg0->loadedFrameCount_98_ = 0;
    arg0->pictureBufferIndices_ac_[0] = 0;
    for (int var4 = 1; var4 < 6; var4++) {
        arg0->pictureBufferIndices_ac_[var4] = arg0->pictureBufferCount_a8_ - var4;
    }
    arg0->frameReadIndex_c4_ = 0;
    arg0->decodedFrameCount_a0_ = 0;
    arg0->readFrameCount_9c_ = 0;

    for (int var5 = 0; var5 < 2; var5++) {
        arg0->pFrameDataBuffers_70_[var5] = (unsigned char*)AllocateMovieMemory_ov016_0218bc8c(arg0->header_4_.unknown_20_ + 0x400);
        if (!arg0->pFrameDataBuffers_70_[var5]) return 0;
    }

    if (arg0->header_4_.unknown_18_ != 0) {
        arg0->pAudioChannels_58_ = (Struct_ov016_0218e800_4*)AllocateMovieMemory_ov016_0218bc8c(arg0->header_4_.unknown_1a_ * sizeof(Struct_ov016_0218e800_4));
        if (!arg0->pAudioChannels_58_) return 0;
        func_020ca458(0, arg0->pAudioChannels_58_, arg0->header_4_.unknown_1a_ * sizeof(Struct_ov016_0218e800_4));
    }

    int var6 = arg0->pReader_0_->inline_ov016_0218e800_6();
    arg0->pReader_0_->inline_ov016_0218e800_2(arg0->header_4_.unknown_28_ + arg0->startPosition_d4_);
    arg0->unknown_94_ = AllocateMovieMemory_ov016_0218bc8c(arg0->header_4_.unknown_2c_ << 3);
    if (!arg0->pReader_0_->inline_ov016_0218e800_3(arg0->unknown_94_, arg0->header_4_.unknown_2c_ << 3)) return 0;
    arg0->pReader_0_->inline_ov016_0218e800_2(var6);

    if (arg0->header_4_.unknown_18_ == 1) {
        int var7;
        int var8 = arg0->pReader_0_->inline_ov016_0218e800_6();
        arg0->pReader_0_->inline_ov016_0218e800_2(arg0->header_4_.unknown_24_ + arg0->startPosition_d4_);
        for (var7 = 0; var7 < arg0->header_4_.unknown_1a_; var7++) {
            if (!arg0->pReader_0_->inline_ov016_0218e800_3(arg0->pAudioChannels_58_[var7].unknown_8c0_, sizeof(arg0->pAudioChannels_58_[var7].unknown_8c0_))) return 0;
            arg0->pAudioChannels_58_[var7].unknown_14f4_ = 2;
        }
        arg0->pReader_0_->inline_ov016_0218e800_2(var8);
    } else if (arg0->header_4_.unknown_18_ == 2) {
        for (int var9 = 0; var9 < arg0->header_4_.unknown_1a_; var9++) {
            arg0->pAudioChannels_58_[var9].unknown_1cc_ = 2;
        }
    }

    arg0->pReader_0_->inline_ov016_0218e800_3(&var2, 4);
    arg0->frameDataSizes_78_[0] = var2 >> 14;
    arg0->audioBlockCounts_88_[0] = var2 & 0x3fff;
    arg0->frameDataOffsets_80_[0] = 0;
    arg0->pReader_0_->inline_ov016_0218e800_3(arg0->pFrameDataBuffers_70_[0], arg0->frameDataSizes_78_[0] + 4);
    arg0->frameDataBufferIndex_90_ = 1;
    return 1;
}
