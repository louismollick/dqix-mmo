#include <globaldefs.h>
#include "World/ZoneFeatures.h"

// USA: FindLadderFeatureById_0201e6d4
extern "C" ARM Struct_020134e0::Struct_02018300* FindLadderFeatureById_0201e6d4(Struct_020134e0* zoneFeatures, int featureId) {
    Struct_020134e0::Struct_02018300* feature;
    if (featureId < 0) {
        return 0;
    }
    feature = zoneFeatures->pFirstFeatureByType_3c_[9];
    while (feature != 0) {
        if (feature->type_4_ == 9 && feature->typeData_2c_.unknown5_0_.unknown_0_ == featureId) {
            return feature;
        }
        feature = feature->pNext_70_;
    }
    return 0;
}
