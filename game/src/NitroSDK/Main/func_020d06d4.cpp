#include <globaldefs.h>

struct Struct_020d06d4 {
    int unknown_0_;
    int saveMemoryKind_4_;
    char unknown_8_[0x14];
    int unknown_1c_;
};

extern Struct_020d06d4* data_021118e0;

// USA: GetSaveMemoryKind_020d06d4
extern "C" ARM int GetSaveMemoryKind_020d06d4() {
    return data_021118e0->saveMemoryKind_4_;
}
