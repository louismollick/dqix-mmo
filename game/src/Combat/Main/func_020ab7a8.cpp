#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"

extern unsigned char g_fileScratchSpace[0x30000];

struct Struct_02000c9c_11;
extern "C" void ClearErrorScreenRequest_0201155c(struct Struct_02000c9c_11* gameState);
extern "C" int func_02075ca0();
extern "C" void FinishSaveMemoryAccess_02075cb8();

extern "C" int ReadSaveMemory_02075910(int offset, void* destination, unsigned int length, int isAsync);
extern "C" int WriteSaveMemory_02075acc(int offset, void* source, unsigned int length, int isAsync);
extern "C" int ComputeCRC32_01ff85b8(void* bytes, int length);
extern "C" int strcmp(const char* arg0, const char* arg1);

struct Struct_020a94f8_2 {
    int checksum_0_;
    char unknown_4_[0x10];
};
extern "C" int func_020a94f8(struct Struct_020a94f8_2* arg0, int arg1);

struct Struct_020ab7a8_2 {
    int checksum_0_;
    unsigned char flags_4_[4];
    char formatVersion_8_[12];
};

struct Struct_020ab7a8_3 {
    int checksum_0_;
    char payload_4_[0x5c];
};

struct Struct_020ab7a8_4 {
    int checksum_0_;
    char payload_4_[0x6f5c];
};

struct Struct_020ab7a8_5 {
    struct Struct_020ab7a8_2 header_0_;
    struct Struct_020ab7a8_3 wifiSaveBlock_14_;
    struct Struct_020ab7a8_4 body_74_;
};

struct Struct_020ab7a8 {
    unsigned char unknown_0_;
    unsigned char copyStep_1_;
    unsigned char unknown_2_[2];
    struct Struct_020ab7a8_5* saveBuffer_4_;
};

extern "C" char gOldSaveFormatVersion_020f1be8;

// USA: CopySaveOverOtherCopy_020ab7a8
extern "C" ARM int CopySaveOverOtherCopy_020ab7a8(void* progress, int isSecondCopySource) {
    struct Struct_020ab7a8* progressView = (struct Struct_020ab7a8*)progress;
    char testByte;
    char testByteAfterRead;
    struct Struct_020a94f8_2 header;

    if (progressView->copyStep_1_ == 0) {
        ClearErrorScreenRequest_0201155c((struct Struct_02000c9c_11*)GameState::GetInstance());
        if (ReadSaveMemory_02075910(0, &testByte, 1, 0) == 0) {
            return 1;
        }
        BackgroundLoader::FreeAllocationsGlobal();
        progressView->saveBuffer_4_ = (struct Struct_020ab7a8_5*)((unsigned char*)&g_fileScratchSpace[0] + 0x2901c);
        if (ReadSaveMemory_02075910(isSecondCopySource ? 0x8010 : 0x10, progressView->saveBuffer_4_, 0x6fe4, 1) == 0) {
            return 1;
        }
        progressView->copyStep_1_ = 1;
    } else if (progressView->copyStep_1_ == 1) {
        if (func_02075ca0() == 0) {
            return 0;
        }
        FinishSaveMemoryAccess_02075cb8();
        if (ReadSaveMemory_02075910(0, &testByteAfterRead, 1, 0) == 0) {
            return 2;
        }
        if (ComputeCRC32_01ff85b8(&progressView->saveBuffer_4_->header_0_.flags_4_[0], 0x10) != progressView->saveBuffer_4_->header_0_.checksum_0_) {
            return 3;
        }
        if (progressView->saveBuffer_4_->header_0_.flags_4_[1] == 0) {
            return 3;
        }
        if (strcmp(progressView->saveBuffer_4_->header_0_.formatVersion_8_, &gOldSaveFormatVersion_020f1be8) == 0) {
            return 3;
        }
        struct Struct_020ab7a8_5* wifiCheckBuffer = progressView->saveBuffer_4_;
        if (ComputeCRC32_01ff85b8(&wifiCheckBuffer->wifiSaveBlock_14_.payload_4_[0], 0x5c) != wifiCheckBuffer->wifiSaveBlock_14_.checksum_0_) {
            return 3;
        }
        struct Struct_020ab7a8_5* bodyCheckBuffer = progressView->saveBuffer_4_;
        if (ComputeCRC32_01ff85b8(&bodyCheckBuffer->body_74_.payload_4_[0], 0x6f5c) != bodyCheckBuffer->body_74_.checksum_0_) {
            return 3;
        }
        WriteSaveMemory_02075acc(isSecondCopySource ? 0x10 : 0x8010, progressView->saveBuffer_4_, 0x6fe4, 1);
        progressView->copyStep_1_ = 2;
        return 4;
    } else if (progressView->copyStep_1_ == 2) {
        if (func_02075ca0() == 0) {
            return 4;
        }
        FinishSaveMemoryAccess_02075cb8();
        if (isSecondCopySource) {
            if (func_020a94f8(&header, 1) != 0) {
                header.unknown_4_[0] = 0;
                header.checksum_0_ = ComputeCRC32_01ff85b8((char*)&header + 4, 0x10);
                WriteSaveMemory_02075acc(0x10, &header, 0x14, 0);
            }
        }
        progressView->copyStep_1_ = 3;
        return 5;
    } else {
        return 5;
    }
    return 0;
}
