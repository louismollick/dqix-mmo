#include <globaldefs.h>
#include "Filesystem/FileIO.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "World/ZoneFeatures.h"

// USA: LoadZoneBPOS_020143d8
extern "C" ARM int LoadZoneBPOS_020143d8(Zone3D* zone, const void* entryData, unsigned int entrySize) {
    SafeAllocator* allocator = zone->pAllocator_68_;
    unsigned int decompressedSize;
    void* decompressed = DecompressLZ77FileIntoScratchSpace(allocator, entryData, &decompressedSize);
    Zone3D_StructPtr_8* savedZoneRecord = zone->pUnknownStruct_8_;
    ((Struct_020134e0*)zone->substruct_6c_)->RunZoneFeatureScript_0201e2b4(allocator, decompressed, decompressedSize);
    zone->pUnknownStruct_8_ = savedZoneRecord;
    return 1;
}
