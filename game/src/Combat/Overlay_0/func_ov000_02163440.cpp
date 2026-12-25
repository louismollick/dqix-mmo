#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov000_02163440_28228 = 0x7034 };
#else
enum { Enum_ov000_02163440_28228 = 0x6e44 };
#endif

// USA: StartSlowMotion_ov000_02163440
extern "C" ARM void StartSlowMotion_ov000_02163440(void* battleScene, short slowMotionSpeed, unsigned short slowMotionTime, unsigned short slowMotionDelay) {
    *(unsigned short*)((char*)battleScene + Enum_ov000_02163440_28228) = slowMotionSpeed;
    *(unsigned short*)((char*)battleScene + Enum_ov000_02163440_28228 + 2) = slowMotionTime;
    *(unsigned short*)((char*)battleScene + Enum_ov000_02163440_28228 + 4) = slowMotionDelay;
}
