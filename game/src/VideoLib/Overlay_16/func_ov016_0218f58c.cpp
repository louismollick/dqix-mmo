#include <globaldefs.h>
#include "NitroSDK/Filesystem/FileAccessor.h"

struct Struct_ov016_0218f58c {
	char unknown_0_[0x8];
	int position_8_;
	NitroVM* pMachine_c_;
	unsigned char isReadPending_10_;
};

// USA: ReadMovieFile_ov016_0218f58c
extern "C" ARM int ReadMovieFile_ov016_0218f58c(Struct_ov016_0218f58c* reader, void* destination, int size) {
	if (reader->isReadPending_10_ == 1) {
		NitroVM_AwaitCommandCompletion(reader->pMachine_c_);
		NitroVM_Seek(reader->pMachine_c_, reader->position_8_, 0);
		reader->isReadPending_10_ = 0;
	}
	if (NitroVM_ReadSync(reader->pMachine_c_, destination, size) == -1)
		return 0;
	reader->position_8_ += size;
	return 1;
}
