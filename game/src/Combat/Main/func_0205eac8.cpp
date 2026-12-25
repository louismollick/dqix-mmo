#include <globaldefs.h>

struct Struct_0205eac8 {
    char unknown_0_[0xb4];
    short loadedSoundSet_b4_;
};

// USA: GetLoadedSoundSet_0205eac8
extern "C" ARM int GetLoadedSoundSet_0205eac8(struct Struct_0205eac8* manager) {
    return manager->loadedSoundSet_b4_;
}
