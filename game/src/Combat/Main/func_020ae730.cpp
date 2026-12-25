#include <globaldefs.h>

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SetZoneBMDJEntryVisible_020ae694(int isVisible, int bmdjId, unsigned short entryId);
extern "C" void SetAndSendEventFlag_020ae4ec(int eventFlagIndex, int isSet);

// USA: func_020ae730
extern "C" ARM void func_020ae730(int arg0) {
    if (((Zone3D*)GetZone3D_02012fe4())->currentZoneID_ != 0x1edd) {
        return;
    }
    Zone3D* var0 = (Zone3D*)GetZone3D_02012fe4();
    Struct_020134e0::Struct_02018300* var1 = GetZoneFeature_0201e664((Struct_020134e0*)(&var0->substruct_6c_), 3);
    Struct_020134e0::Struct_02018300* var2 = GetZoneFeature_0201e664((Struct_020134e0*)(&var0->substruct_6c_), 4);
    if (var1 == NULL || var2 == NULL) {
        return;
    }
    if (arg0 != 0) {
        var1->triggerFlags_28_ &= ~8;
        var2->triggerFlags_28_ &= ~8;
    } else {
        var1->triggerFlags_28_ |= 8;
        var2->triggerFlags_28_ |= 8;
    }
    SetZoneBMDJEntryVisible_020ae694(arg0, 0, 0x10);
    SetAndSendEventFlag_020ae4ec(6, arg0 != 0);
}
