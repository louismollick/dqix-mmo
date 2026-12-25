#include <globaldefs.h>

#if defined(jpn)
#define func_020ca4b4 func_020cbf80
#endif


extern "C" int func_020ca4b4(void*, void*, int);

struct Struct_ov016_0219d1c0_6 {
    unsigned char unknown_0_[0xc];
    unsigned int freeDTCMSize_c_;
    void* pNextFreeDTCM_10_;
    unsigned char unknown_14_[0x0c];
    void* unknown_20_;
};

extern struct Struct_ov016_0219d1c0_6 gMovieDecoderTCMAllocator_ov016_0219d1c0;
extern unsigned char data_ov016_0219ca60[1];

// USA: func_ov016_0218fe30
extern "C" ARM void* func_ov016_0218fe30(void) {
    if (gMovieDecoderTCMAllocator_ov016_0219d1c0.unknown_20_ != NULL)
        goto done;
    if (gMovieDecoderTCMAllocator_ov016_0219d1c0.freeDTCMSize_c_ < 0x180)
        goto fallback;
    gMovieDecoderTCMAllocator_ov016_0219d1c0.unknown_20_ = gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_;
    func_020ca4b4(data_ov016_0219ca60, gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_, 0x180);
    gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_ = (unsigned char*)gMovieDecoderTCMAllocator_ov016_0219d1c0.pNextFreeDTCM_10_ + 0x180;
    gMovieDecoderTCMAllocator_ov016_0219d1c0.freeDTCMSize_c_ -= 0x180;
    goto done;
fallback:
    return data_ov016_0219ca60;
done:
    return gMovieDecoderTCMAllocator_ov016_0219d1c0.unknown_20_;
}
