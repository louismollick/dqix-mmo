#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


extern int gActionMessagePath_ov000_02183fcc;
extern int gActionMessageFileName_ov000_02183fe0;

struct Struct_ov000_0216fd0c {
	int unknown_0_;
};

// USA: func_ov000_0216fd0c
extern "C" ARM void func_ov000_0216fd0c(struct Struct_ov000_0216fd0c* arg0) {
	arg0->unknown_0_ = ((BackgroundLoader*)((int)BackgroundLoader::GetInstance()))->QueueLoadFileInGP2((const char*)((int)&gActionMessagePath_ov000_02183fcc), (const char*)((int)&gActionMessageFileName_ov000_02183fe0), (SafeAllocator*)(0));
}
