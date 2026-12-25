#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#if defined(jpn)
extern char data_ov013_02188de0[];
extern char data_ov013_02188dfa[];
#define data_ov013_02187db8 data_ov013_02188ce0
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Sprite_02043368_2;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
extern "C" void LoadStringList_020728ac(void* stringList, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize, int, int, int);
struct Struct_0208df10;
extern "C" void ClearSkillEntryList_0208df10(Struct_0208df10* skillEntries);
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" signed char GetVocationSkill_020dd11c(unsigned int vocation, unsigned int index);
struct Struct_0208df20;
extern "C" void LoadSkillEntryList_0208df20(Struct_0208df20* skillEntries, void* allocator, int skillNameFile, int skillNameFileSize, int skills, void* skillCount);
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void DrawSkillEntriesPanelText_ov013_02187a58(void* panel, void* textWindow);
struct BGLayer_0204af14;
struct Struct_0204ae44;
struct BGLayer_0204b988;
struct BGLayer_02020cb8_2;
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);

extern char gSkillUpIconSpritePath_ov013_02187e48[];
extern char gSkillCaptionPath_ov013_02187e61[];
extern char gSkillCaptionFileName_ov013_02187e77[];
extern char gSkillNamePath_ov013_02187e89[];
extern char gSkillNameFileName_ov013_02187e9e[];
extern char gSkillEntriesPanelBGPath_ov013_02187eaf[];
extern const unsigned char data_ov013_02187db8[2];

#define BLDCNT (*(volatile unsigned short*)0x04000050)
#define BLDCNTSUB (*(volatile unsigned short*)0x04001050)

struct Struct_ov013_021870f0 {
    char unknown_0_[0x28];
};

struct Struct_ov013_021870f0_2 {
    char unknown_0_[0x40];
    Struct_ov013_021870f0* pMetatiles_40_;
    char unknown_44_[4];
    unsigned int unknown_48_;
    short metatileCount_4c_;
    unsigned short unknown_4e_;
    unsigned char isSubScreen_50_;
    char unknown_51_[3];
};

struct Struct_ov013_021870f0_3 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov013_021870f0_4 {
    void* unknown_0_;
    void* unknown_4_;
    void* pCharacterData_8_;
    char unknown_c_[0xa8 - 0xc];
    short width_a8_;
    short height_aa_;
    char unknown_ac_[0xb4 - 0xac];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    char unknown_b8_[0xe0 - 0xb8];
};

struct Struct_ov013_021870f0_5 {
#if defined(jpn)
    char unknown_0_[0x8b8];
#else
    char unknown1_0_[0x950];
#endif
    int vocation_950_;
};

struct Struct_ov013_021870f0_6 {
    SafeAllocator* pAllocators_0_;
    char stringList_4_[8];
    char skillEntryTable_c_[8];
    char unknown_14_[0x10];
    unsigned char unknown_24_;
    unsigned char unknown_25_;
    char unknown_26_[2];
    Struct_ov013_021870f0_3 bgLayer_28_;
#if !defined(jpn)
    Struct_ov013_021870f0_2* pSpriteSet_48_;
    Struct_ov013_021870f0* pMetatiles_4c_;
    short* pIconXPositions_50_;
    short* pIconYPositions_54_;
    unsigned char* pIconPalettes_58_;
#endif
    int loadTaskId_5c_;
    unsigned int unknown_60_;
    unsigned char isSubScreen_64_;
    bool isLoaded_65_;
    unsigned char loadStep_66_;
    signed char memberIndex_67_;
};

// USA: LoadSkillEntriesPanel_ov013_021870f0
extern "C" ARM bool LoadSkillEntriesPanel_ov013_021870f0(Struct_ov013_021870f0_6* panel) {
    SafeAllocator* allocators;
    if (panel->isLoaded_65_)
        return true;
    bool isLoaded = true;
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (panel->loadStep_66_ == 0)
    {
#if defined(jpn)
        FontLoader_0208cb08* var3 = GetFontLoader_02094a00();
        ClearLoadedFontSetForSize_02094b3c(var3, 10);
        RequestSingleFontLoad_02094b30(var3, 0x68, 0);
#else
        SafeAllocator* panelAllocators = panel->pAllocators_0_;
        panelAllocators[4].Reset();
        panel->pSpriteSet_48_ = (Struct_ov013_021870f0_2*)panelAllocators[4].Allocate(sizeof(Struct_ov013_021870f0_2));
        panel->pMetatiles_4c_ = (Struct_ov013_021870f0*)panelAllocators[4].Allocate(13 * sizeof(Struct_ov013_021870f0));
        panel->pIconXPositions_50_ = (short*)panelAllocators[4].Allocate(13 * sizeof(short));
        panel->pIconYPositions_54_ = (short*)panelAllocators[4].Allocate(13 * sizeof(short));
        panel->pIconPalettes_58_ = (unsigned char*)panelAllocators[4].Allocate(13);
        ((OBJSpriteSet*)((char*)panel->pSpriteSet_48_))->Reset();
        panel->pSpriteSet_48_->isSubScreen_50_ = panel->isSubScreen_64_;
        Struct_ov013_021870f0_2* spriteSet = panel->pSpriteSet_48_;
        spriteSet->pMetatiles_40_ = panel->pMetatiles_4c_;
        spriteSet->metatileCount_4c_ = 13;
        for (int i = 0; i < 13; i++)
        {
            ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)&panel->pMetatiles_4c_[i]))->Reset();
        }
        for (int i = 0; i < 10; i++)
        {
            panel->pIconXPositions_50_[i] = -1;
            panel->pIconYPositions_54_[i] = -1;
            panel->pIconPalettes_58_[i] = 2;
        }
        panel->loadTaskId_5c_ = loader->QueueLoadFile(gSkillUpIconSpritePath_ov013_02187e48, NULL);
