#include <globaldefs.h>

// USA: InitMovieDecoder_ov016_0218e7bc
extern "C" ARM void* InitMovieDecoder_ov016_0218e7bc(void* decoder) {
	char* decoderBytes = (char*)decoder;
	*(int*)(decoderBytes + 0x0) = 0;
	*(int*)(decoderBytes + 0x5c) = 0;
	*(int*)(decoderBytes + 0x60) = 0;
	*(int*)(decoderBytes + 0x68) = 0;
	*(int*)(decoderBytes + 0x6c) = 0;
	*(int*)(decoderBytes + 0x70) = 0;
	*(int*)(decoderBytes + 0x74) = 0;
	*(int*)(decoderBytes + 0x64) = 0;
	*(int*)(decoderBytes + 0x58) = 0;
	*(int*)(decoderBytes + 0x94) = 0;
	return decoder;
}
