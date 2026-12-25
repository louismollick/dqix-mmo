#include <globaldefs.h>

extern "C" void ReferenceLibraryTag_02000b9c(int);
extern "C" int func_ov016_0218e800(int, int, int);

// USA: OpenMovieDecoder_ov016_0218e528
extern "C" ARM int OpenMovieDecoder_ov016_0218e528(int decoder, int reader, int pictureBufferCount) {
	ReferenceLibraryTag_02000b9c(0x2000bdc);
	return func_ov016_0218e800(decoder, reader, pictureBufferCount);
}
