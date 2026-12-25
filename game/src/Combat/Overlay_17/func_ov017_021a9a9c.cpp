#include <globaldefs.h>
#include "Grotto/Main/TreasureMapMetadata.h"
#include "Grotto/Main/TreasureMapDataStructs.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/Timing.h"
#include "std_library_functions.h"

extern "C" void func_020a3720();
extern "C" void func_020a395c();
extern char gStringFormat_ov017_021d781c;

// USA: GenerateTreasureMapReward_ov017_021a9a9c
extern "C" ARM void GenerateTreasureMapReward_ov017_021a9a9c(void* task, unsigned char mapType, unsigned int qualityOrLegacyBossID, int seedOrLegacyBossLevel, unsigned char mapLocation) {
 enum {Enum_ov017_021a9a9c_621=0x26d, Enum_ov017_021a9a9c_622=0x26e, Enum_ov017_021a9a9c_624=0x270};
    unsigned char* taskBytes = (unsigned char*)task;
    TreasureMapMetadata* mapMetadata = (TreasureMapMetadata*)(taskBytes + 0xa);
    DetailedTreasureMapData* mapDetails = (DetailedTreasureMapData*)(taskBytes + 0x28);

    taskBytes[Enum_ov017_021a9a9c_621] = mapType;
    VectorizedMemset(mapMetadata, 0, 0x1c);
    mapDetails->Clear();
    srand(GetMain16BitTimerCounter());

    if (taskBytes[Enum_ov017_021a9a9c_621] == 1) {
        mapMetadata->InitialiseAsNonLegacyMap(qualityOrLegacyBossID, seedOrLegacyBossLevel);
        taskBytes[Enum_ov017_021a9a9c_622] = mapMetadata->QualityOrLegacyBossID;
        *(unsigned short*)(taskBytes + Enum_ov017_021a9a9c_624) = mapMetadata->SeedOrMinTurns;
    } else if (taskBytes[Enum_ov017_021a9a9c_621] == 2) {
        mapMetadata->InitialiseAsLegacyBossMap(qualityOrLegacyBossID, (unsigned char)seedOrLegacyBossLevel);
        taskBytes[Enum_ov017_021a9a9c_622] = mapMetadata->QualityOrLegacyBossID;
        *(unsigned short*)(taskBytes + Enum_ov017_021a9a9c_624) = mapMetadata->LegacyBossLevel;
    } else {
        mapMetadata->InitialiseAsNonLegacyMap(qualityOrLegacyBossID, seedOrLegacyBossLevel);
        taskBytes[Enum_ov017_021a9a9c_622] = mapMetadata->QualityOrLegacyBossID;
        *(unsigned short*)(taskBytes + Enum_ov017_021a9a9c_624) = mapMetadata->SeedOrMinTurns;
    }

    if (mapLocation != 0) {
        mapMetadata->Location = mapLocation;
    }

    func_020a3720();
    ExportDetailedTreasureMapData(mapMetadata, mapDetails, false, NULL);
    func_020a395c();

    if (taskBytes[Enum_ov017_021a9a9c_621] == 1) {
        strcpy((char*)(taskBytes + 0x1ec), (char*)(taskBytes + 0xd7));
    } else if (taskBytes[Enum_ov017_021a9a9c_621] == 2) {
        strcpy((char*)(taskBytes + 0x1ec), (char*)(taskBytes + 0x16c));
    }

    sprintf((char*)(taskBytes + 0x22c), &gStringFormat_ov017_021d781c, (char*)(taskBytes + 0x1ec));

}
