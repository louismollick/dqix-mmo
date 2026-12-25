#include "NitroSDK/Filesystem/OverlayFSManagement.h"
#include "NitroSDK/Filesystem/FSInnerDefs.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/BiosData.h"
#include <globaldefs.h>
#include "host.h"



extern "C" void func_02000970(unsigned int end);

unsigned int GetOverlaySizeOnCartridge(const OverlayMetadata& overlay)
{
    bool isCompressed = overlay.overlayFlags & (1 << OVERLAY_FLAG_COMPRESSED);
    if (!isCompressed)
        return overlay.uncompressedSize;
    return overlay.compressedSize;
}

void InvalidateCacheAndZeroOverlay(const OverlayMetadata &overlay)
{
    unsigned char* startAddr = (unsigned char*)overlay.loadAddress;
    unsigned int copySize = overlay.uncompressedSize;
    unsigned int totalSize = copySize + overlay.bssSectionSize;

    InvalidateInstructionCacheRange((const void*)(startAddr), totalSize);
    InvalidateDataCacheRange(startAddr, totalSize);
    VectorizedMemset(startAddr + copySize, 0, totalSize - copySize);
}

void CreateFileAccessorForOverlay(NitroFileAccessor *outAccessor, const OverlayMetadata &overlay)
{
    NitroFileAccessor temp;
    temp.handle = &data_02111754;
    temp.fileID = overlay.nitroFileID;
    
    // this cast forces the temporary struct to be created on the stack
    // (writing *&temp, or *(&temp), isn't enough)
    *outAccessor = *(NitroFileAccessor*)&temp;
}

bool LoadOverlayMetadataFromNitro(OverlayMetadata *into, bool isArm7,
                unsigned int overlayIdx, NitroHandle *romHandle,
                unsigned int arm9OverlayTableStart, unsigned int arm9OverlayTableSize,
                unsigned int arm7OverlayTableStart, unsigned int arm7OverlayTableSize)
{
    unsigned int offset;
    unsigned int start;
    unsigned int length;

    if (!isArm7)
    {
        start = arm9OverlayTableStart;
        length = arm9OverlayTableSize;
    }
    else
    {
        start = arm7OverlayTableStart;
        length = arm7OverlayTableSize;
    }

    offset = overlayIdx * 0x20;
    if (offset >= length)
        return false;

    NitroVM machine;
    NitroVM_Initialize(&machine);
    // The compiler loves combining shifts into additions, so elides offset by
    // just using start + (overlayIdx << 5). But the target assembly performs
    // the shift early, so some inline assembly can forcefully cancel this optimization

    // equiv to NitroVM_PrepareRead(&machine, romHandle, start + (overlayIdx << 5), start + size, -1)
    if (!NitroVM_PrepareRead(&machine, romHandle, start + offset, start + length, -1))
        return false;

    if (NitroVM_ReadSync(&machine, into, 0x20) != 0x20)
    {
        NitroVM_FinishRead(&machine);
        return false;
    }

    NitroVM_FinishRead(&machine);
    into->isArm7 = isArm7;

    NitroFileAccessor overlayAccessor;
    CreateFileAccessorForOverlay(&overlayAccessor, *into);
    if (!NitroVM_PrepareReadFileByID(&machine, overlayAccessor))
        return false;
    
    into->romStorageOffset = machine.fileInfo.startOffset;
    into->romStorageSize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
    NitroVM_FinishRead(&machine);
    return true;
}

bool LoadOverlayMetadata(OverlayMetadata* into, bool isArm7, unsigned int idx)
{
    Struct_0211173c::ArmOverlayDataTableData* armData = (!isArm7) ? &data_0211173c.arm9Data : &data_0211173c.arm7Data;

    
    const char* source = (const char*)armData->start;
    if (source != NULL)
    {
        unsigned int offset = idx * 0x20;
        if (offset >= armData->size)
            return false;
        const char* shifted;
        OverlayMetadata* copyDst;
        VectorizedInvertedMemcpy(source + offset, into, 0x20);
        into->isArm7 = isArm7;

        NitroVM machine;
        NitroVM_Initialize(&machine);
        NitroFileAccessor accessor;
        CreateFileAccessorForOverlay(&accessor, *into);
        if (!NitroVM_PrepareReadFileByID(&machine, accessor))
            return false;

        into->romStorageOffset = machine.fileInfo.startOffset;
        into->romStorageSize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
        NitroVM_FinishRead(&machine);
        return true;
    }
    else
    {
        CartridgeHeader::OverlayTableValues* overlay = 
            (CartridgeHeader::OverlayTableValues*)BIOS_ADDR_OVERLAY_TABLE_VALUES;
        return LoadOverlayMetadataFromNitro(into, isArm7, idx, &data_02111754,
            overlay->arm9TableStart, overlay->arm9TableSize,
            overlay->arm7TableStart, overlay->arm7TableSize);
    }
}

bool LoadCompressedOverlay(const OverlayMetadata &overlay, NitroVM *machine)
{
    NitroVM_Initialize(machine);
    NitroFileAccessor accessor;
    CreateFileAccessorForOverlay(&accessor, overlay);
    if (!NitroVM_PrepareReadFileByID(machine, accessor))
        return false;
    
    unsigned int cartridgeSize = GetOverlaySizeOnCartridge(overlay);
    InvalidateCacheAndZeroOverlay(overlay);
    if (NitroVM_ReadAsync(machine, (void*)overlay.loadAddress, cartridgeSize) != cartridgeSize)
    {
        NitroVM_FinishRead(machine);
        return false;
    }

    return true;
}

bool LoadCompressedOverlay(const OverlayMetadata& overlay)
{
    NitroVM machine;
    NitroVM_Initialize(&machine);
    NitroFileAccessor accessor;
    CreateFileAccessorForOverlay(&accessor, overlay);
    if (!NitroVM_PrepareReadFileByID(&machine, accessor))
        return false;
    
    unsigned int cartridgeSize = GetOverlaySizeOnCartridge(overlay);
    InvalidateCacheAndZeroOverlay(overlay);
    if (NitroVM_ReadSync(&machine, (void*)overlay.loadAddress, cartridgeSize) != cartridgeSize)
    {
        NitroVM_FinishRead(&machine);
        return false;
    }

    NitroVM_FinishRead(&machine);
    return true;
}

void DecompressAndStaticInitializeOverlay(const OverlayMetadata& overlay)
{
    unsigned int initialSize = GetOverlaySizeOnCartridge(overlay);

    // Decompress the overlay in place
    if (overlay.overlayFlags & (1 << OVERLAY_FLAG_COMPRESSED))
        func_02000970(overlay.loadAddress + initialSize);
    
    host_module_loaded(overlay.overlayIndex);
    OverlayMetadata::StaticInitializer* pInitializer = overlay.staticInitStart;
    OverlayMetadata::StaticInitializer* initializerEnd = overlay.staticInitEnd;
    if (pInitializer < initializerEnd)
    {
        do {
            if (*pInitializer)
                (*pInitializer)();
            pInitializer++;
        } while (pInitializer < initializerEnd);
    }
}
