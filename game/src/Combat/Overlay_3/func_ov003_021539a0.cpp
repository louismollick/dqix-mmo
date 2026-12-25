#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Graphics/BGLayer.h"
#include "NitroSDK/Cache.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov003_021539a0_2;

struct Struct_ov003_021539a0_3 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov003_021539a0_4 {
    char unknown_0_[8];
    struct Struct_ov003_021539a0_3 levelStats_8_[3];
};

struct Struct_ov003_021539a0_5 {
    short id_0_;
    char unknown_2_[0x14];
    unsigned char flags_16_;
    char unknown_17_;
};

struct Struct_ov003_021539a0_6 {
    int unknown_0_;
    void* pTextWindow_4_;
    struct Struct_ov003_021539a0_5* pGroups_8_;
    char unknown_c_[6];
    short unknown_12_;
    unsigned short groupCount_14_;
    char unknown_16_[0x4a - 0x16];
    short largeFontLineHeight_4a_;
};

struct Struct_ov003_021539a0_7 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

struct Struct_ov003_021539a0_8 {
    char unknown_0_[8];
    void* pCharacterData_8_;
    char unknown_c_[0x9c];
    short width_a8_;
    short height_aa_;
    char unknown_ac_[8];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    short characterAdvanceOverride_b8_;
    short lineAdvanceOverride_ba_;
    char unknown_bc_[0x24];
};

struct Struct_ov003_021539a0 {
    int unknown_0_;
    void* pStringList_4_;
    struct Struct_ov003_021539a0_4* pLevelEntries_8_;
    struct Struct_ov003_021539a0_6* pLayout_c_;
    int displayedVocation_10_;
    int requestedVocation_14_;
    char bgLayer_18_[0x38];
    int loadTaskId_50_;
    int graphicsLoadTaskId_54_;
    char unknown_58_;
    signed char memberIndex_59_;
    char unknown_5a_[2];
    unsigned char step_5c_;
    unsigned char loadFlags_5d_;
};

