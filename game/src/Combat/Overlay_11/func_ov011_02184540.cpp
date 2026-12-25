#include <globaldefs.h>

struct Struct_ov004_0215883c { char unknown_0_[0xb0]; int pDownloadBuffer_b0_; };

// USA: GetMenuDownloadBuffer_ov011_02184540
extern "C" ARM int GetMenuDownloadBuffer_ov011_02184540(struct Struct_ov004_0215883c* menu) {
    return menu->pDownloadBuffer_b0_;
}
