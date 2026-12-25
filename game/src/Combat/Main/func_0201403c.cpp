#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

extern "C" int func_0201b5b0(int arg0);
extern "C" int func_0201b5d8(int arg0);

extern char data_020ef106;
extern char data_020ef116;
extern char data_020ef11f;
extern char data_020ef12f;

// USA: QueueZoneAMBLLoad_0201403c
extern "C" ARM void QueueZoneAMBLLoad_0201403c(Zone3D* zone) {
    Zone3D* loadingZone = zone;
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    char path[0x14];

    if (func_0201b5b0(loadingZone->currentZoneID_)) {
        ActiveGrottoClass* grotto = &loadingZone->grotto_;
        int environ = grotto->GetActiveGrottoEnviron();
        if (environ == 0) environ = 1;
        if (environ > 5) environ = 5;
        sprintf(path, &data_020ef106, &data_020ef116, environ);
    } else if (func_0201b5d8(loadingZone->currentZoneID_)) {
        ActiveGrottoClass* var5 = &loadingZone->grotto_;
        int bossEnviron = var5->GetActiveGrottoEnviron();
        sprintf(path, &data_020ef11f, &data_020ef116, bossEnviron);
    } else {
        sprintf(path, &data_020ef12f, &data_020ef116, loadingZone->pUnknownStruct_8_->mapShortName_);
    }

    loadingZone->mapAMBLLoadHandle_ = loader->QueueLoadFile(path, NULL);
}
