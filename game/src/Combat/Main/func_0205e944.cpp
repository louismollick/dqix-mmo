#include <globaldefs.h>

extern "C" void SetSoundGroupVolume_020bbf34(int groupIndex, int volume);
extern float gSoundEffectVolumeScales_020e7dd4[];

struct SoundEffectManager_0205e944 {
    unsigned char unknown_0_[0xc8];
    int volume_c8_;
    unsigned char volumeLevel_cc_;
};

// USA: SetSoundEffectVolume_0205e944
extern "C" ARM void SetSoundEffectVolume_0205e944(SoundEffectManager_0205e944* manager, int volume) {
    float scaledVolume;
    int groupVolume;
    manager->volume_c8_ = volume;
    scaledVolume = (float)volume;
    scaledVolume = scaledVolume * gSoundEffectVolumeScales_020e7dd4[manager->volumeLevel_cc_ - 1];
    groupVolume = (int)scaledVolume;
    SetSoundGroupVolume_020bbf34(0xa, groupVolume);
    SetSoundGroupVolume_020bbf34(0xb, groupVolume);
    SetSoundGroupVolume_020bbf34(0xc, groupVolume);
    SetSoundGroupVolume_020bbf34(0xd, groupVolume);
    SetSoundGroupVolume_020bbf34(0xe, groupVolume);
    SetSoundGroupVolume_020bbf34(0xf, groupVolume);
    SetSoundGroupVolume_020bbf34(0xa, groupVolume);
    SetSoundGroupVolume_020bbf34(0xc, groupVolume);
    SetSoundGroupVolume_020bbf34(0xd, groupVolume);
    SetSoundGroupVolume_020bbf34(0x10, groupVolume);
}
