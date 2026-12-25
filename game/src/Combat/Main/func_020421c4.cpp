#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/GPC.h"
#include "Filesystem/FileIO.h"
#include "std_library_functions.h"
#include "Graphics/BGLayer.h"

struct Struct_020421c4 {
    int unknown_0_;
    short unknown_4_;
    short unknown_6_;
    short unknown_8_;
    char unknown_a_;
};

struct Struct_020421c4_2 {
    char* unknown_0_;
    short unknown_4_;
    char unknown_6_[4];
    unsigned char unknown_a_;
};

struct Struct_020421c4_3 {
    char unknown_0_[8];
    char* unknown_8_;
    char* unknown_c_;
};

struct Struct_020421c4_4;

#if defined(jpn)
#include "Resource/Script.h"

struct Struct_020421c4_5 {
    void* unknown_0_;
    char unknown_4_[0x10];
    void* pMessageText_14_;
    void* pGlyphCodes_18_;
    void* pGlyphText_1c_;
    char unknown_20_[8];
    void* pTextBuffer_28_;
    void* pFirstTextBuffer_2c_;
    void* pSecondTextBuffer_30_;
    char unknown_34_[0x14];
    void* unknown_48_;
    char unknown_4c_[0x1d8];
    void* pSpriteAllocator_224_;
};

struct Struct_020421c4_5* data_02107778;
void* data_02107774;
void* data_02107770;
void* data_0210776c;
void* data_02107768;
void* data_02107764;
void* data_02107760;
void* data_0210775c;
void* data_02107758;
void* data_02107754;
void* data_02107750;
int data_02107820;
void* data_02107748;
void* data_02107744;
void* data_02107800;
void* data_0210777c;

extern SafeAllocator data_0210783c;
extern char data_020f0025;
extern char data_020f0038;
extern char data_020f0050;
extern char data_020f006c;
extern char gFontFileName_jpn_020f0073;
extern char data_020f007a;
extern char data_020f0082;
extern Script::OpcodeLookupEntry data_020efe20[];

extern "C" void func_02094a24(struct Struct_020421c4_4*);
extern "C" void func_0209564c(void*, SafeAllocator*);
extern "C" void func_020952e4(int);
extern "C" void func_02042998(struct Struct_020421c4_3*);

inline void inline_020421c4(void* arg0, void* arg1, unsigned int arg2) {
    data_02107800 = arg0;
    Script var0;
    var0.Initialize();
    var0.SetOpcodeLookup(data_020efe20);
    var0.Load(arg1, arg2);
    var0.Execute();
}