#endif
        isLoaded = false;
        panel->loadStep_66_++;
    }
    else if (panel->loadStep_66_ == 1)
    {
#if defined(jpn)
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) {
            panel->loadStep_66_++;
        }
#else
        if (loader->GetTaskStatus(panel->loadTaskId_5c_))
        {
            SafeAllocator* panelAllocators = panel->pAllocators_0_;
            void* fileName;
            void* pacFile;
            unsigned int pacFileSize;
            loader->GetLoadedFileByID(panel->loadTaskId_5c_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
            for (int i = 0; i < fileCount; i++)
            {
                unsigned int fileSize;
                void* file = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)((int*)&fileSize));
                ((OBJSpriteSet*)(panel->pSpriteSet_48_))->LoadFromNitroFile((void*)(file), fileSize, (SafeAllocator*)(&panelAllocators[4]));
            }
            loader->RemoveTask(panel->loadTaskId_5c_);
            panel->loadTaskId_5c_ = -1;
            panel->loadStep_66_++;
        }
#endif
        isLoaded = false;
    }
    else if (panel->loadStep_66_ == 2)
    {
        loader->MaybeFreeAllocations();
#if defined(jpn)
        panel->loadTaskId_5c_ = loader->QueueLoadFile(data_ov013_02188de0, NULL);
#else
        panel->loadTaskId_5c_ = loader->QueueLoadFileInGP2(gSkillCaptionPath_ov013_02187e61, gSkillCaptionFileName_ov013_02187e77, NULL);
#endif
        isLoaded = false;
        panel->loadStep_66_++;
    }
    else if (panel->loadStep_66_ == 3)
    {
        if (loader->GetTaskStatus(panel->loadTaskId_5c_))
        {
            void* stringFile;
            unsigned int stringFileSize;
            loader->GetLoadedFileByID(panel->loadTaskId_5c_, &stringFile, &stringFileSize);
            SafeAllocator* panelAllocators = panel->pAllocators_0_;
            panelAllocators[3].Reset();
            LoadStringList_020728ac(panel->stringList_4_, &panelAllocators[3], stringFile, stringFileSize, 0, 0, 0);
            loader->RemoveTask(panel->loadTaskId_5c_);
            panel->loadTaskId_5c_ = -1;
            panel->loadStep_66_++;
        }
        isLoaded = false;
    }
    else if (panel->loadStep_66_ == 4)
    {
        ClearSkillEntryList_0208df10((Struct_0208df10*)panel->skillEntryTable_c_);
        loader->MaybeFreeAllocations();
#if defined(jpn)
        panel->loadTaskId_5c_ = loader->QueueLoadFile(data_ov013_02188dfa, NULL);
#else
        panel->loadTaskId_5c_ = loader->QueueLoadFileInGP2(gSkillNamePath_ov013_02187e89, gSkillNameFileName_ov013_02187e9e, NULL);
#endif
        isLoaded = false;
        panel->loadStep_66_++;
    }
    else if (panel->loadStep_66_ == 5)
    {
        if (loader->GetTaskStatus(panel->loadTaskId_5c_))
        {
            void* skillNameFile;
            unsigned int skillNameFileSize;
            loader->GetLoadedFileByID(panel->loadTaskId_5c_, &skillNameFile, &skillNameFileSize);
            SafeAllocator* panelAllocators = panel->pAllocators_0_;
            panelAllocators[2].Reset();
            short* skills = NULL;
            short vocationSkills[5] = {};
            GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), panel->memberIndex_67_);
            if (member != NULL)
            {
                Struct_ov013_021870f0_5* memberData = (Struct_ov013_021870f0_5*)func_02053c6c((unsigned char*)member);
                if (memberData != NULL)
                {
                    for (unsigned char i = 0; i < 5; i++)
                    {
                        vocationSkills[i] = GetVocationSkill_020dd11c((unsigned char)memberData->vocation_950_, i);
                    }
                    skills = vocationSkills;
                }
            }
            LoadSkillEntryList_0208df20((Struct_0208df20*)panel->skillEntryTable_c_, &panelAllocators[2], (int)skillNameFile, skillNameFileSize, (int)skills, (void*)5);
            loader->RemoveTask(panel->loadTaskId_5c_);
            panel->loadTaskId_5c_ = -1;
            panel->loadStep_66_++;
        }
        isLoaded = false;
    }
    else if (panel->loadStep_66_ == 6)
    {
        SafeAllocator* panelAllocators = panel->pAllocators_0_;
        panelAllocators->Reset();
        unsigned char bgIndices[2];
        bgIndices[0] = data_ov013_02187db8[0];
        bgIndices[1] = data_ov013_02187db8[1];
        ((BGLayer*)((BGLayer_02020cb8*)&panel->bgLayer_28_))->Reset();
        panel->bgLayer_28_.isSubScreen_1c_0_ = panel->isSubScreen_64_;
        panel->bgLayer_28_.bgIndex_1c_4_ = bgIndices[panel->isSubScreen_64_];
        ((BGLayer*)(&panel->bgLayer_28_))->SetPriority(0);
        ((BGLayer*)((unsigned char*)&panel->bgLayer_28_))->ConfigureTextMode(0);
        ((BGLayer*)((BGLayer_02020cb8_5*)&panel->bgLayer_28_))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)&panel->bgLayer_28_))->AllocateIndexBuffer((SafeAllocator*)(panelAllocators));
        ((BGLayer*)((BGLayer_0204af38*)&panel->bgLayer_28_))->AllocateSprites(1, (SafeAllocator*)(panelAllocators));
        if (panel->isSubScreen_64_ == 0)
        {
            DISPCNT = (DISPCNT & ~0x1f00) | 0x1200;
            BLDCNT = 0;
        }
        else
        {
            BG0CNTSUB = (BG0CNTSUB & (3 | 0x40)) | (0xf << 8);
            BLDCNTSUB = 0;
        }
        isLoaded = false;
        panel->loadStep_66_++;
    }
    else if (panel->loadStep_66_ == 7)
    {
        loader->MaybeFreeAllocations();
        panel->loadTaskId_5c_ = loader->QueueLoadFile(gSkillEntriesPanelBGPath_ov013_02187eaf, NULL);
        isLoaded = false;
        panel->loadStep_66_++;
    }
    else if (panel->loadStep_66_ == 8)
    {
        if (loader->GetTaskStatus(panel->loadTaskId_5c_))
        {
            void* file;
            void* fileName;
            void* pacFile;
            unsigned int pacFileSize;
            loader->GetLoadedFileByID(panel->loadTaskId_5c_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
            allocators = panel->pAllocators_0_;
            allocators[1].Reset();
            for (int i = 0; i < fileCount; i++)
            {
                unsigned int fileSize;
                file = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)((int*)&fileSize));
                if (file != NULL)
                {
                    if (i == 0)
                    {
                        Struct_ov013_021870f0_4 textWindow;
                        InitTextWindow_0204c684(&textWindow);
                        textWindow.characterAdvance_b4_ = 0xa;
                        textWindow.lineHeight_b6_ = 0xb;
                        textWindow.width_a8_ = 0x20;
                        textWindow.height_aa_ = 0x18;
                        textWindow.pCharacterData_8_ = (char*)file + 0x10;
                        DrawSkillEntriesPanelText_ov013_02187a58(panel, &textWindow);
                    }
                    ((BGLayer*)(&panel->bgLayer_28_))->ProcessGraphicsFile((const void*)file, (SafeAllocator*)(&allocators[1]), fileSize);
                }
            }
            loader->RemoveTask(panel->loadTaskId_5c_);
            panel->loadTaskId_5c_ = -1;
            void* sprite = ((void*)((BGLayer*)((BGLayer_0204af14*)&panel->bgLayer_28_))->GetSprite(0));
            if (sprite != NULL)
                ((BGLayer::Sprite*)((Struct_0204ae44*)sprite))->SwitchPalette(panel->memberIndex_67_);
            ((BGLayer*)((BGLayer_0204b988*)&panel->bgLayer_28_))->BlitSpriteByIndex(0, 0, 0, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&panel->bgLayer_28_))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
            panel->isLoaded_65_ = true;
            panel->loadStep_66_ = 0;
            if (panel->isSubScreen_64_ == 0)
                LoadPartyMemberColors_020dc7e8(4, -1);
            else
                LoadPartyMemberColors_020dc7e8(3, -1);
        }
        isLoaded = false;
    }
    return isLoaded;
}
