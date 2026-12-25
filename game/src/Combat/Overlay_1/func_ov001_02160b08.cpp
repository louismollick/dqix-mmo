#include <globaldefs.h>
#include "World/ZoneChest.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void* GetZone3D_02012fe4(void);

extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char* zoneFeatures, unsigned int type);

// USA: func_ov001_02160b08
extern "C" ARM int func_ov001_02160b08(void* arg0, int arg1) {
    int var0 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    int var1 = GetScriptValueAsInt_ov017_021d60f4((char*)arg0 + 0x8);
    if (arg1 > 2) {
        GetScriptValueAsInt_ov017_021d60f4((char*)arg0 + 0x10);
    }
    Zone3D* var2 = (Zone3D*)GetZone3D_02012fe4();
    Struct_020134e0::Struct_02018300* var3 = (Struct_020134e0::Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&var2->substruct_6c_, 2);
    while (var3 != NULL) {
        if ((var3->typeData_2c_.unknown1_0_.unknown_2_4_ & 1) && var3->typeData_2c_.unknown1_0_.unknown_0_ == var0 && var3->typeData_2c_.unknown1_0_.unknown_1_ == var1) {
            var3->typeData_2c_.unknown1_0_.unknown_2_4_ &= ~0x200;
            CloseDoor_0201874c(var2, var3);
        }
        var3 = var3->pNext_70_;
    }
    return 1;
}
