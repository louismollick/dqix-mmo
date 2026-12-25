#include <globaldefs.h>
#if defined(jpn)
#define REGION_FIELD_0 0x41e8
#else
#define REGION_FIELD_0 0x4498
#endif


#pragma optimize_for_size off
// USA: IsMiniMedalEffectPlaying_ov017_0218d75c
extern "C" ARM int IsMiniMedalEffectPlaying_ov017_0218d75c(void* gameResources) {
    void* effectLoader = *(void**)((char*)gameResources + REGION_FIELD_0);
    return effectLoader != NULL && *(unsigned char*)((char*)effectLoader + 0x14) != 0;
}