struct SafeAllocator;
extern "C" void __clear(void*, int);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void* ClearLevelEntries_0208247c(void*);
extern "C" unsigned char* func_02053c6c(unsigned char*);
extern "C" int ReadLevelEntries_02082490(void*, void*, unsigned int, int, int);
struct PacEntry_02020aec;
struct BGLayer_02020cb8_5;
extern "C" void InitTextWindow_0204c684(void*);
struct BGLayer_0204b988;
struct BGLayer_02020cb8_2;
struct Struct_0201099c_3;
extern "C" void* GetMessageWindow_020421a0();
extern "C" void func_02046608(void*, int, char*, char*, int, int, unsigned char);
extern "C" void SetLayoutGroupText_ov023_021e23d0(void*, int, int, unsigned char, unsigned char);
extern "C" int GetSkillStrengthBonus_02085fb4(unsigned char*);
extern "C" int GetSkillAgilityBonus_02086020(unsigned char*);
extern "C" int GetSkillResilienceBonus_0208608c(unsigned char*);
extern "C" int GetSkillDeftnessBonus_020860f8(unsigned char*);
extern "C" int GetSkillCharmBonus_02086164(unsigned char*);
extern "C" int GetSkillMagicalMendingBonus_020861d0(unsigned char*);
extern "C" int GetSkillMagicalMightBonus_0208623c(unsigned char*);
extern "C" int GetSkillMaxHPBonus_020862a8(unsigned char*);
extern "C" int GetSkillMaxMPBonus_02086314(unsigned char*);
extern "C" void SetLayoutGroupNumber_ov023_021e24b0(void*, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void DrawLayoutElements_ov023_021e257c(void*);
extern "C" void* GetResources_0200fb8c(int*);
struct GameResources;
void SetSubBrightness(GameResources*, int, int);

extern char data_ov003_0217fca0[];
extern char data_ov003_0217fcb5[];
extern char data_ov003_0217fcc7[];
extern char data_ov003_0217fcd5[];
extern char data_ov003_0217fcde[];
extern short data_ov003_0217f288[];

#if defined(jpn)
#define data_ov003_0217fca0 data_ov003_0217e520
#define data_ov003_0217f288 data_ov003_0217df8c
extern char data_ov003_0217e520[];
extern short data_ov003_0217df8c[];
#endif

#define CAP999(x) ((x) > 999 ? 999 : (x))

// USA: UpdateVocationDisplay_ov003_021539a0
#if defined(jpn)
extern "C" ARM void UpdateVocationDisplay_ov003_021539a0(struct Struct_ov003_021539a0* vocationDisplay) {
    if (vocationDisplay->memberIndex_59_ < 0) return;
    if (!(vocationDisplay->loadFlags_5d_ & 1)) return;
    struct Struct_ov003_021539a0_2* var0 = (Struct_ov003_021539a0_2*)BackgroundLoader::GetInstance();
    if (vocationDisplay->step_5c_ == 0) {
        char var1[0x18];
        __clear(var1, 0x18);
        sprintf(var1, data_ov003_0217fca0, vocationDisplay->requestedVocation_14_);
        vocationDisplay->loadTaskId_50_ = ((BackgroundLoader*)var0)->QueueLoadFile(var1, (SafeAllocator*)0);
        vocationDisplay->graphicsLoadTaskId_54_ = ((BackgroundLoader*)var0)->QueueLoadFile(data_ov003_0217fcb5, (SafeAllocator*)0);
        vocationDisplay->step_5c_++;
    } else if (vocationDisplay->step_5c_ == 1) {
        if (((BackgroundLoader*)var0)->GetTaskStatus(vocationDisplay->loadTaskId_50_) == 0) return;
        if (((BackgroundLoader*)var0)->GetTaskStatus(vocationDisplay->graphicsLoadTaskId_54_) == 0) return;
        struct Struct_ov003_021539a0_8 var2;
        struct Struct_ov003_021539a0_7 var3;
        int var4[9];
        void* var5;
        unsigned int var6;
        void* var7;
        int var8;
        ((BackgroundLoader*)var0)->GetLoadedFileByID(vocationDisplay->loadTaskId_50_, &var5, &var6);
        void* var9 = GameState::GetInstance();
        unsigned char* var10 = (unsigned char*)((GameState*)var9)->GetPartyMemberByIndex(vocationDisplay->memberIndex_59_);
        ClearLevelEntries_0208247c(vocationDisplay->pLevelEntries_8_);
        unsigned char* var11 = 0;
        unsigned char* var12;
        if (var10 != 0 && var5 != 0) {
            var11 = func_02053c6c(var10);
            ReadLevelEntries_02082490(vocationDisplay->pLevelEntries_8_, var5, var6, *(unsigned short*)(var11 + 0x100 + vocationDisplay->requestedVocation_14_ * 2 + 0x6c), 0);
        }
        ((BackgroundLoader*)var0)->RemoveTask(vocationDisplay->loadTaskId_50_);
        vocationDisplay->loadTaskId_50_ = -1;
        ((BackgroundLoader*)var0)->GetLoadedFileByID(vocationDisplay->graphicsLoadTaskId_54_, &var5, &var6);
        var10 = (unsigned char*)GetFileInPACByIndex((void*)((PacEntry_02020aec*)var5), 0, (const char**)(&var7), (unsigned int*)(&var8));
        if (var10 != 0) {
            var3.isSubScreen_1c_0_ = 1;
            var3.bgIndex_1c_4_ = 0;
            ((BGLayer*)((unsigned char*)&var3))->ConfigureTextMode(0);
            ((BGLayer*)(&var3))->SetPriority(0);
            ((BGLayer*)((BGLayer_02020cb8_5*)&var3))->SetOffset(0, 0);
            var12 = var10 + 0x10;
            InitTextWindow_0204c684(&var2);
            var2.width_a8_ = 0x20;
            var2.height_aa_ = 0x18;
            var2.characterAdvance_b4_ = 0xc;
            var2.pCharacterData_8_ = var12;
            var2.lineHeight_b6_ = 0x10;
            struct Struct_ov003_021539a0_6* var13;
            struct Struct_ov003_021539a0_4* var14;
            int var15;
            void* var16;
            var16 = vocationDisplay->pStringList_4_;
            var15 = vocationDisplay->requestedVocation_14_;
            var14 = vocationDisplay->pLevelEntries_8_;
            var13 = vocationDisplay->pLayout_c_;
            if (var11 != 0) {
                struct Struct_ov003_021539a0_5* var17;
                unsigned short var18;
                unsigned short var19;
                struct Struct_ov003_021539a0_5* var20;
                var20 = var13->pGroups_8_;
                if (var20 == NULL) {
                    var17 = 0;
                } else {
                    var19 = var13->groupCount_14_;
                    if (var19 == 0) {
                        var17 = 0;
                    } else {
                        for (var18 = 0; var18 < var19; var18++) {
                            short var21 = var20[var18].id_0_;
                            if (var21 == 1) {
                                var17 = &var20[var18];
                                goto found;
                            }
                        }
                        var17 = 0;
                    }
                }
            found:
                if (var17) {
                    var17->flags_16_ &= ~1;
                }
                ((BGLayer*)((BGLayer_0204b988*)vocationDisplay->bgLayer_18_))->BlitSpriteByIndex((unsigned char)(var15 + 1) & 0xff, 3, 2, 0xffff);
                ((BGLayer*)((BGLayer_02020cb8_2*)vocationDisplay->bgLayer_18_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
                unsigned char var22 = var15 - 1;
                var2.characterAdvanceOverride_b8_ = 0xa;
                var2.lineAdvanceOverride_ba_ = 0x10;
                unsigned char var23 = var22 + var22 * 2;
                SetLayoutGroupText_ov023_021e23d0(var13, 7, (int)((char*)((StringList*)((Struct_0201099c_3*)var16))->GetString(var23)), 0xc, 0xf);
                SetLayoutGroupText_ov023_021e23d0(var13, 8, (int)((char*)((StringList*)((Struct_0201099c_3*)var16))->GetString((short)(var23 + 1))), 0xc, 0xf);
                SetLayoutGroupText_ov023_021e23d0(var13, 9, (int)((char*)((StringList*)((Struct_0201099c_3*)var16))->GetString((short)(var23 + 2))), 0xc, 0xf);
                int var24 = (var15 & 0xff) * 0xc;
                unsigned char* var25 = var11 + 0x7b8;
                struct Struct_ov003_021539a0_3* var26 = (struct Struct_ov003_021539a0_3*)(var25 + var24);
                var4[0] = CAP999(GetSkillStrengthBonus_02085fb4(var11) + var14->levelStats_8_[0].unknown_0_0_ + var26[0].unknown_0_0_);
                var4[1] = CAP999(GetSkillAgilityBonus_02086020(var11) + var14->levelStats_8_[0].unknown_1_2_ + var26[0].unknown_1_2_);
                var4[2] = CAP999(GetSkillResilienceBonus_0208608c(var11) + var14->levelStats_8_[0].unknown_2_4_ + var26[0].unknown_2_4_);
                var4[3] = CAP999(GetSkillDeftnessBonus_020860f8(var11) + var14->levelStats_8_[1].unknown_0_0_ + var26[1].unknown_0_0_);
                var4[4] = CAP999(GetSkillCharmBonus_02086164(var11) + var14->levelStats_8_[1].unknown_1_2_ + var26[1].unknown_1_2_);
                var4[5] = CAP999(GetSkillMagicalMendingBonus_020861d0(var11) + var14->levelStats_8_[1].unknown_2_4_ + var26[1].unknown_2_4_);
                var4[6] = CAP999(GetSkillMagicalMightBonus_0208623c(var11) + var14->levelStats_8_[2].unknown_0_0_ + var26[2].unknown_0_0_);
                var4[7] = CAP999(GetSkillMaxHPBonus_020862a8(var11) + var14->levelStats_8_[2].unknown_1_2_ + var26[2].unknown_1_2_);
                var4[8] = CAP999(GetSkillMaxMPBonus_02086314(var11) + var14->levelStats_8_[2].unknown_2_4_ + var26[2].unknown_2_4_);
                for (unsigned char var27 = 0; data_ov003_0217f288[var27] >= 0; var27++) {
                    SetLayoutGroupNumber_ov023_021e24b0(var13, data_ov003_0217f288[var27], var4[var27], 8, 0xf, 1, 3, 0, 0);
                }
                var13->pTextWindow_4_ = &var2;
                var13->unknown_12_ = 1;
                DrawLayoutElements_ov023_021e257c(var13);
            }
            CleanInvalidateCacheRange((const void*)(var12), 0x6000);
            LoadToSubBG0CharacterData((const void*)((int)var12), 0, 0x6000);
        }
        ((BackgroundLoader*)var0)->RemoveTask(vocationDisplay->graphicsLoadTaskId_54_);
        vocationDisplay->graphicsLoadTaskId_54_ = -1;
        vocationDisplay->displayedVocation_10_ = vocationDisplay->requestedVocation_14_;
        void* var28 = GetResources_0200fb8c((int*)var9);
        if ((vocationDisplay->loadFlags_5d_ & 2) || !IsBrightnessWithinValidRange((GameResources*)var28, true)) {
            vocationDisplay->loadFlags_5d_ &= ~2;
            vocationDisplay->step_5c_++;
        } else {
            vocationDisplay->loadFlags_5d_ &= ~1;
            vocationDisplay->step_5c_ = 0;
        }
    } else if (vocationDisplay->step_5c_ == 2) {
        SetSubBrightness((GameResources*)(GetResources_0200fb8c((int*)GameState::GetInstance())), 0, 1);
        vocationDisplay->step_5c_ = 0;
        vocationDisplay->loadFlags_5d_ &= ~1;
    }
}
#else
extern "C" ARM void UpdateVocationDisplay_ov003_021539a0(struct Struct_ov003_021539a0* vocationDisplay) {
    if (vocationDisplay->memberIndex_59_ < 0) return;
    if (!(vocationDisplay->loadFlags_5d_ & 1)) return;
    struct Struct_ov003_021539a0_2* backgroundLoader = (Struct_ov003_021539a0_2*)BackgroundLoader::GetInstance();
    if (vocationDisplay->step_5c_ == 0) {
        char filename[0x18];
        __clear(filename, 0x18);
        sprintf(filename, data_ov003_0217fca0, vocationDisplay->requestedVocation_14_);
        vocationDisplay->loadTaskId_50_ = ((BackgroundLoader*)backgroundLoader)->QueueLoadFile(filename, (SafeAllocator*)0);
        vocationDisplay->graphicsLoadTaskId_54_ = ((BackgroundLoader*)backgroundLoader)->QueueLoadFileInGP2(data_ov003_0217fcb5, data_ov003_0217fcc7, (SafeAllocator*)0);
        vocationDisplay->step_5c_++;
    } else if (vocationDisplay->step_5c_ == 1) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(vocationDisplay->loadTaskId_50_) == 0) return;
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(vocationDisplay->graphicsLoadTaskId_54_) == 0) return;
        struct Struct_ov003_021539a0_8 textWindow;
        char text[0x400];
        char description[0x400];
        struct Struct_ov003_021539a0_7 subBG0Layer;
        int stats[9];
        void* fileData;
        unsigned int fileSize;
        void* entryName;
        int entrySize;
        ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(vocationDisplay->loadTaskId_50_, &fileData, &fileSize);
        void* gameState = GameState::GetInstance();
        unsigned char* memberOrEntry = (unsigned char*)((GameState*)gameState)->GetPartyMemberByIndex(vocationDisplay->memberIndex_59_);
        ClearLevelEntries_0208247c(vocationDisplay->pLevelEntries_8_);
        unsigned char* memberData = 0;
        unsigned char* characterData;
        if (memberOrEntry != 0 && fileData != 0) {
            memberData = func_02053c6c(memberOrEntry);
            ReadLevelEntries_02082490(vocationDisplay->pLevelEntries_8_, fileData, fileSize, *(unsigned short*)(memberData + 0x100 + vocationDisplay->requestedVocation_14_ * 2 + 0x6c), 0);
        }
        ((BackgroundLoader*)backgroundLoader)->RemoveTask(vocationDisplay->loadTaskId_50_);
        vocationDisplay->loadTaskId_50_ = -1;
        ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(vocationDisplay->graphicsLoadTaskId_54_, &fileData, &fileSize);
        memberOrEntry = (unsigned char*)GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), 0, (const char**)(&entryName), (unsigned int*)(&entrySize));
        if (memberOrEntry != 0) {
            subBG0Layer.isSubScreen_1c_0_ = 1;
            subBG0Layer.bgIndex_1c_4_ = 0;
            ((BGLayer*)((unsigned char*)&subBG0Layer))->ConfigureTextMode(0);
            ((BGLayer*)(&subBG0Layer))->SetPriority(0);
            ((BGLayer*)((BGLayer_02020cb8_5*)&subBG0Layer))->SetOffset(0, 0);
            characterData = memberOrEntry + 0x10;
            InitTextWindow_0204c684(&textWindow);
            textWindow.width_a8_ = 0x20;
            textWindow.height_aa_ = 0x18;
            textWindow.characterAdvance_b4_ = 0xc;
            textWindow.pCharacterData_8_ = characterData;
            textWindow.lineHeight_b6_ = 0x10;
            struct Struct_ov003_021539a0_6* layout;
            struct Struct_ov003_021539a0_4* levelEntries;
            int requestedVocation;
            void* stringList;
            stringList = vocationDisplay->pStringList_4_;
            requestedVocation = vocationDisplay->requestedVocation_14_;
            levelEntries = vocationDisplay->pLevelEntries_8_;
            layout = vocationDisplay->pLayout_c_;
            if (memberData != 0) {
                struct Struct_ov003_021539a0_5* group;
                unsigned short i;
                unsigned short groupCount;
                struct Struct_ov003_021539a0_5* groups;
                groups = layout->pGroups_8_;
                if (groups == NULL) {
                    group = 0;
                } else {
                    groupCount = layout->groupCount_14_;
                    if (groupCount == 0) {
                        group = 0;
                    } else {
                        for (i = 0; i < groupCount; i++) {
                            short groupId = groups[i].id_0_;
                            if (groupId == 1) {
                                group = &groups[i];
                                goto found;
                            }
                        }
                        group = 0;
                    }
                }
            found:
                if (group) {
                    group->flags_16_ &= ~1;
                }
                ((BGLayer*)((BGLayer_0204b988*)vocationDisplay->bgLayer_18_))->BlitSpriteByIndex((unsigned char)(requestedVocation + 1) & 0xff, 3, 2, 0xffff);
                ((BGLayer*)((BGLayer_02020cb8_2*)vocationDisplay->bgLayer_18_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
                unsigned char vocationIndex = requestedVocation - 1;
                textWindow.characterAdvanceOverride_b8_ = 0xa;
                textWindow.lineAdvanceOverride_ba_ = 0x10;
                layout->largeFontLineHeight_4a_ = 0x10;
                __clear(text, 0x400);
                unsigned char stringId = vocationIndex + vocationIndex * 2;
                char* descriptionEnd = ((char*)((StringList*)((Struct_0201099c_3*)stringList))->GetString((short)(stringId + 2)));
                char* descriptionMiddle = ((char*)((StringList*)((Struct_0201099c_3*)stringList))->GetString((short)(stringId + 1)));
                char* descriptionStart = ((char*)((StringList*)((Struct_0201099c_3*)stringList))->GetString((short)stringId));
                sprintf(description, data_ov003_0217fcd5, descriptionStart, descriptionMiddle, descriptionEnd);
                func_02046608(GetMessageWindow_020421a0(), 0xc, description, text, 0xdc, 0, 1);
                SetLayoutGroupText_ov023_021e23d0(layout, 7, (int)text, 0xc, 0xf);
                SetLayoutGroupText_ov023_021e23d0(layout, 8, (int)data_ov003_0217fcde, 0xc, 0xf);
                SetLayoutGroupText_ov023_021e23d0(layout, 9, (int)data_ov003_0217fcde, 0xc, 0xf);
                SetLayoutGroupText_ov023_021e23d0(layout, 0x14, (int)data_ov003_0217fcde, 0xc, 0xf);
                int seedBonusOffset = (requestedVocation & 0xff) * 0xc;
                unsigned char* seedBonuses = memberData + 0x850;
                struct Struct_ov003_021539a0_3* seedBonus = (struct Struct_ov003_021539a0_3*)(seedBonuses + seedBonusOffset);
                stats[0] = CAP999(GetSkillStrengthBonus_02085fb4(memberData) + levelEntries->levelStats_8_[0].unknown_0_0_ + seedBonus[0].unknown_0_0_);
                stats[1] = CAP999(GetSkillAgilityBonus_02086020(memberData) + levelEntries->levelStats_8_[0].unknown_1_2_ + seedBonus[0].unknown_1_2_);
                stats[2] = CAP999(GetSkillResilienceBonus_0208608c(memberData) + levelEntries->levelStats_8_[0].unknown_2_4_ + seedBonus[0].unknown_2_4_);
                stats[3] = CAP999(GetSkillDeftnessBonus_020860f8(memberData) + levelEntries->levelStats_8_[1].unknown_0_0_ + seedBonus[1].unknown_0_0_);
                stats[4] = CAP999(GetSkillCharmBonus_02086164(memberData) + levelEntries->levelStats_8_[1].unknown_1_2_ + seedBonus[1].unknown_1_2_);
                stats[5] = CAP999(GetSkillMagicalMendingBonus_020861d0(memberData) + levelEntries->levelStats_8_[1].unknown_2_4_ + seedBonus[1].unknown_2_4_);
                stats[6] = CAP999(GetSkillMagicalMightBonus_0208623c(memberData) + levelEntries->levelStats_8_[2].unknown_0_0_ + seedBonus[2].unknown_0_0_);
                stats[7] = CAP999(GetSkillMaxHPBonus_020862a8(memberData) + levelEntries->levelStats_8_[2].unknown_1_2_ + seedBonus[2].unknown_1_2_);
                stats[8] = CAP999(GetSkillMaxMPBonus_02086314(memberData) + levelEntries->levelStats_8_[2].unknown_2_4_ + seedBonus[2].unknown_2_4_);
                for (unsigned char i = 0; data_ov003_0217f288[i] >= 0; i++) {
                    SetLayoutGroupNumber_ov023_021e24b0(layout, data_ov003_0217f288[i], stats[i], 8, 0xf, 1, 3, 0, 0);
                }
                layout->pTextWindow_4_ = &textWindow;
                layout->unknown_12_ = 1;
                DrawLayoutElements_ov023_021e257c(layout);
            }
            CleanInvalidateCacheRange((const void*)(characterData), 0x6000);
            LoadToSubBG0CharacterData((const void*)((int)characterData), 0, 0x6000);
        }
        ((BackgroundLoader*)backgroundLoader)->RemoveTask(vocationDisplay->graphicsLoadTaskId_54_);
        vocationDisplay->graphicsLoadTaskId_54_ = -1;
        vocationDisplay->displayedVocation_10_ = vocationDisplay->requestedVocation_14_;
        void* gameResources = GetResources_0200fb8c((int*)gameState);
        if ((vocationDisplay->loadFlags_5d_ & 2) || !IsBrightnessWithinValidRange((GameResources*)gameResources, true)) {
            vocationDisplay->loadFlags_5d_ &= ~2;
            vocationDisplay->step_5c_++;
        } else {
            vocationDisplay->loadFlags_5d_ &= ~1;
            vocationDisplay->step_5c_ = 0;
        }
    } else if (vocationDisplay->step_5c_ == 2) {
        SetSubBrightness((GameResources*)(GetResources_0200fb8c((int*)GameState::GetInstance())), 0, 1);
        vocationDisplay->step_5c_ = 0;
        vocationDisplay->loadFlags_5d_ &= ~1;
    }
}
#endif
