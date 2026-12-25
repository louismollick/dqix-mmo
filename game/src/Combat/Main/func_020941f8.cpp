#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"

struct Struct_020941f8_2 {
#if defined(jpn)
    char unknown_0_[0x100];
#else
    char unknown1_0_[0x340];
#endif
    int loadTaskId_340_;
#if defined(jpn)
    char unknown_104_[0x138 - 0x104];
#else
    char unknown_344_[0x3c8 - 0x344];
#endif
    unsigned char loadStep_3c8_0_ : 7;
    unsigned char isSubScreen_3c8_7_ : 1;
    char unknown_3c9_[0x3cb - 0x3c9];
    char noticeCount_3cb_;
    char unknown_3cc_;
    unsigned char flags_3cd_;
};

struct Struct_020941f8 {
    char unknown_0_[0x44];
    int charVRAMLoadOffset_44_;
    char unknown_48_[0x50 - 0x48];
    unsigned char isSubScreen_50_;
};

struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

extern "C" unsigned char IsMainScreenOnBottom_020938cc();
extern "C" int GetOBJVRAMSize_020937f0(int isSubScreen);
extern const char gWirelessSignalSpritePath_020f1394[];

// USA: LoadWirelessSignalSprites_020941f8
extern "C" ARM int LoadWirelessSignalSprites_020941f8(struct Struct_020941f8_2* noticeQueue) {
    if ((noticeQueue->flags_3cd_ & 8) == 0 && (noticeQueue->flags_3cd_ & 2) == 0) {
        return 0;
    }
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    unsigned int loadStep = noticeQueue->loadStep_3c8_0_;
    if (loadStep == 0) {
        if (noticeQueue->loadTaskId_340_ >= 0) {
            backgroundLoader->RemoveTask(noticeQueue->loadTaskId_340_);
            noticeQueue->loadTaskId_340_ = -1;
        }
        noticeQueue->loadTaskId_340_ = backgroundLoader->QueueLoadFile(gWirelessSignalSpritePath_020f1394, 0);
        noticeQueue->flags_3cd_ &= ~8;
        noticeQueue->flags_3cd_ |= 2;
        noticeQueue->loadStep_3c8_0_ = noticeQueue->loadStep_3c8_0_ + 1;
    } else {
        void* fileName;
        void* pacFile;
        unsigned int pacFileSize;
        int fileSize;
        if (loadStep == 1 && backgroundLoader->GetTaskStatus(noticeQueue->loadTaskId_340_) != 0) {
            backgroundLoader->GetLoadedFileByID(noticeQueue->loadTaskId_340_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacFile));
            noticeQueue->isSubScreen_3c8_7_ = IsMainScreenOnBottom_020938cc();
            int objVRAMSize = GetOBJVRAMSize_020937f0(noticeQueue->isSubScreen_3c8_7_);
            if (objVRAMSize != 0) {
                struct Struct_020941f8 spriteSet;
                int i;
                ((OBJSpriteSet*)((char*)&spriteSet))->Reset();
                ((OBJSpriteSet*)((char*)&spriteSet))->Reset();
                spriteSet.isSubScreen_50_ = (unsigned char)noticeQueue->isSubScreen_3c8_7_;
                spriteSet.charVRAMLoadOffset_44_ = objVRAMSize - 0xa00;
                for (i = 0; i < fileCount; i++) {
                    void* file;
                    fileSize = 0;
                    file = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)(&fileSize));
                    ((OBJSpriteSet*)(&spriteSet))->LoadFromNitroFile((void*)(file), fileSize, (SafeAllocator*)(0));
                }
                ((OBJSpriteSet*)(&spriteSet))->Destroy();
            }
            backgroundLoader->RemoveTask(noticeQueue->loadTaskId_340_);
            noticeQueue->loadTaskId_340_ = -1;
            noticeQueue->flags_3cd_ &= ~2;
            noticeQueue->loadStep_3c8_0_ = 0;
            if (noticeQueue->noticeCount_3cb_ > 0) {
                noticeQueue->flags_3cd_ |= 1;
            }
        }
    }
    return 1;
}
