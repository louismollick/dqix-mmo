#include <globaldefs.h>

struct Struct_0208e9f4 {
    unsigned char spotIndex_0_;
    float secondsSincePass_4_;
    int pObject_8_;
    int pFirstMarker_c_;
};

// USA: ResetFieldItemSpotMarkers_0208e9f4
extern "C" ARM void ResetFieldItemSpotMarkers_0208e9f4(struct Struct_0208e9f4* itemSpotMarkers) {
    itemSpotMarkers->spotIndex_0_ = 0;
    itemSpotMarkers->secondsSincePass_4_ = 60.0f;
    itemSpotMarkers->pObject_8_ = 0;
    itemSpotMarkers->pFirstMarker_c_ = 0;
}
