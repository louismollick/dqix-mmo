#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

struct Struct_02000c9c_19;
struct Struct_02013fb4;

extern "C" void RunMapListScript_0201c724(int zoneId, void* mapListRecord, Struct_02013fb4* fileData, int fileSize);

// USA: FinishZoneMapListLoad_02013fb4
extern "C" ARM int FinishZoneMapListLoad_02013fb4(Zone3D* zone) {
    Zone3D* loadingZone = zone;
    if (loadingZone->mapListLoadHandle_ < 0)
        return 1;

    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (!loader->GetTaskStatus(loadingZone->mapListLoadHandle_))
        return 0;

    void* fileData;
    unsigned int fileSize;
    loader->GetLoadedFileByID(loadingZone->mapListLoadHandle_, &fileData, &fileSize);
    RunMapListScript_0201c724(loadingZone->currentZoneID_, &loadingZone->substruct_c_,
                 static_cast<Struct_02013fb4*>(fileData), fileSize);
    loader->RemoveTask(loadingZone->mapListLoadHandle_);
    loadingZone->mapListLoadHandle_ = -1;
    QueueZoneAMBLLoad_0201403c(loadingZone);
    return 1;
}
