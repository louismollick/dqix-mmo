#include <globaldefs.h>

extern "C" void SwapMovieDisplayBuffers_ov016_0218be7c(void);
extern int data_ov016_0219d0c0;
extern char gDTCMData_027e0000;

#define INIT_FLAG_OFFSET 0x14

// USA: HandleMovieVBlankInterrupt_ov016_0218be1c
extern "C" ARM void HandleMovieVBlankInterrupt_ov016_0218be1c(void) {
	if (*(int*)((char*)&data_ov016_0219d0c0 + INIT_FLAG_OFFSET) == 0) {
		*(int*)((char*)&data_ov016_0219d0c0 + INIT_FLAG_OFFSET) = 1;
		SwapMovieDisplayBuffers_ov016_0218be7c();
	}
	*(unsigned int*)((char*)&gDTCMData_027e0000 + 0x3000 + 0xff8) |= 1;
}
