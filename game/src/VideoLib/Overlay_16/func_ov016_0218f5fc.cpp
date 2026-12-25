#include <globaldefs.h>
#include "NitroSDK/Filesystem/FileAccessor.h"

struct Struct_ov016_0218f5fc {
	char unknown_0_[0x8];
	int position_8_;
	NitroVM* pMachine_c_;
	unsigned char isReadPending_10_;
};

// USA: StartMovieFileRead_ov016_0218f5fc
extern "C" ARM int StartMovieFileRead_ov016_0218f5fc(Struct_ov016_0218f5fc* reader, void* destination, int size) {
	int blockStart = reader->position_8_ & ~0x1FF;
	int blockOffset = reader->position_8_ - blockStart;
	int readSize = size + blockOffset;
	if (readSize & 0x1FF)
		readSize = (readSize & ~0x1FF) + 0x200;
	NitroVM_Seek(reader->pMachine_c_, blockStart, 0);
	if (NitroVM_ReadAsync(reader->pMachine_c_, destination, readSize) == -1)
		return 0;
	reader->position_8_ += size;
	reader->isReadPending_10_ = 1;
	return blockOffset;
}
