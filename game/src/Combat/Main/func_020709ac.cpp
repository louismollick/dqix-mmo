#include <globaldefs.h>

// USA: GetColorFadeLevel_020709ac
extern "C" ARM int GetColorFadeLevel_020709ac(unsigned char* colorFade) {
    return *(int*)(colorFade + 0xc);
}
