#include <globaldefs.h>

// USA: GetMusicVolume_0209c3ac
extern "C" ARM unsigned char GetMusicVolume_0209c3ac(char* manager) {
    return *(unsigned char*)(manager + 0xcd);
}
