#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" int* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);

// USA: RequestGuestReloadCheck_ov017_021a01bc
extern "C" ARM void RequestGuestReloadCheck_ov017_021a01bc(unsigned char* gameResources) {
	int* wireless = func_0202ae18();
	if (!IsLocalWirelessOn_0202b7d8(wireless)) return;
	if (IsNotLocalWirelessGuest_0202c508(wireless) == 0) {
		gameResources[
#if defined(jpn)
            0x40c9
#else
            0x42e9
#endif
        ] = 1;
	}
}
