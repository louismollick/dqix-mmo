#include <globaldefs.h>

extern char data_0210f844;

// USA: SetSoundGroupVolume_020bbf34
extern "C" ARM void SetSoundGroupVolume_020bbf34(int groupIndex, int volume) {
    (&data_0210f844)[groupIndex * 0x24] = (char)volume;
}
