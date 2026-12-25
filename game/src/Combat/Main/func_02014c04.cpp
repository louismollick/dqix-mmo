#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "std_library_functions.h"

#if defined(jpn)
#define data_020ef1d6 data_020ef112
#endif
extern char data_020ef1d6[];

// KEEP-NAME
// USA: FinishZoneATSAMBLLoad_02014c04
extern "C" ARM int FinishZoneATSAMBLLoad_02014c04(Zone3D* zone) {
    if (zone->atsAMBLLoadHandle_ < 0) return 1;
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (!loader->GetTaskStatus(zone->atsAMBLLoadHandle_)) return 0;
    if (loader->GetDetailedTaskStatus(zone->atsAMBLLoadHandle_) != 2) {
        loader->RemoveTask(zone->atsAMBLLoadHandle_);
        zone->atsAMBLLoadHandle_ = -1;
        QueueZoneAMDJLoad_020145a8(zone);
        return 1;
    }
    void* fileData;
    unsigned int fileSize;
    const void* entryData;
    unsigned int entrySize;
    char entryName[0x28];
    loader->GetLoadedFileByID(zone->atsAMBLLoadHandle_, &fileData, &fileSize);
    sprintf(entryName, data_020ef1d6, zone->substruct_c_.buffer1);
    if (!GetFileInNarc(fileData, entryName, &entryData, &entrySize, 0)) {
        loader->RemoveTask(zone->atsAMBLLoadHandle_);
        zone->atsAMBLLoadHandle_ = -1;
        QueueZoneAMDJLoad_020145a8(zone);
        return 1;
    }
    func_02014414(zone, entryData, entrySize);
    loader->RemoveTask(zone->atsAMBLLoadHandle_);
    zone->atsAMBLLoadHandle_ = -1;
    QueueZoneAMDJLoad_020145a8(zone);
    return 1;
}
