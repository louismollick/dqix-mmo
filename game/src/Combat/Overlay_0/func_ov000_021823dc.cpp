#include <globaldefs.h>

struct SoundEffectManager_02108760;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void HideChainDisplay_ov000_02182498(void* chainDisplay, int isDelayed);

// USA: SetChainDisplay_ov000_021823dc
extern "C" ARM void SetChainDisplay_ov000_021823dc(unsigned char* chainDisplay, int chainLevel) {
    if (chainLevel > 3) {
        chainLevel = 3;
    }
    if (chainLevel > 0) {
        unsigned char shownChainLevel = chainDisplay[0x6e8];
        if (chainLevel == shownChainLevel) {
            if (*(short*)(chainDisplay + 0x600 + 0xea) != 0) {
                return;
            }
        }
        chainDisplay[0x6e9] = shownChainLevel;
        chainDisplay[0x6e8] = chainLevel;
        *(short*)(chainDisplay + 0x600 + 0xea) = 0x1e;
        *(short*)(chainDisplay + 0x600 + 0xec) = 0;
        if (chainLevel == 1) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x1a, 0);
            return;
        }
        if (chainLevel == 2) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x17, 0);
            return;
        }
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x18, 0);
        return;
    }
    if (chainDisplay[0x6e8] != 0) {
        HideChainDisplay_ov000_02182498(chainDisplay, 1);
        return;
    }
    chainDisplay[0x6e9] = 0;
    chainDisplay[0x6e8] = 0;
    *(short*)(chainDisplay + 0x600 + 0xea) = 0;
}