// JPN: CreateMessageWindow_020421c4
extern "C" ARM void CreateMessageWindow_020421c4(SafeAllocator* allocator) {
    unsigned int var14;
    unsigned int tileFileSize;
    struct Struct_020421c4 characterData;
    unsigned int loadedSize;
    unsigned int tileDataSize;
    void* fileData;
    void* allocation;
    struct Struct_020421c4_5* messageWindow;
    unsigned int fontOffset;
    unsigned int var17;
    unsigned int var18;
    unsigned int var16;
    unsigned char* var19;
    unsigned char* loadBuffer;
    unsigned int loadBufferSize;

    allocation = allocator->Allocate(0x400);
    data_0210783c.CreateTypeA(allocation, 0x400);
    data_02107778 = (struct Struct_020421c4_5*)allocator->Allocate(0x1c50);
    data_02107770 = allocator->Allocate(0x1000);
    data_02107778->unknown_0_ = allocator->Allocate(0xe0);
    data_02107758 = allocator->Allocate(0x800);
    data_02107750 = allocator->Allocate(0x140);
    data_02107774 = allocator->Allocate(0x140);
    data_0210775c = allocator->Allocate(0x800);
    data_0210777c = allocator->Allocate(0x800);
    data_02107748 = allocator->Allocate(0x800);
    data_0210776c = allocator->Allocate(0x28);
    BackgroundLoader::AddLockGlobal();

    var14 = 0;
    fileData = LoadFileIntoMemory(&data_020f0025, g_fileScratchSpace, &var14);
    inline_020421c4(data_0210776c, fileData, var14);
    data_02107778->unknown_48_ = data_0210776c;
    tileFileSize = 0;
    fileData = LoadFileIntoMemory(&data_020f0038, g_fileScratchSpace, &tileFileSize);
    ((BGLayer::CharacterData*)(&characterData))->Reset();
    if (fileData != 0) {
        memcpy(&characterData, fileData, 0xc);
    }
    tileDataSize = ((int)((BGLayer::CharacterData*)((struct Struct_020421c4_2*)&characterData))->GetVRAMSize());
    allocation = allocator->Allocate(tileDataSize);
    data_02107744 = allocation;
    memcpy(allocation, (void*)((int)g_fileScratchSpace + 0x10), tileDataSize);

    var18 = 0;
    loadedSize = var18;
    var17 = var18;
    fontOffset = var18;
    loadBuffer = g_fileScratchSpace;
    loadBufferSize = 0x30000;
    ScopedGPCReader gpcReader;
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReader.pGPCFile, &gpcReader.machine, &data_020f0050, loadBuffer, &loadedSize, loadBufferSize, 0, 0)) {
        loadBuffer += loadedSize;
        loadBufferSize -= loadedSize;
        var19 = loadBuffer;
        DecompressFileFromGPCByName(&gpcReader.pGPCFile, &gpcReader.machine, loadBuffer, &loadedSize, loadBufferSize, &data_020f006c);
        fontOffset = (loadedSize + 3) & ~3;
        loadBuffer += fontOffset;
        loadBufferSize -= fontOffset;
        DecompressFileFromGPCByName(&gpcReader.pGPCFile, &gpcReader.machine, loadBuffer, &loadedSize, loadBufferSize, &gFontFileName_jpn_020f0073);
        var17 = (loadedSize + 3) & ~3;
        loadBuffer += var17;
        loadBufferSize -= var17;
        DecompressFileFromGPCByName(&gpcReader.pGPCFile, &gpcReader.machine, loadBuffer, &loadedSize, loadBufferSize, &data_020f007a);
        var18 = (loadedSize + 3) & ~3;
        loadBuffer += var18;
        loadBufferSize -= var18;
        DecompressFileFromGPCByName(&gpcReader.pGPCFile, &gpcReader.machine, loadBuffer, &loadedSize, loadBufferSize, &data_020f0082);
        var16 = (loadedSize + 3) & ~3;
        gpcReader.Reset();
        loadedSize = fontOffset + var17 + var18 + var16;
        memcpy((void*)0x01ff9760, var19, loadedSize);
    }

    BackgroundLoader::RemoveLockGlobal();
    data_0210783c.Reset();
    messageWindow = data_02107778;
    messageWindow->pSpriteAllocator_224_ = &data_0210783c;
    allocation = allocator->Allocate(0x68);
    func_02094a24((struct Struct_020421c4_4*)allocation);
    func_0209564c(allocation, allocator);
    func_020952e4((int)allocation);
    func_02042998((struct Struct_020421c4_3*)0x01ff9760);
    func_02042998((struct Struct_020421c4_3*)((char*)0x01ff9760 + fontOffset));
    func_02042998((struct Struct_020421c4_3*)((char*)0x01ff9760 + fontOffset + var17));
    func_02042998((struct Struct_020421c4_3*)((char*)0x01ff9760 + fontOffset + var17 + var18));
    data_02107754 = (void*)0x01ff9760;
    if ((char*)0x01ff9760 + fontOffset != 0) {
        data_02107760 = (void*)((char*)0x01ff9760 + fontOffset);
    }
    if ((char*)0x01ff9760 + fontOffset + var17 != 0) {
        data_02107764 = (void*)((char*)0x01ff9760 + fontOffset + var17);
    }
    if ((char*)0x01ff9760 + fontOffset + var17 + var18 != 0) {
        data_02107768 = (void*)((char*)0x01ff9760 + fontOffset + var17 + var18);
    }
    data_02107778->pMessageText_14_ = data_02107758;
    data_02107778->pGlyphCodes_18_ = data_02107750;
    data_02107778->pGlyphText_1c_ = data_02107774;
    data_02107778->pTextBuffer_28_ = data_0210775c;
    data_02107778->pFirstTextBuffer_2c_ = data_0210777c;
    data_02107778->pSecondTextBuffer_30_ = data_02107748;
}

void force_data_into_file_section(void)
{
    data_02107820 = 0;
}
#else
struct Struct_020421c4_5 {
    char unknown_0_[0x34];
    void* unknown_34_;
    char unknown_38_[0x10];
    void* unknown_48_;
    void* unknown_4c_;
    void* pGlyphText_50_;
    char unknown_54_[8];
    void* pTextBuffer_5c_;
    void* pFirstTextBuffer_60_;
    void* pSecondTextBuffer_64_;
    char unknown_68_[0x26c];
    void* pSpriteAllocator_2d4_;
};

struct Struct_02107800 {
    void* unknown_0_;
    void* pWindowTiles_4_;
    void* pGlyphCodes_8_;
    void* pSecondTextBuffer_c_;
    void* pFontSet_10_;
    void* pMessageText_14_;
    void* pFirstTextBuffer_18_;
    struct Struct_020421c4_5* pMessageWindow_1c_;
    char unknown_20_[4];
    void* pTextBuffer_24_;
    void* pGlyphText_28_;
};

extern struct Struct_02107800 data_02107800;
extern SafeAllocator data_0210783c;
extern char data_020f000b;
extern char data_020f0023;
extern char gFontFileName_020f003f;

extern "C" void func_02042944(void*);
extern "C" void func_02094a24(struct Struct_020421c4_4*);
extern "C" void func_02094a20(void*, SafeAllocator*);
extern "C" void func_02094a10(int);
extern "C" void func_02042998(struct Struct_020421c4_3*);

