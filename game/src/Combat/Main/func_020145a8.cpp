#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

extern "C" int func_0201b5b0(int arg0);
extern "C" int func_0201b5d8(int arg0);

#if defined(jpn)
#define data_020ef156 data_020ef092
#define data_020ef166 data_020ef0a2
#define data_020ef176 data_020ef0b2
#define data_020ef182 data_020ef0be
#endif

extern char data_020ef116[];
extern char data_020ef156[];
extern char data_020ef166[];
extern char data_020ef176[];
extern char data_020ef182[];
extern char data_020ef18e[];

// KEEP-NAME: the ROM symbol here is the mangled C++ name, not a func_ tag.
// USA: QueueZoneAMDJLoad_020145a8
extern "C" void QueueZoneAMDJLoad_020145a8(Zone3D* zone) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    char path[0x14];

    if (func_0201b5b0(zone->currentZoneID_)) {
        int environ = zone->grotto_.GetActiveGrottoEnviron();
        if (environ == 0) environ = 1;
        if (environ > 5) environ = 5;
        sprintf(path, data_020ef156, data_020ef116, environ);
    } else if (func_0201b5d8(zone->currentZoneID_)) {
        int bossEnviron = zone->grotto_.GetActiveGrottoEnviron();
        sprintf(path, data_020ef166, data_020ef116, bossEnviron);
    } else if (zone->currentZoneID_ == 10000 || zone->currentZoneID_ == 10100) {
        if (zone->unknown_42c_ == 0) {
            sprintf(path, data_020ef176, data_020ef116, zone->pUnknownStruct_8_->mapShortName_);
            zone->unknown_42c_++;
        } else if (zone->unknown_42c_ == 1) {
            sprintf(path, data_020ef182, data_020ef116, zone->pUnknownStruct_8_->mapShortName_);
            zone->unknown_42c_++;
        }
    } else {
        sprintf(path, data_020ef18e, data_020ef116, zone->pUnknownStruct_8_->mapShortName_);
    }

    zone->mapAMDJLoadHandle_ = loader->QueueLoadFile(path, NULL);
}
