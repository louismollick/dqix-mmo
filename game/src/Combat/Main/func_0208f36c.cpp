#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_0208f36c {
    char unknown_0_[8];
    Object3D* pObject_8_;
};

// USA: SetItemSpotMarkerObject_0208f36c
extern "C" ARM void SetItemSpotMarkerObject_0208f36c(Struct_0208f36c* itemSpotMarkers, Object3D* object) {
    itemSpotMarkers->pObject_8_ = object;
    if (!itemSpotMarkers->pObject_8_) return;
    itemSpotMarkers->pObject_8_->SetScale(0x10a, 0x10a, 0x10a);
    itemSpotMarkers->pObject_8_->MaybeSetBCFGAnimation(0, 0);
}
