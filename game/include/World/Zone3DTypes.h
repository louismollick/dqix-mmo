#pragma once

#include "World/Zone3D.h"
#include "World/ZoneLootableRecord.h"
#include "World/BmdjScriptNode.h"
#include "World/ZoneFeatures.h"

struct Struct_020133fc
{
    Vector3i position_0_;
    short rotationY_c_;
    short lidAngle_e_;
    unsigned short stateTimer_10_;
    short loadTaskId_12_;
    signed char openerObjectIndex_14_;
    unsigned char unknown_15_;
    unsigned char state_16_;
    unsigned char chestType_17_;
    unsigned char isClosedAfterOpening_18_;
    unsigned char spriteRiseOffset_19_;
    short index_1a_;
    unsigned short containerId_1c_;
    unsigned char unknown_1e_[2];
    Struct_02012fa4* pSprite_20_;
};

struct Struct_020236dc_3
{
    Vector3i shipPosition_0_;
    int shipRotation_c_;
    short shipFeatureId_10_;
    unsigned short shipZoneId_12_;
    unsigned char isShipAtSea_14_;
};

extern "C"
{
    void QueueZoneAMBLLoad_0201403c(Zone3D* zone);
    int FinishZoneAMBLLoad_02014108(Zone3D* zone);
    int LoadZoneBMBL_02014390(Zone3D* zone, const void* entryData, unsigned int entrySize);
    int LoadZoneBPOS_020143d8(Zone3D* zone, const void* entryData, unsigned int entrySize);
    int func_02014414(Zone3D* arg0, const void* arg1, unsigned int arg2);
    bool LoadZoneTextureSet_0201445c(Zone3D* zone, const void* entryData, unsigned int entrySize, const char* filePath);
    void QueueZoneAMDJLoad_020145a8(Zone3D* zone);
    int FinishZoneAMDJLoad_020146fc(Zone3D* zone);
    int FinishZoneATSAMBLLoad_02014c04(Zone3D* zone);
}
