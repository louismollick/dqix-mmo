#include <globaldefs.h>
#include "World/ZoneChest.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char* zoneFeatures, unsigned int type);

// USA: func_ov001_0215fb44
extern "C" ARM int func_ov001_0215fb44(char* arg0, int arg1) {
    int var0 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    char* var1 = arg0 + 0x8;
    arg0 += 0x10;
    int var2 = GetScriptValueAsInt_ov017_021d60f4(var1);
    int var3 = 1;
    int var4 = 1;
    if (arg1 > 2) {
        var3 = GetScriptValueAsInt_ov017_021d60f4(arg0);
        arg0 += 0x8;
    }
    if (arg1 > 3) {
        var4 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    }

    Zone3D* var5 = (Zone3D*)GetZone3D_02012fe4();
    Struct_020134e0::Struct_02018300* var6 = (Struct_020134e0::Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&var5->substruct_6c_, 2);
    while (var6 != NULL) {
        if (!(var6->typeData_2c_.unknown1_0_.unknown_2_4_ & 1) && var6->typeData_2c_.unknown1_0_.unknown_0_ == var0 && var6->typeData_2c_.unknown1_0_.unknown_1_ == var2) {
            var6->typeData_2c_.unknown1_0_.unknown_2_4_ = var6->typeData_2c_.unknown1_0_.unknown_2_4_ | 0x280;
            OpenDoor_02018300(var5, var6, var3, var4, 0);
            BMDJEntry_02016874_2* var7 = FindDoorEntry_02018b34(var5, var6);
            var7->flags_2_ |= 0x40;
        }
        var6 = var6->pNext_70_;
    }
    return 1;
}
