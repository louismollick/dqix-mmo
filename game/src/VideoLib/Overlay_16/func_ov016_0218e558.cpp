#include <globaldefs.h>

extern "C" void* AllocateMovieFileReaderMemory_ov016_0218f4f0(unsigned int size);
extern "C" int InitMovieFileReader_ov016_0218f508(void* reader, void* machine);
extern "C" void* AllocateMovieDecoderMemory_ov016_0218e7a4(unsigned int size);
extern "C" void* InitMovieDecoder_ov016_0218e7bc(void* decoder);
extern "C" int OpenMovieDecoder_ov016_0218e528(int decoder, int reader, int pictureBufferCount);
extern "C" void DestroyMovieDecoder_ov016_0218e7ec(void* decoder);
extern "C" void FreeMovieDecoderMemory_ov016_0218e7b0(void* decoder);

extern int gMovieReaderBaseVtable_ov016_0219d07c;
extern int gMovieFileReaderVtable_ov016_0219d0a0;

struct Struct_ov016_0218e558 {
    virtual void inline_ov016_0218e558();
    virtual int inline_ov016_0218e558_2();
    int fileSize_4_;
    int position_8_;
};

// USA: CreateMovieDecoder_ov016_0218e558
extern "C" ARM int CreateMovieDecoder_ov016_0218e558(void* machine, int pictureBufferCount) {
    Struct_ov016_0218e558* reader = (Struct_ov016_0218e558*)AllocateMovieFileReaderMemory_ov016_0218f4f0(0x14);
    if (reader != 0) {
        *(void**)reader = &gMovieReaderBaseVtable_ov016_0219d07c;
        reader->fileSize_4_ = 0;
        reader->position_8_ = 0;
        *(void**)reader = &gMovieFileReaderVtable_ov016_0219d0a0;
    }

    if (reader == 0) {
        return 0;
    }

    int result = InitMovieFileReader_ov016_0218f508(reader, machine);
    if (result == 0) {
        if (reader != 0) {
            reader->inline_ov016_0218e558_2();
        }
        return 0;
    }

    void* decoder = AllocateMovieDecoderMemory_ov016_0218e7a4(
#if defined(jpn)
        0xd4
#else
        0xd8
#endif
    );
    if (decoder != 0) {
        decoder = InitMovieDecoder_ov016_0218e7bc(decoder);
    }
    result = OpenMovieDecoder_ov016_0218e528((int)decoder, (int)reader, pictureBufferCount);
    switch (result) {
    case 0:
        if (decoder != 0) {
            DestroyMovieDecoder_ov016_0218e7ec(decoder);
            FreeMovieDecoderMemory_ov016_0218e7b0(decoder);
        }
        return 0;
    }
    return (int)decoder;
}
