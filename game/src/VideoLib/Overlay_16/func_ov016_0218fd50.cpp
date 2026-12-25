#include <globaldefs.h>

#if defined(jpn)
#define func_020ca4b4 func_020cbf80
#endif


extern "C" int func_020ca4b4(void*, void*, int);

struct Struct_ov016_0219d1c0_4 {
    unsigned char unknown_0_[0x4];
    void* unknown_4_;
    unsigned char unknown_8_[0x4];
    unsigned int freeDTCMSize_c_;
    void* pNextFreeDTCM_10_;
};

extern struct Struct_ov016_0219d1c0_4 gMovieDecoderTCMAllocator_ov016_0219d1c0;
extern unsigned char data_ov016_02193e78[1];

// USA: func_ov016_0218fd50
extern "C" ARM void* func_ov016_0218fd50(void) {
    if (gMovieDecoderTCMAllocator_ov016_0219d1c0.unknown_4_ != NULL)
        goto done;
    if (gMovieDecoderTCMAllocator_ov016_0219d1c0.freeDTCMSize_c_ < 0x2100)
        goto fallback;
    gMovieDecoderTCMAllocator_ov016_0219d1c0.unknown_4_ = gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_;
    func_020ca4b4(data_ov016_02193e78, gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_, 0x2100);
    gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_ = (unsigned char*)gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_ + 0x2100;
    gMovieDecoderTCMAllocator_ov016_0219d1c0.freeDTCMSize_c_ -= 0x2100;
    goto done;
fallback:
    return data_ov016_02193e78;
done:
    return gMovieDecoderTCMAllocator_ov016_0219d1c0.unknown_4_;
}
