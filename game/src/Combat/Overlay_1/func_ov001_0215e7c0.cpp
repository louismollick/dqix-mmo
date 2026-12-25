#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"
#include "Filesystem/FileIO.h"



struct BGLayer_02020cb8_5 { char unknown_0_[0x1c]; unsigned char isSubScreen_1c_0_ : 4; unsigned char bgIndex_1c_4_ : 4; };

extern "C" void InitTextWindow_0204c684(void*);

struct TextWindow_0204fbf8_2 {
    char unknown_0_[0x4];
    struct BGLayer_02020cb8* pBGLayer_4_;
    void* pCharacterData_8_;
    char unknown_c_[0xa0 - 0xc];
    int characterDataOffset_a0_;
    int characterDataSize_a4_;
    short width_a8_;
    short height_aa_;
    char unknown_ac_[0xb4 - 0xac];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    char unknown_b8_[0xc4 - 0xb8];
    unsigned char unknown_c4_;
    unsigned char flags_c5_;
    char unknown_c6_[0xe0 - 0xc6];
};
extern "C" void LoadTextWindowCharacterData_0204fbf8(struct TextWindow_0204fbf8_2* textWindow);


extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);

struct Struct_ov001_02153884 { int messageId_0_; int pText_4_; };
struct Struct_ov001_021658d8 { struct Struct_ov001_02153884* pEntries_0_; int entryCount_4_; };
extern "C" void* FindEventMessage_ov001_02153884(struct Struct_ov001_021658d8* messageTable, int messageId);
extern struct Struct_ov001_021658d8 gEventMessageTable_ov001_021658d8;

extern "C" void SetTextWindowCharacterDataOffsetAndId_0204f160(unsigned char* textWindow, int characterDataOffset, int windowId);

#if defined(jpn)
extern "C" void func_02050678(void* arg0, short arg1, int arg2, void* arg3, int arg4, int arg5, short* arg6, short* arg7);
#else
extern "C" void func_0204f41c(void* arg0, short arg1, int arg2, void* arg3, int arg4, int arg5, short* arg6, short* arg7, int arg8);
#endif

// USA: RunDrawTextScreenMessageScriptCommand_ov001_0215e7c0
extern "C" ARM int RunDrawTextScreenMessageScriptCommand_ov001_0215e7c0(void* args) {
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    struct BGLayer_02020cb8 bgLayer;
    ((BGLayer*)(&bgLayer))->Reset();
    bgLayer.isSubScreen_1c_0_ = 1;
    bgLayer.bgIndex_1c_4_ = 0;
    ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
    ((BGLayer*)(&bgLayer))->SetPriority(0);
    ((BGLayer*)((struct BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);

    struct TextWindow_0204fbf8_2 textWindow;
    InitTextWindow_0204c684(&textWindow);
    textWindow.pBGLayer_4_ = &bgLayer;
    textWindow.pCharacterData_8_ = &g_fileScratchSpace;
    textWindow.width_a8_ = 0x20;
    textWindow.height_aa_ = 0x18;
    textWindow.characterDataSize_a4_ = 0x6000;
    textWindow.characterAdvance_b4_ = 0xc;
    textWindow.lineHeight_b6_ = 0x10;
    unsigned char windowFlags = textWindow.flags_c5_;
    textWindow.characterDataOffset_a0_ = 0x60;
    textWindow.flags_c5_ = windowFlags | 0x10;

    int messageId = GetScriptValueAsInt_ov017_021d60f4(args);
    struct Struct_ov001_02153884* messageEntry = (struct Struct_ov001_02153884*)FindEventMessage_ov001_02153884(&gEventMessageTable_ov001_021658d8, messageId);
    if (messageEntry == 0) {
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }

    SetTextWindowCharacterDataOffsetAndId_0204f160((unsigned char*)&textWindow, 0x60, 0);

    short textWidth;
    short textHeight;
#if defined(jpn)
    func_02050678(&textWindow, 0, 0, (void*)messageEntry->pText_4_, 0xc, 0xf, &textWidth, &textHeight);
#else
    func_0204f41c(&textWindow, 0, 0, (void*)messageEntry->pText_4_, 0xc, 0xf, &textWidth, &textHeight, 0);
#endif

    LoadTextWindowCharacterData_0204fbf8(&textWindow);
    BackgroundLoader::RemoveLockGlobal();
    return 1;
}
