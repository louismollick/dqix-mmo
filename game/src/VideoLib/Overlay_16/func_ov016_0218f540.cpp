#include <globaldefs.h>
#include "NitroSDK/Filesystem/FileAccessor.h"

struct Struct_ov016_0218f540 {
	char unknown_0_[0x8];
	int position_8_;
	NitroVM* pMachine_c_;
	unsigned char isReadPending_10_;
};

// USA: SeekMovieFile_ov016_0218f540
extern "C" ARM int SeekMovieFile_ov016_0218f540(Struct_ov016_0218f540* reader, int position) {
	if (reader->isReadPending_10_ == 1) {
		NitroVM_AwaitCommandCompletion(reader->pMachine_c_);
		reader->isReadPending_10_ = 0;
	}
	if (!NitroVM_Seek(reader->pMachine_c_, position, 0))
		return 0;
	reader->position_8_ = position;
	return 1;
}
