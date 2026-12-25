#include "World/ZoneWarpScript.h"
#include <globaldefs.h>

// USA: RunAppendZoneFeatureCommand_0201d044
extern "C" ARM int RunAppendZoneFeatureCommand_0201d044(Script::Parameter* params, int numParams)
{
    Struct_020134e0::Struct_02018300 feature;
    feature.func_0201d424();
    int featureType = (params++)->ToInt();
    feature.type_4_ = featureType;
    bool hasAngle = false;
    if (feature.type_4_ >= 10)
    {
        feature.type_4_ -= 10;
        hasAngle = true;
    }

    Vector3fix paramVector;
    params = params->ToVec3fix(&paramVector);
    feature.center_8_.unknown1_0_ = paramVector;
    params = params->ToVec3fix(&paramVector);
    feature.size_14_.unknown1_0_ = paramVector;

    if (hasAngle)
    {
        fix32_t angle = 4096.0f * (params++)->ToFloat();
        feature.angle_22_ = fix32ReduceAngle0To2Pi(angle);
    }
    feature.facing_20_ = 4096.0f * (params++)->ToFloat();

    fix32_t halfSizeX = feature.size_14_.unknown1_0_.x / 2;
    fix32_t halfSizeZ = feature.size_14_.unknown1_0_.z / 2;
    fix32_t halfSizeXSq = FIX32_MULTIPLY(halfSizeX, halfSizeX);
    fix32_t halfSizeZSq = FIX32_MULTIPLY(halfSizeZ, halfSizeZ);
    feature.maxDistanceSq_24_ = halfSizeZSq;
    feature.maxDistanceSq_24_ = halfSizeXSq + halfSizeZSq;

    if (feature.type_4_ == 2)
    {
        feature.typeData_2c_.unknown1_0_.unknown_0_ = (params++)->ToInt();
        feature.typeData_2c_.unknown1_0_.unknown_1_ = (params++)->ToInt();
        feature.typeData_2c_.unknown1_0_.unknown_2_4_ = (params++)->ToInt();
    }
    else if (feature.type_4_ == 3)
    {
        feature.typeData_2c_.unknown2_0_.unknown_0_ = (params++)->ToInt();
    }
    else if (feature.type_4_ == 4)
    {
        int cameraMode = (params++)->ToInt();
        feature.typeData_2c_.unknown3_0_.unknown_1_ = -1;
        feature.typeData_2c_.unknown3_0_.unknown_0_0_ = cameraMode;
        feature.typeData_2c_.unknown3_0_.unknown_0_7_ = 0;
        switch (feature.typeData_2c_.unknown3_0_.unknown_0_0_)
        {
        case 0:
            feature.typeData_2c_.unknown3_0_.unknown_4_.normal_0_.unknown1_0_.y = 4096.0f * (params++)->ToFloat();
            feature.typeData_2c_.unknown3_0_.unknown_4_.normal_0_.unknown1_0_.z = 4096.0f * (params++)->ToFloat();
            break;
        case 1:
            params = params->ToVec3fix(&paramVector);
            feature.typeData_2c_.unknown3_0_.unknown_4_.normal_0_.unknown1_0_ = paramVector;
            break;
        case 2:
        case 3:
            params = params->ToVec3fix(&paramVector);
            feature.typeData_2c_.unknown3_0_.unknown_4_.normal_0_.unknown1_0_ = paramVector;
            break;
        case 4:
        case 5:
        {
            Vector3fix blendStart;
            Vector3fix blendEnd;
            params = params->ToVec3fix(&blendStart);
            params = params->ToVec3fix(&blendEnd);
            Struct_0201d044 blendPlane;
            Vector3fix_Subtract(&blendEnd, &blendStart, &blendPlane.normal_0_.unknown1_0_);
            fix32_t blendLength = Vector3fix_Length(&blendPlane.normal_0_.unknown1_0_);
            Vector3fix_Normalize(&blendPlane.normal_0_.unknown1_0_, &blendPlane.normal_0_.unknown1_0_);
            blendPlane.offset_c_ = Vector3fix_InnerProduct(&blendPlane.normal_0_.unknown1_0_, &blendStart);
            Vector3fix orbit  = { 0, 0, 0 };
            if (feature.typeData_2c_.unknown3_0_.unknown_0_0_ == 4)
            {
                orbit.x = 4096.0f * (params++)->ToFloat();
            }
            orbit.y = 4096.0f * (params++)->ToFloat();
            orbit.z = 4096.0f * (params++)->ToFloat();
            Vector3fix targetOffset;
            params = params->ToVec3fix(&targetOffset);
            feature.typeData_2c_.unknown3_0_.unknown_4_.func_0201d474(blendPlane);
            feature.typeData_2c_.unknown3_0_.unknown_14_ = blendLength;
            feature.typeData_2c_.unknown3_0_.unknown_18_ = orbit;
            feature.typeData_2c_.unknown3_0_.unknown_24_ = targetOffset;
            break;
        }
        }
        feature.typeData_2c_.unknown3_0_.unknown_30_.x = 0;
        feature.typeData_2c_.unknown3_0_.unknown_30_.y = 0;
        feature.typeData_2c_.unknown3_0_.unknown_30_.z = 0;
        if (numParams > 12)
        {
            params = params->ToVec3fix(&paramVector);
            feature.typeData_2c_.unknown3_0_.unknown_30_ = paramVector;
        }
    }
    else if (feature.type_4_ == 5)
    {
        feature.typeData_2c_.unknown4_0_.unknown_0_ = (params++)->ToInt();
        feature.typeData_2c_.unknown4_0_.unknown_2_ = (params++)->ToInt();
        feature.typeData_2c_.unknown4_0_.unknown_4_ = 0;
    }

    Struct_020134e0* zoneFeatures = gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_;
    feature.pNext_70_ = NULL;
    zoneFeatures->func_0201e710(feature);
    return 1;
}
