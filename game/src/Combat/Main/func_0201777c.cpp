#include <globaldefs.h>

struct PotOrBarrel_0201777c {
    char unknown_0_[0x368];
};

struct Zone3D_02017098 {
#if defined(jpn)
    char unknown_0_[0x496];
#else
    char unknown1_0_[0x476];
#endif
    unsigned char potOrBarrelCount_476_;
    char unknown_477_[0x1];
    struct PotOrBarrel_0201777c* pPotsOrBarrels_478_;
};

// USA: GetPotOrBarrel_0201777c
extern "C" ARM struct PotOrBarrel_0201777c* GetPotOrBarrel_0201777c(struct Zone3D_02017098* zone, int index) {
    struct PotOrBarrel_0201777c* potOrBarrel;
    if (index < 0 || zone->potOrBarrelCount_476_ <= index) {
        potOrBarrel = 0;
    } else {
        potOrBarrel = &zone->pPotsOrBarrels_478_[index];
    }
    return potOrBarrel;
}