// USA: CreateMessageWindow_020421c4
extern "C" ARM void CreateMessageWindow_020421c4(SafeAllocator* allocator) {
    unsigned int tileFileSize;
    struct Struct_020421c4 characterData;
    GPCReadPair gpcReader;
    unsigned int loadedSize;
    unsigned int var4;
    unsigned int headerSize;
    unsigned int tileDataSize;
    void* fileData;
    void* allocation;
    struct Struct_020421c4_5* messageWindow;
    unsigned int fontOffset;
    unsigned char* loadBuffer;
    unsigned int loadBufferSize;

    allocation = allocator->Allocate(0x400);
    data_0210783c.CreateTypeA(allocation, 0x400);
    data_02107800.pMessageWindow_1c_ = (struct Struct_020421c4_5*)allocator->Allocate(0x1e2c);
    data_02107800.unknown_0_ = allocator->Allocate(0xf99);
    data_02107800.pMessageWindow_1c_->unknown_34_ = allocator->Allocate(0xe0);
    data_02107800.pMessageText_14_ = allocator->Allocate(0x960);
    data_02107800.pGlyphCodes_8_ = allocator->Allocate(0x280);
    data_02107800.pGlyphText_28_ = allocator->Allocate(0x280);
    data_02107800.pTextBuffer_24_ = allocator->Allocate(0x960);
    data_02107800.pFirstTextBuffer_18_ = allocator->Allocate(0x960);
    data_02107800.pSecondTextBuffer_c_ = allocator->Allocate(0x960);
    func_02042944(allocator);
    BackgroundLoader::AddLockGlobal();

    tileFileSize = 0;
    fileData = LoadFileIntoMemory(&data_020f000b, g_fileScratchSpace, &tileFileSize);
    ((BGLayer::CharacterData*)(&characterData))->Reset();
    if (fileData != 0) {
        memcpy(&characterData, fileData, 0xc);
    }
    tileDataSize = ((int)((BGLayer::CharacterData*)((struct Struct_020421c4_2*)&characterData))->GetVRAMSize());
    allocation = allocator->Allocate(tileDataSize);
    data_02107800.pWindowTiles_4_ = allocation;
    memcpy(allocation, (void*)((int)g_fileScratchSpace + 0x10), tileDataSize);

    GPCReadPair* gpcReaderPointer = &gpcReader;
    fontOffset = 0;
    loadedSize = fontOffset;
    loadBuffer = g_fileScratchSpace;
    loadBufferSize = 0x30000;
    ZeroInitGPCPointer(&gpcReaderPointer->pGPCFile);
    gpcReaderPointer->ZeroInitializeMachine();
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReader.pGPCFile, &gpcReader.machine, &data_020f0023, loadBuffer, &loadedSize, loadBufferSize, 0, 0)) {
        headerSize = loadedSize;
        DecompressFileFromGPCByName(&gpcReader.pGPCFile, &gpcReader.machine, loadBuffer + headerSize, &loadedSize, loadBufferSize - headerSize, &gFontFileName_020f003f);
        loadBufferSize = (loadedSize + 3) & ~3;
        gpcReader.Reset();
        loadBufferSize = fontOffset + (fontOffset + (fontOffset + loadBufferSize));
        loadedSize = loadBufferSize;
        memcpy((void*)0x01ff9740, loadBuffer + headerSize, loadBufferSize);
    }

    BackgroundLoader::RemoveLockGlobal();
    data_0210783c.Reset();
    messageWindow = data_02107800.pMessageWindow_1c_;
    messageWindow->pSpriteAllocator_2d4_ = &data_0210783c;
    allocation = allocator->Allocate(0x68);
    func_02094a24((struct Struct_020421c4_4*)allocation);
    func_02094a20(allocation, allocator);
    func_02094a10((int)allocation);
    func_02042998((struct Struct_020421c4_3*)((char*)0x01ff9740 + fontOffset));
    if ((char*)0x01ff9740 + fontOffset != 0) {
        data_02107800.pFontSet_10_ = (void*)((char*)0x01ff9740 + fontOffset);
    }
    data_02107800.pMessageWindow_1c_->unknown_48_ = data_02107800.pMessageText_14_;
    data_02107800.pMessageWindow_1c_->unknown_4c_ = data_02107800.pGlyphCodes_8_;
    data_02107800.pMessageWindow_1c_->pGlyphText_50_ = data_02107800.pGlyphText_28_;
    data_02107800.pMessageWindow_1c_->pTextBuffer_5c_ = data_02107800.pTextBuffer_24_;
    data_02107800.pMessageWindow_1c_->pFirstTextBuffer_60_ = data_02107800.pFirstTextBuffer_18_;
    data_02107800.pMessageWindow_1c_->pSecondTextBuffer_64_ = data_02107800.pSecondTextBuffer_c_;
    gpcReader.Reset();
    ZeroDestroyGPCPointer(&gpcReader.pGPCFile);
}
#endif
