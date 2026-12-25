#include <globaldefs.h>

// USA: InitMovieFileReader_ov016_0218f508
extern "C" ARM int InitMovieFileReader_ov016_0218f508(void* reader, void* machine) {
	char* readerBytes = (char*)reader;
	char* machineBytes = (char*)machine;
	*(void**)(readerBytes + 0xc) = machineBytes;
	*(int*)(readerBytes + 0x4) = *(int*)(machineBytes + 0x28) - *(int*)(machineBytes + 0x24);
	char* readerMachineBytes = *(char**)(readerBytes + 0xc);
	*(int*)(readerBytes + 0x8) = *(int*)(readerMachineBytes + 0x2c) - *(int*)(readerMachineBytes + 0x24);
	*(char*)(readerBytes + 0x10) = 0;
	return 1;
}
