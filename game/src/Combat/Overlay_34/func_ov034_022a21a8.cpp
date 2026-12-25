// USA: func_ov034_022a21a8 = Ov34BackgroundLoader::Process()
// KEEP-NAME: the linked symbol is the mangled C++ member name, not a func_ tag.
#include "Filesystem/Overlay_34/Ov34BackgroundLoader.h"
#include "Filesystem/GPC.h"
#include "Resource/ResourceMutex.h"

#if defined(jpn)
#define func_020a1ccc func_020a3a44
#endif

#if defined(jpn)
#define func_020a1a40 func_020a37b8
#endif

extern "C"
{
    unsigned int func_01ff860c(const char*);

    void func_020a1a40(int);
    void func_020a1ccc(int);

    void GatherRandomSeed_020c9b10(void* seed);
}

struct AllocatorUnion;
extern "C" void* AllocateRoundedSize_02012d88(struct AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;

extern "C" void _ZN16BackgroundLoader4TaskaSERKS0_(BackgroundLoader::Task* arg0,
                                                   const BackgroundLoader::Task* arg1);
#define TASK_ASSIGN(dst, src) _ZN16BackgroundLoader4TaskaSERKS0_(&(dst), &(src))

extern Struct_ov034_022a2a6c gBackgroundLoader_ov034_022a2a6c;

// USA: func_ov034_022a21a8
int Struct_ov034_022a2a6c::Process()
{
    GPCFile* var0;
    LockResourceMutex();
    ZeroInitGPCPointer(&var0);
    unsigned int var1 = 0;
    while (true)
    {
        flags_78c_0_ = true;
        Task* var2 = &queuedTasks_[0];
        for (int var3 = 0; var3 < numPendingTasks_; var3++, var2++)
        {
            switch (var2->type_)
            {
            case TaskType_LoadOverlay:
            {
                var2->status_ = TaskStatus_InFlight;
                UnlockResourceMutex();
                func_020a1a40(var2->fileLengthOrOverlayID_);
                LockResourceMutex();
                var2->status_ = TaskStatus_Complete;
                break;
            }
            case TaskType_UnloadOverlay:
            {
                var2->status_ = TaskStatus_InFlight;
                UnlockResourceMutex();
                func_020a1ccc(var2->fileLengthOrOverlayID_);
                LockResourceMutex();
                var2->status_ = TaskStatus_Complete;
                break;
            }
            default:
                continue;
            }
            Task* var4 = var2;
            for (int var5 = var3 + 1; var5 < numPendingTasks_; var5++, var4++)
            {
                TASK_ASSIGN(var4[0], var4[1]);
            }
            var2--;
            numPendingTasks_--;
        }

        bool var6 = true;
        if (rightmostAllocationByte_ != 0)
        {
            Task* var7 = &queuedTasks_[0];
            for (int var8 = 0; var8 < numPendingTasks_; var8++, var7++)
            {
                if (var7->externalAllocator_ == NULL && var7->status_ == TaskStatus_Complete)
                {
                    var6 = false;
                    break;
                }
            }
        }
        if (var6)
            rightmostAllocationByte_ = 0;

        if (numPendingTasks_ <= 0)
            goto end;
        if (processLockBits_ != 0)
        {
            flags_78c_0_ = false;
            goto end;
        }

        Task* var9 = NULL;
        if (IsGPCPairValid(&var0, &reader_))
        {
            Task* var10 = &queuedTasks_[0];
            for (int var11 = 0; var11 < numPendingTasks_; var11++, var10++)
            {
                if (var10->status_ == TaskStatus_Fence)
                {
                    flags_78c_0_ = false;
                    goto end;
                }
                else if (var10->status_ == TaskStatus_Unallocated &&
                    var10->type_ == TaskType_LoadFromGP2 &&
                    var1 == func_01ff860c(var10->outerFilename_))
                {
                    flags_78c_0_ = false;
                    var9 = var10;
                    break;
                }
            }
        }

        if (var9 == NULL)
        {
            ResetGPCPair(&var0, &reader_);
            var1 = 0;
            scratchRightArenaUsage_ = 0;
            flagMaybeGP2OperationInFlight_ = false;
            Task* var12 = &queuedTasks_[0];
            for (int var13 = 0; var13 < numPendingTasks_; var13++, var12++)
            {
                if (var12->status_ == TaskStatus_Fence)
                {
                    flags_78c_0_ = false;
                    goto end;
                }
                else if (var12->status_ == TaskStatus_Unallocated)
                {
                    flags_78c_0_ = false;
                    var9 = var12;
                    break;
                }
            }
        }

        if (var9 == NULL)
            goto end;

        var9->status_ = TaskStatus_InFlight;
        Task var14;
        TASK_ASSIGN(var14, *var9);
        flags_78c_3_ = true;
        UnlockResourceMutex();
        char var15[80];
        var14.GetFullFilename(var15);
        var14.pFileData = NULL;
        var14.fileLengthOrOverlayID_ = 0;
        switch (var14.type_)
        {
        case TaskType_LoadFileDefault:
        case TaskType_LoadGP1:
        {
            reader_.ZeroInitialize();
            if (!reader_.Open(var15, false))
                var14.status_ = TaskStatus_LoadFileFailed;
            else
            {
                if (var14.type_ == TaskType_LoadFileDefault)
                    var14.fileLengthOrOverlayID_ = reader_.GetFileSize();
                else
                {
                    CompressionPrefix var16;
                    *(unsigned int*)&var16 = 0;
                    reader_.Read(&var16, 4);
                    var14.fileLengthOrOverlayID_ = var16.GetDecompressedLength();
                    reader_.Seek(0);
                }
                unsigned int var17;
                if (var14.type_ == TaskType_LoadFileDefault)
                    var17 = var14.fileLengthOrOverlayID_;
                else
                    var17 = (var14.fileLengthOrOverlayID_ + 7) & ~3;

                if (var14.externalAllocator_ != NULL)
                {
                    var14.pFileData = var14.externalAllocator_->Allocate(var17);
                    if (var14.pFileData == NULL)
                        var14.status_ = TaskStatus_Unallocated;
                }
                else
                {
                    var14.pFileData = AllocateInScratchSpace(&var14.scratchAlloc_, var17);
                    if (var14.pFileData == NULL)
                        var14.status_ = TaskStatus_Unallocated;
                }

                if (var14.pFileData != NULL && var14.status_ == TaskStatus_InFlight)
                {
                    if (var14.type_ == TaskType_LoadFileDefault)
                    {
                        reader_.Read(var14.pFileData, var14.fileLengthOrOverlayID_);
                    }
                    else
                    {
                        unsigned int var18 = reader_.GetFileSize();
                        reader_.DecompressBytes(var14.pFileData, &var14.fileLengthOrOverlayID_, var18, var17);
                    }
                }
                else
                {
                    FreeScratchSpace(&var14.scratchAlloc_);
                    var14.fileLengthOrOverlayID_ = 0;
                }
                reader_.Close();
            }
            break;
        }
        case TaskType_LoadFromGP2:
        {
            flagMaybeGP2OperationInFlight_ = true;
            GPCFile::Header var19;
            unsigned int var20 = scratchSpaceSize_ - rightmostAllocationByte_ - scratchRightArenaUsage_;
            unsigned char* var21 = (unsigned char*)scratchSpace_ + rightmostAllocationByte_;
            unsigned int var22 = 0;
            bool var23 = false;
            if (!IsGPCPairValid(&var0, &reader_) &&
                !LoadAndDecompressGPCHeaderAndInnerFileInfo(&var0, &reader_, var15, var21, &var22, var20, true, &var23))
            {
                flagMaybeGP2OperationInFlight_ = false;
                if (var23)
                    var14.status_ = TaskStatus_Unallocated;
                else
                    var14.status_ = TaskStatus_LoadFileFailed;
            }
            else
            {
                var1 = func_01ff860c(var14.outerFilename_);
                scratchRightArenaUsage_ += var22;
                unsigned int var24 = GetGPCInnerFileLengthByName(&var0, &reader_, var14.innerFilename_);
                unsigned int var25 = (var24 + 7) & ~3;
                if (var14.externalAllocator_ != NULL)
                {
                    var14.pFileData = var14.externalAllocator_->Allocate(var25);
                    if (var14.pFileData == NULL)
                        var14.status_ = TaskStatus_Unallocated;
                    else
                    {
                        if (!DecompressFileFromGPCByName(&var0, &reader_, var14.pFileData, &var14.fileLengthOrOverlayID_, var25, var14.innerFilename_))
                        {
                            var14.externalAllocator_->Free(var14.pFileData);
                            var14.pFileData = NULL;
                            var14.fileLengthOrOverlayID_ = 0;
                            var14.status_ = TaskStatus_DecompressionFailed;
                        }
                    }
                }
                else
                {
                    var14.pFileData = AllocateInScratchSpace(&var14.scratchAlloc_, var25);
                    if (var14.pFileData == NULL)
                        var14.status_ = TaskStatus_Unallocated;
                    else
                    {
                        if (!DecompressFileFromGPCByName(&var0, &reader_, var14.pFileData, &var14.fileLengthOrOverlayID_, var25, var14.innerFilename_))
                        {
                            FreeScratchSpace(&var14.scratchAlloc_);
                            var14.pFileData = NULL;
                            var14.fileLengthOrOverlayID_ = 0;
                            var14.status_ = TaskStatus_DecompressionFailed;
                        }
                    }
                }
            }
            break;
        }
        }
        if (var14.pFileData != NULL)
        {
            var14.status_ = TaskStatus_Complete;
#if !defined(jpn)
            unsigned int var26[8];
            GatherRandomSeed_020c9b10(var26);
            unsigned int var27 = var26[0] ^ var26[1] ^ var26[2] ^ var26[3] ^ var26[4] ^ var26[5] ^ var26[6] ^ var26[7];
            unsigned int var28 = var27 ^ ((var27 >> 24) ^ (var27 >> 16) ^ (var27 >> 8));
            int var29 = (int)(var28 & 0xff);
            int var30 = var29 ^ ((var29 >> 6) ^ (var29 >> 4) ^ (var29 >> 2));
            if ((unsigned char)(var30 & 3) == 0)
#endif
                AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 8);
        }

        LockResourceMutex();
        flags_78c_3_ = false;
        RefreshCounters();
        Task* var31 = NULL;
        Task* var32 = &queuedTasks_[0];
        for (int var33 = 0; var33 < numPendingTasks_; var33++, var32++)
        {
            if (var32->taskID_ != var14.taskID_)
                continue;

            if (var32->status_ == TaskStatus_InFlight)
                var31 = var32;
            break;
        }

        if (var31 != NULL)
        {
            TASK_ASSIGN(*var31, var14);
        }
        else
        {
            FreeScratchSpace(&var14.scratchAlloc_);
            if (var14.status_ == TaskStatus_Complete && var14.externalAllocator_ != NULL)
                var14.externalAllocator_->Free(var14.pFileData);
            if (IsGPCPairValid(&var0, &reader_))
            {
                ResetGPCPair(&var0, &reader_);
                var1 = 0;
                scratchRightArenaUsage_ = 0;
                flagMaybeGP2OperationInFlight_ = false;
            }
        }

        var14.ZeroInitialize();
    }

end:
    UnlockResourceMutex();
    ResetGPCPair(&var0, &reader_);
    scratchRightArenaUsage_ = 0;
    flagMaybeGP2OperationInFlight_ = false;
    if (numPendingTasks_ <= 0)
        SleepIfResourceMutexNotLocked(5);
    ZeroDestroyGPCPointer(&var0);
    return 0;
}
