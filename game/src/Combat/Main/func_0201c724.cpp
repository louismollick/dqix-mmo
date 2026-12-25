#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_02013fb4;

extern int gMapListZoneId_020ef2bc;
extern Script::OpcodeLookupEntry data_020ef2c0[];

struct Struct_020fdc14_5 {
    int unknown_0_;
    void* pMapListRecord_4_;
    int unknown_8_;
};
extern struct Struct_020fdc14_5 gMapListScriptContext_020fdc14;

// USA: RunMapListScript_0201c724
extern "C" ARM void RunMapListScript_0201c724(int zoneId, void* mapListRecord, struct Struct_02013fb4* fileData, int fileSize) {
    Script runner;
    gMapListScriptContext_020fdc14.pMapListRecord_4_ = mapListRecord;
    gMapListZoneId_020ef2bc = zoneId;
    runner.Initialize();
    runner.SetOpcodeLookup(data_020ef2c0);
    runner.Load(fileData, fileSize);
    runner.Execute();
    gMapListScriptContext_020fdc14.pMapListRecord_4_ = 0;
    gMapListZoneId_020ef2bc = -1;
}
