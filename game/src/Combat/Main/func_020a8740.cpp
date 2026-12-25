#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SendZoneFeatureOccupancy_ov017_021d1874(unsigned char featureKind, unsigned char bmdjId, unsigned char entryId, int occupancyChange, int playerIndex, int isInstant, int arg6);

// USA: func_020a8740
extern "C" ARM void func_020a8740(void) {
    Zone3D* var0 = (Zone3D*)GetZone3D_02012fe4();
    int var1 = 0;
    for (;;) {
        Struct_020134e0::Struct_02018300* var2 = GetZoneFeature_0201e664((Struct_020134e0*)(&var0->substruct_6c_), var1);
        var1++;
        if (!var2) return;
        if (var2->type_4_ != 0xc) continue;
        unsigned char* var3 = (unsigned char*)&var2->typeData_2c_.unknown7_0_;
        unsigned short var4 = var0->unknown_4_;
        if (!var3) return;
        if (var4 == 0x1130 && var3[0] == 1) {
            SendZoneFeatureOccupancy_ov017_021d1874(var3[0], var3[1], var3[2], 2, 0, 0, 0);
        }
    }
}
