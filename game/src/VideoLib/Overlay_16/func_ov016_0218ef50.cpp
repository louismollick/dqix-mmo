#include <globaldefs.h>

struct Struct_ov016_0218ef50 {
    int unknown_0_;
    char unknown_4_[8];
    int unknown_c_[6];
    int unknown_24_[6];
};

struct Struct_ov016_0218e6c0 {
    virtual void inline_ov016_0218e6c0();
    virtual void inline_ov016_0218e6c0_2();
    virtual void inline_ov016_0218e6c0_3();
    virtual void inline_ov016_0218e6c0_4();
    virtual int inline_ov016_0218ef50(unsigned int arg0, unsigned int arg1);
    virtual void inline_ov016_0218ef50_2();
};

struct Struct_ov016_0218ef50_2 {
    Struct_ov016_0218e6c0* pReader_0_;
    char unknown_4_[8];
    unsigned int frameCount_c_;
    char unknown_10_[0xe];
    unsigned short audioChannelCount_1e_;
    char unknown_20_[0x14];
    Struct_ov016_0218ef50* pDecodeContext_34_;
    char unknown_38_[0x24];
    int* pLumaBuffers_5c_;
    int* pChromaBuffers_60_;
    char unknown_64_[0xc];
    unsigned int pFrameDataBuffers_70_[2];
    unsigned int frameDataSizes_78_[2];
    unsigned int frameDataOffsets_80_[2];
    unsigned int audioBlockCounts_88_[2];
    int frameDataBufferIndex_90_;
    char unknown_94_[4];
    unsigned int loadedFrameCount_98_;
    #if defined(jpn)
    char unknown_9c_[0xc];
#else
    char unknown1_9c_[0x10];
#endif
    int pictureBufferIndices_ac_[6];
    char unknown_c4_[4];
    int frameChannelBlockCount_c8_;
};

// USA: func_ov016_0218ef50
extern "C" ARM int func_ov016_0218ef50(Struct_ov016_0218ef50_2* arg0) {
    if (arg0->loadedFrameCount_98_ == arg0->frameCount_c_) {
        return 0;
    }
    arg0->loadedFrameCount_98_ = arg0->loadedFrameCount_98_ + 1;

    int var0 = arg0->frameDataBufferIndex_90_;
    arg0->frameDataBufferIndex_90_ = (var0 + 1) % 2;

    arg0->pReader_0_->inline_ov016_0218ef50_2();

    unsigned int var1 = *(unsigned int*)(arg0->frameDataOffsets_80_[arg0->frameDataBufferIndex_90_] + arg0->frameDataSizes_78_[arg0->frameDataBufferIndex_90_] + arg0->pFrameDataBuffers_70_[arg0->frameDataBufferIndex_90_]);
    arg0->frameDataSizes_78_[var0] = var1 >> 14;
    arg0->audioBlockCounts_88_[var0] = var1 & 0x3fff;

    arg0->pDecodeContext_34_->unknown_0_ = arg0->pFrameDataBuffers_70_[arg0->frameDataBufferIndex_90_] + arg0->frameDataOffsets_80_[arg0->frameDataBufferIndex_90_];

    if (arg0->loadedFrameCount_98_ < arg0->frameCount_c_) {
        arg0->frameDataOffsets_80_[var0] = arg0->pReader_0_->inline_ov016_0218ef50(arg0->pFrameDataBuffers_70_[var0], arg0->frameDataSizes_78_[var0] + 4);
    }

    int var2 = 0;
    do {
        arg0->pDecodeContext_34_->unknown_c_[var2] = arg0->pLumaBuffers_5c_[arg0->pictureBufferIndices_ac_[var2]];
        arg0->pDecodeContext_34_->unknown_24_[var2] = arg0->pChromaBuffers_60_[arg0->pictureBufferIndices_ac_[var2]];
        var2++;
    } while (var2 < 6);

    arg0->frameChannelBlockCount_c8_ = arg0->audioChannelCount_1e_ * arg0->audioBlockCounts_88_[arg0->frameDataBufferIndex_90_];
    return 1;
}
