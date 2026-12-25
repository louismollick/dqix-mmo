#include <globaldefs.h>

struct Struct_ov004_0215883c_2 { char unknown_0_[0xb4]; int downloadBufferSize_b4_; };

// USA: GetMenuDownloadBufferSize_ov011_02184548
extern "C" ARM int GetMenuDownloadBufferSize_ov011_02184548(struct Struct_ov004_0215883c_2* menu) {
    return menu->downloadBufferSize_b4_;
}
