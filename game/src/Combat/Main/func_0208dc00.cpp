#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    char unknown_2c_[0x400];
    unsigned char unknown_42c_;
};

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

extern "C" void* GetZone3D_02012fe4(void);

struct Struct_02108fc8_2 {
    int isFound_0_;
    int pZoneId_4_;
    int pZoneEntryEvent_8_;
};
extern struct Struct_02108fc8_2 gZoneEntryEventScriptContext_02108fc8;
extern int data_020f1248;

// USA: FindZoneEntryEvent_0208dc00
extern "C" ARM int FindZoneEntryEvent_0208dc00(struct Struct_02013fb4* fileData, int fileSize, int zoneEntryEvent) {
    gZoneEntryEventScriptContext_02108fc8.pZoneEntryEvent_8_ = zoneEntryEvent;
    gZoneEntryEventScriptContext_02108fc8.isFound_0_ = 0;
    gZoneEntryEventScriptContext_02108fc8.pZoneId_4_ = *(int*)((char*)GetZone3D_02012fe4() + 8);
    struct Struct_0201f040 script;
    ((Script*)&script)->Initialize();
    ((Script*)&script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f1248);
    ((Script*)((struct Struct_0201f040_2*)&script))->Load(fileData, fileSize);
    ((Script*)((struct Struct_0201f040_3*)&script))->Execute();
    return gZoneEntryEventScriptContext_02108fc8.isFound_0_;
}
