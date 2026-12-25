#include <globaldefs.h>
#include "NitroSDK/Filesystem/FileAccessor.h"

struct Struct_ov016_0218f678 {
	char unknown_0_[0xc];
	NitroVM* pMachine_c_;
	unsigned char isReadPending_10_;
};

// USA: WaitForMovieFileRead_ov016_0218f678
extern "C" ARM void WaitForMovieFileRead_ov016_0218f678(Struct_ov016_0218f678* reader) {
	if (reader->isReadPending_10_ == 1) {
		NitroVM_AwaitCommandCompletion(reader->pMachine_c_);
	}
	reader->isReadPending_10_ = 0;
}
