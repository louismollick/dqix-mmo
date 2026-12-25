#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct Struct_020534ac;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void DrawSkillEntriesPanelText_ov013_02187a58(void* panel, void* textWindow);

struct BGLayer_0204af14;
struct Struct_0204ae44;
struct BGLayer_0204b988;
struct BGLayer_02020cb8_2;

extern const char gSkillEntriesPanelBGPath_ov013_02187eaf[];

struct Struct_ov013_021878b0 {
    char unknown_0_[0x28];
#if defined(jpn)
    char bgLayer_28_[0x20];
#else
    char bgLayer_28_[0x28];
    short* pIconXPositions_50_;
    short* pIconYPositions_54_;
    unsigned char* pIconPalettes_58_;
#endif
    int loadTaskId_5c_;
    char unknown_60_[6];
    unsigned char loadStep_66_;
    signed char memberIndex_67_;
    unsigned char unknown_68_;
    unsigned char flags_69_;
#if !defined(jpn)
    signed char iconIndex_6a_;
#endif
};

struct Struct_ov013_021878b0_2 {
    char unknown_0_[0x8];
    void* pCharacterData_8_;
    char unknown_c_[0xa8 - 0xc];
    unsigned short width_a8_;
    unsigned short height_aa_;
    char unknown_ac_[0xb4 - 0xac];
    unsigned short characterAdvance_b4_;
    unsigned short lineHeight_b6_;
    char unknown_b8_[0xe0 - 0xb8];
};

// USA: ReloadSkillEntriesPanel_ov013_021878b0
extern "C" ARM void ReloadSkillEntriesPanel_ov013_021878b0(Struct_ov013_021878b0* panel) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    unsigned char loadStep = panel->loadStep_66_;

    if (loadStep == 0) {
#if !defined(jpn)
        for (int i = 0; i < 10; i++) {
            panel->pIconXPositions_50_[i] = -1;
            panel->pIconYPositions_54_[i] = -1;
            panel->pIconPalettes_58_[i] = 2;
        }
        panel->iconIndex_6a_ = -1;
#endif
        backgroundLoader->MaybeFreeAllocations();
        panel->loadTaskId_5c_ = backgroundLoader->QueueLoadFile(gSkillEntriesPanelBGPath_ov013_02187eaf, NULL);
        panel->loadStep_66_++;
    } else if (loadStep == 1) {
        if (backgroundLoader->GetTaskStatus(panel->loadTaskId_5c_) != 0) {
            void* fileName;
            void* pacFile;
            unsigned int pacFileSize;
            int fileSize;
            backgroundLoader->GetLoadedFileByID(panel->loadTaskId_5c_, &pacFile, &pacFileSize);
            GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacFile));
            void* graphicsFile = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacFile), 0, (const char**)(&fileName), (unsigned int*)(&fileSize));
            if (graphicsFile != 0) {
                Struct_ov013_021878b0_2 textWindow;
                InitTextWindow_0204c684(&textWindow);
                textWindow.pCharacterData_8_ = (char*)graphicsFile + 0x10;
                textWindow.characterAdvance_b4_ = 0xa;
                textWindow.lineHeight_b6_ = 0xb;
                textWindow.width_a8_ = 0x20;
                textWindow.height_aa_ = 0x18;
                DrawSkillEntriesPanelText_ov013_02187a58(panel, &textWindow);
                ((BGLayer*)panel->bgLayer_28_)->ProcessGraphicsFile((const void*)graphicsFile, (SafeAllocator*)0, fileSize);
            }
            backgroundLoader->RemoveTask(panel->loadTaskId_5c_);
            panel->loadTaskId_5c_ = -1;
            void* sprite = ((void*)((BGLayer*)((struct BGLayer_0204af14*)panel->bgLayer_28_))->GetSprite(0));
            if (sprite != 0) {
                ((BGLayer::Sprite*)((struct Struct_0204ae44*)sprite))->SwitchPalette(panel->memberIndex_67_);
            }
            ((BGLayer*)((struct BGLayer_0204b988*)panel->bgLayer_28_))->BlitSpriteByIndex(0, 0, 0, 0xffff);
            ((BGLayer*)((struct BGLayer_02020cb8_2*)panel->bgLayer_28_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            panel->loadStep_66_ = 0;
            panel->flags_69_ &= ~1;
        }
    }
}
