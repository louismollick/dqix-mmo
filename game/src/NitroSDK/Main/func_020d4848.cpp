#include <globaldefs.h>

#if defined(jpn)
#define func_020ca4b4 func_020cbf80
#endif


extern "C" void* GetWirelessDriver_020d41d8(void);
extern "C" int CheckWirelessDriverStarted_020d41e8(void);
extern "C" void InvalidateDataCacheRange(const void* addr, unsigned int size);
extern "C" int func_020ca4b4(void*, void*, int);

struct Struct_020d4848 {
    unsigned char unknown_0_[4];
    void* pStatus_4_;
};

// USA: CopyWirelessStatus_020d4848
extern "C" ARM int CopyWirelessStatus_020d4848(void* status) {
    struct Struct_020d4848* wirelessDriver = (struct Struct_020d4848*)GetWirelessDriver_020d41d8();
    int result = CheckWirelessDriverStarted_020d41e8();
    if (result != 0) {
        return result;
    }
    if (status == NULL) {
        return 6;
    }
    InvalidateDataCacheRange((const void*)((int)wirelessDriver->pStatus_4_), 0x7d0);
    func_020ca4b4(wirelessDriver->pStatus_4_, status, 0x7d0);
    return 0;
}
