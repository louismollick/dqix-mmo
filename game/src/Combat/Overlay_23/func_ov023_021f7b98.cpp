#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct BGLayer_02020cb8 {
    char unknown_0_[0xc];
    unsigned char unknown_c_;
    unsigned char unknown_d_;
    unsigned short palettesInUse_e_;
    int screenBlocks_10_;
    int screenData_14_;
    int screenSize_18_;
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    unsigned char unknown_1e_;
    unsigned char unknown_1f_;

    unsigned char inline_ov023_021f7b98() { return isSubScreen_1c_0_; }
    unsigned char inline_ov023_021f7b98_2() { return bgIndex_1c_4_; }
    void inline_ov023_021f7b98_3(unsigned char arg0) { isSubScreen_1c_0_ = arg0; }
    void inline_ov023_021f7b98_4(unsigned char arg0) { bgIndex_1c_4_ = arg0; }
};

struct PacEntry_02020cb8_4;

struct PacEntry_02020aec;


struct BGLayer_02020cb8_6;

struct Struct_ov023_021f7b98 {
#if defined(jpn)
    char unknown1_0_[0x24];
#else
    char unknown_0_[0x28];
#endif
    struct BGLayer_02020cb8 bgLayer_28_;
};

// USA: ProcessBackgroundMenuObjectPAC_ov023_021f7b98
extern "C" ARM void ProcessBackgroundMenuObjectPAC_ov023_021f7b98(struct Struct_ov023_021f7b98* object, void* menu, int isMetadataOnly, struct PacEntry_02020aec* pac, unsigned int pacSize) {
    int fileSize;
    void* fileName;
    struct BGLayer_02020cb8 bgLayer;

    if (pac == 0 || pacSize == 0) {
        return;
    }
    int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pac));
    for (int i = 0; i < fileCount; i++) {
        char* fileData = (char*)GetFileInPACByIndex((void*)(pac), i, (const char**)(&fileName), (unsigned int*)(&fileSize));
        if (fileData) {
            ((BGLayer*)(&bgLayer))->Reset();
            bgLayer.inline_ov023_021f7b98_3(object->bgLayer_28_.inline_ov023_021f7b98());
            bgLayer.inline_ov023_021f7b98_4(object->bgLayer_28_.inline_ov023_021f7b98_2());
            if (isMetadataOnly) {
                ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)(fileData));
            } else {
                ((BGLayer*)((struct BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)(fileData));
            }
        }
    }
}
