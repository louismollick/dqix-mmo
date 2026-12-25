#include <globaldefs.h>
#include "Filesystem/FileIO.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "World/ZoneFeatures.h"

// USA: LoadZoneBMBL_02014390
extern "C" ARM int LoadZoneBMBL_02014390(Zone3D* zone, const void* entryData, unsigned int entrySize) {
    SafeAllocator* allocator = zone->pAllocator_68_;
    unsigned int decompressedSize;
    void* decompressed = DecompressLZ77FileIntoScratchSpace(allocator, entryData, &decompressedSize);
    Zone3D_StructPtr_8* savedZoneRecord = zone->pUnknownStruct_8_;
    func_0201e248((Struct_020134e0*)zone->substruct_6c_);
    ((Struct_020134e0*)zone->substruct_6c_)->RunZoneFeatureScript_0201e2b4(allocator, decompressed, decompressedSize);
    zone->pUnknownStruct_8_ = savedZoneRecord;
    return 1;
}
