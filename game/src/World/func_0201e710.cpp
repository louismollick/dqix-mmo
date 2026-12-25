#include "World/ZoneFeatures.h"
#include <globaldefs.h>

// USA: func_0201e710
ARM Struct_020134e0::Struct_02018300 *Struct_020134e0::func_0201e710(const Struct_02018300 &arg0) {
    if (featureCount_28_ < featureCapacity_2c_) {
        Struct_02018300 &var0            = pFeatures_24_[featureCount_28_];
        pFeatures_24_[featureCount_28_].id_0_ = arg0.id_0_;
        var0.type_4_                 = arg0.type_4_;
        var0.center_8_                     = arg0.center_8_;
        var0.size_14_                    = arg0.size_14_;
        var0.facing_20_                    = arg0.facing_20_;
        var0.angle_22_                    = arg0.angle_22_;
        var0.maxDistanceSq_24_                    = arg0.maxDistanceSq_24_;
        var0.triggerFlags_28_                    = arg0.triggerFlags_28_;
        var0.typeData_2c_                    = arg0.typeData_2c_;
        var0.pNext_70_                     = arg0.pNext_70_;

        int var1 = pFeatures_24_[featureCount_28_].type_4_;
        if (pFirstFeatureByType_3c_[var1] == NULL)
            pFirstFeatureByType_3c_[var1] = &pFeatures_24_[featureCount_28_];
        else {
            pFeatures_24_[featureCount_28_].pNext_70_ = pFirstFeatureByType_3c_[var1];
            pFirstFeatureByType_3c_[var1]     = &pFeatures_24_[featureCount_28_];
        }

        featureCount_28_++;
        return &var0;
    }
    return NULL;
}
