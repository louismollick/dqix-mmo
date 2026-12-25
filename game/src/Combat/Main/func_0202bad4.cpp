#include <globaldefs.h>

struct FoundHost_0202bad4 {
    char unknown_0_[0xc0];
};

struct LocalWireless_0202bad4_2 {
    char unknown_0_[0x10];
    struct FoundHost_0202bad4 foundHosts_10_[1];
};

// USA: GetFoundHost_0202bad4
extern "C" ARM struct FoundHost_0202bad4* GetFoundHost_0202bad4(struct LocalWireless_0202bad4_2* wireless, int hostIndex) {
    return &wireless->foundHosts_10_[hostIndex];
}
