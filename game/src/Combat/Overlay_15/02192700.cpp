#if defined(jpn)
#define data_ov015_021942a2 data_ov015_02194f64
extern const char gPlayerOperationMenuLabel_ov015_jpn_021950a5[];
extern const char gCharacterOperationMenuLabel_ov015_jpn_021950c3[];
extern const char gNoEntriesText_ov015_jpn_021950f0[];
#endif
#include <globaldefs.h>
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "std_library_functions.h"
#include "Resource/BCFG.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_ov015_02192700 { char unknown_0_[0x40]; };

struct Struct_ov015_02192700_2 {
    char unknown_0_[0x62];
    unsigned short visibleRowCount_62_;
    char unknown_64_[0x6d - 0x64];
    unsigned char flags_6d_;
};

struct Struct_ov015_02192700_3 {
    char unknown_0_[0xc];
    char* pName_c_;
};

struct Struct_ov015_02192700_4 {
    struct Struct_ov015_02192700_3* pModel_0_;
    struct Struct_ov015_02192700_4* pNext_4_;
};

struct Struct_ov015_0218bb14 { char* pName_0_; int unknown_4_; };
struct Struct_ov015_0218bb14_2 { void* unknown_0_; struct Struct_ov015_0218bb14* unknown_4_; void* unknown_8_; int presetCount_c_; };

struct Struct_ov015_02192700_5 {
    char* pLabel_0_;
    int unknown_4_;
    short entryId_8_;
};

struct Struct_ov015_02192700_6 {
    int pName_0_;
    int pModelName_4_;
};

struct Struct_ov002_0215a658 {
    int unknown_0_;
    char* pName_4_;
};

struct BCFG;

struct Struct_ov015_02192700_7 {
    int unknown_0_;
    char bcfgData_4_[0x24];
    struct Struct_ov015_02192700_7* pNext_28_;
};

struct Struct_ov015_02192700_8 {
    char unknown_0_[0x2c];
    struct Struct_ov015_02192700_4* pFirstModelNode_2c_;
    void* pCurrentModel_30_;
    struct Struct_ov015_02192700_3* pSelectedModel_34_;
    char unknown_38_[0x3c - 0x38];
    struct Struct_ov015_0218bb14_2 menuTables_3c_;
    char itemTable_4c_[0x64 - 0x4c];
    char monsterTable_64_[0x194 - 0x64];
    int menuMode_194_;
    char unknown_198_[0x19c - 0x198];
    unsigned char infoToggles_19c_[5];
    char unknown_1a1_[0x1a4 - 0x1a1];
    int menuPage_1a4_;
    char unknown_1a8_[0x268 - 0x1a8];
    short pageCursorRows_268_[(0x2c4 - 0x268) / 2];
    struct Struct_ov015_02192700_2 textMenu_2c4_;
    char unknown_332_[0x344 - 0x332];
    struct Struct_ov015_02192700* pMenuEntries_344_;
    int scrollBarHeight_348_;
    float scrollBarStep_34c_;
    unsigned char isRedrawNeeded_350_;
    char unknown_351_[0x354 - 0x351];
    int textColor_354_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
struct Struct_02029634_3;
extern "C" void func_0202a91c(Struct_02029634_3*);
extern "C" void InitTextMenu_02029568(struct Struct_ov015_02192700_2* menu);
extern "C" void func_020294cc(void* arg0, const char* arg1);
extern "C" void InitTextMenuEntry_0202949c(char*);
struct Struct_0202a944_2;
struct Struct_0202a944;
extern "C" void AddTextMenuEntry_0202a944(Struct_0202a944_2*, Struct_0202a944*);
extern "C" struct Struct_ov015_0218bb14* func_ov015_0218bb14(struct Struct_ov015_0218bb14_2* arg0, int arg1);
extern "C" struct Struct_ov015_02192700_5* FindViewerMenuEntry_ov015_02193160(struct Struct_ov015_02192700_8* scene, int menuPage, int* entryIndex);
struct Struct_0206f01c_2;
extern "C" struct Struct_ov015_02192700_6* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" int func_ov015_02190d08(struct Struct_ov015_02192700_8* arg0);
struct ItemTable_0201099c_10;
extern "C" struct Struct_ov002_0215a658* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
struct Struct_ov015_02192700_9;
extern "C" void func_ov015_0219313c(Struct_ov015_02192700_9*, int, int);
struct Struct_ov015_02192700_10;
extern "C" void func_ov015_02193150(Struct_ov015_02192700_10*, int);
extern "C" void func_0202a6c4(struct Struct_ov015_02192700_2* arg0);
extern "C" void OpenTextMenu_0202a8cc(char*, int);
extern "C" struct Struct_ov015_02192700_7* func_ov015_0218f344(void* arg0);

extern AllocatorUnion gMainHeap_02114e20;
extern const char data_ov015_021942a2[];
extern const char gTopMenuTitleLabel_ov015_021943a5[];
extern const char gModelLoadMenuLabel_ov015_021943b0[];
extern const char gModelDeleteMenuLabel_ov015_021943b7[];
extern const char gPlayerMenuLabel_ov015_021943bd[];
extern const char gMonsterMenuLabel_ov015_021943c6[];
extern const char gEffectMenuLabel_ov015_021943d0[];
extern const char gNPCMenuLabel_ov015_021943d9[];
extern const char gMotionCameraMenuLabel_ov015_021943df[];
extern const char gGenderMenuLabel_ov015_021943ef[];
extern const char gFaceMenuLabel_ov015_021943f8[];
extern const char gEyeColorMenuLabel_ov015_021943ff[];
extern const char gSkinColorMenuLabel_ov015_0219440c[];
extern const char gHairstyleMenuLabel_ov015_0219441a[];
extern const char gHairColorMenuLabel_ov015_02194426[];
extern const char gArmorMenuLabel_ov015_02194434[];
extern const char gArmMenuLabel_ov015_0219443d[];
extern const char gTrousersMenuLabel_ov015_02194442[];
extern const char gShoesMenuLabel_ov015_0219444b[];
extern const char gWeaponMenuLabel_ov015_02194452[];
extern const char gShieldMenuLabel_ov015_02194459[];
extern const char gHelmetMenuLabel_ov015_0219445e[];
extern const char gExtendedMotionMenuLabel_ov015_02194463[];
extern const char gEventMotionMenuLabel_ov015_02194470[];
extern const char gSkillMotionMenuLabel_ov015_0219447f[];
extern const char gBuildMenuLabel_ov015_0219448e[];
extern const char gEventMenuLabel_ov015_02194496[];
extern const char gVillagerMenuLabel_ov015_0219449e[];
extern const char gNPCMotionMenuLabel_ov015_021944a9[];
extern const char gGestureMotionMenuLabel_ov015_021944b6[];
extern const char gEventCameraMenuLabel_ov015_021944c5[];
extern const char gSkillCameraMenuLabel_ov015_021944d4[];
extern const char gOptionMenuLabel_ov015_021944e3[];
extern const char gInfoMenuLabel_ov015_021944ec[];
extern const char gMoveMenuLabel_ov015_021944f3[];
extern const char gPresetMenuLabel_ov015_021944fa[];
extern const char gBracketedMenuTitleFormat_ov015_02194503[];
extern const char gMonsterEntryFormat_ov015_02194508[];
extern const char gNoDataText_ov015_0219450f[];
extern const char gCheckedMenuItemPrefix_ov015_02194517[];
extern const char gUncheckedMenuItemPrefix_ov015_0219451b[];
extern const char gMotionMenuLabel_ov015_0219451f[];

static inline const char* inline_ov015_02192700(struct Struct_ov015_02192700_3* arg0) {
    return arg0->pName_c_;
}

// USA: BuildViewerMenu_ov015_02192700
extern "C" ARM void BuildViewerMenu_ov015_02192700(struct Struct_ov015_02192700_8* scene, int textColor) {
    char title[0x80];
    char monsterText[0x100];
    char infoText[0x80];
    int entryIndex;
    int i;

    if (scene->pMenuEntries_344_ != 0) {
        func_02012da4(&gMainHeap_02114e20, scene->pMenuEntries_344_);
        scene->pMenuEntries_344_ = 0;
    }
    scene->textColor_354_ = textColor;
    __clear(title, 0x80);
    func_0202a91c((Struct_02029634_3*)&scene->textMenu_2c4_);
    InitTextMenu_02029568(&scene->textMenu_2c4_);
    scene->textMenu_2c4_.flags_6d_ |= 6;

    if (scene->menuMode_194_ == 0 || scene->menuMode_194_ == 2) {
        switch (scene->menuPage_1a4_) {
        case 0:
            func_020294cc(&scene->textMenu_2c4_, gTopMenuTitleLabel_ov015_021943a5);
            break;
        case 1:
            func_020294cc(&scene->textMenu_2c4_, gModelLoadMenuLabel_ov015_021943b0);
            break;
        case 2:
            func_020294cc(&scene->textMenu_2c4_, gModelDeleteMenuLabel_ov015_021943b7);
            break;
        case 3:
            func_020294cc(&scene->textMenu_2c4_, data_ov015_021942a2);
            break;
        case 4:
            func_020294cc(&scene->textMenu_2c4_, gPlayerMenuLabel_ov015_021943bd);
            break;
        case 6:
            func_020294cc(&scene->textMenu_2c4_, gMonsterMenuLabel_ov015_021943c6);
            break;
        case 7:
            func_020294cc(&scene->textMenu_2c4_, gEffectMenuLabel_ov015_021943d0);
            break;
        case 5:
            func_020294cc(&scene->textMenu_2c4_, gNPCMenuLabel_ov015_021943d9);
            break;
        case 8:
            func_020294cc(&scene->textMenu_2c4_, gMotionCameraMenuLabel_ov015_021943df);
            break;
        case 15:
            func_020294cc(&scene->textMenu_2c4_, gGenderMenuLabel_ov015_021943ef);
            break;
        case 17:
            func_020294cc(&scene->textMenu_2c4_, gFaceMenuLabel_ov015_021943f8);
            break;
        case 18:
            func_020294cc(&scene->textMenu_2c4_, gEyeColorMenuLabel_ov015_021943ff);
            break;
        case 19:
            func_020294cc(&scene->textMenu_2c4_, gSkinColorMenuLabel_ov015_0219440c);
            break;
        case 20:
            func_020294cc(&scene->textMenu_2c4_, gHairstyleMenuLabel_ov015_0219441a);
            break;
        case 21:
            func_020294cc(&scene->textMenu_2c4_, gHairColorMenuLabel_ov015_02194426);
            break;
        case 23:
            func_020294cc(&scene->textMenu_2c4_, gArmorMenuLabel_ov015_02194434);
            break;
        case 24:
            func_020294cc(&scene->textMenu_2c4_, gArmMenuLabel_ov015_0219443d);
            break;
        case 25:
            func_020294cc(&scene->textMenu_2c4_, gTrousersMenuLabel_ov015_02194442);
            break;
        case 26:
            func_020294cc(&scene->textMenu_2c4_, gShoesMenuLabel_ov015_0219444b);
            break;
        case 27:
            func_020294cc(&scene->textMenu_2c4_, gWeaponMenuLabel_ov015_02194452);
            break;
        case 28:
            func_020294cc(&scene->textMenu_2c4_, gShieldMenuLabel_ov015_02194459);
            break;
        case 22:
            func_020294cc(&scene->textMenu_2c4_, gHelmetMenuLabel_ov015_0219445e);
            break;
        case 29:
            func_020294cc(&scene->textMenu_2c4_, gExtendedMotionMenuLabel_ov015_02194463);
            break;
        case 30:
            func_020294cc(&scene->textMenu_2c4_, gEventMotionMenuLabel_ov015_02194470);
            break;
        case 31:
            func_020294cc(&scene->textMenu_2c4_, gSkillMotionMenuLabel_ov015_0219447f);
            break;
        case 16:
            func_020294cc(&scene->textMenu_2c4_, gBuildMenuLabel_ov015_0219448e);
            break;
        case 11:
            func_020294cc(&scene->textMenu_2c4_, gEventMenuLabel_ov015_02194496);
            break;
        case 12:
            func_020294cc(&scene->textMenu_2c4_, gVillagerMenuLabel_ov015_0219449e);
            break;
        case 33:
            func_020294cc(&scene->textMenu_2c4_, gNPCMotionMenuLabel_ov015_021944a9);
            break;
        case 32:
            func_020294cc(&scene->textMenu_2c4_, gGestureMotionMenuLabel_ov015_021944b6);
            break;
        case 13:
            func_020294cc(&scene->textMenu_2c4_, gEventCameraMenuLabel_ov015_021944c5);
            break;
        case 14:
            func_020294cc(&scene->textMenu_2c4_, gSkillCameraMenuLabel_ov015_021944d4);
            break;
        case 34:
#if defined(jpn)
            func_020294cc(&scene->textMenu_2c4_, gPlayerOperationMenuLabel_ov015_jpn_021950a5);
#else
            func_020294cc(&scene->textMenu_2c4_, data_ov015_021942a2);
#endif
            break;
        case 35:
            func_020294cc(&scene->textMenu_2c4_, gOptionMenuLabel_ov015_021944e3);
            break;
        case 36:
#if defined(jpn)
            func_020294cc(&scene->textMenu_2c4_, gCharacterOperationMenuLabel_ov015_jpn_021950c3);
#else
            func_020294cc(&scene->textMenu_2c4_, data_ov015_021942a2);
#endif
            break;
        case 38:
            func_020294cc(&scene->textMenu_2c4_, gInfoMenuLabel_ov015_021944ec);
            break;
        case 39:
            func_020294cc(&scene->textMenu_2c4_, gMoveMenuLabel_ov015_021944f3);
            break;
        case 40:
            func_020294cc(&scene->textMenu_2c4_, gPresetMenuLabel_ov015_021944fa);
            break;
        case 37:
            if (scene->pSelectedModel_34_ != 0) {
                sprintf(title, gBracketedMenuTitleFormat_ov015_02194503, scene->pSelectedModel_34_->pName_c_);
            }
            func_020294cc(&scene->textMenu_2c4_, title);
            break;
        }

        i = 0;
        if (scene->menuPage_1a4_ == 2 || scene->menuPage_1a4_ == 3 || scene->menuPage_1a4_ == 36) {
            struct Struct_ov015_02192700_4* countedNode;
            for (countedNode = scene->pFirstModelNode_2c_; countedNode != 0; countedNode = countedNode->pNext_4_) {
                i++;
            }
            if (i == 0) {
                scene->pMenuEntries_344_ = (struct Struct_ov015_02192700*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, sizeof(struct Struct_ov015_02192700));
            } else {
                scene->pMenuEntries_344_ = (struct Struct_ov015_02192700*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, i * sizeof(struct Struct_ov015_02192700));
            }
            if (i == 0) {
                InitTextMenuEntry_0202949c((char*)scene->pMenuEntries_344_);
#if defined(jpn)
                func_020294cc(scene->pMenuEntries_344_, gNoEntriesText_ov015_jpn_021950f0);
#else
                func_020294cc(scene->pMenuEntries_344_, GetGameString((eGameString)(1000)));
#endif
                AddTextMenuEntry_0202a944((Struct_0202a944_2*)&scene->textMenu_2c4_, (Struct_0202a944*)scene->pMenuEntries_344_);
                i = 1;
            } else {
                struct Struct_ov015_02192700_4* modelNode = scene->pFirstModelNode_2c_;
                for (i = 0; modelNode != 0; i++) {
                    InitTextMenuEntry_0202949c((char*)&scene->pMenuEntries_344_[i]);
                    func_020294cc(&scene->pMenuEntries_344_[i], inline_ov015_02192700(modelNode->pModel_0_));
                    AddTextMenuEntry_0202a944((Struct_0202a944_2*)&scene->textMenu_2c4_, (Struct_0202a944*)&scene->pMenuEntries_344_[i]);
                    modelNode = modelNode->pNext_4_;
                }
            }
        } else if (scene->menuPage_1a4_ == 40) {
            scene->pMenuEntries_344_ = (struct Struct_ov015_02192700*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, scene->menuTables_3c_.presetCount_c_ * sizeof(struct Struct_ov015_02192700));
            for (; i < scene->menuTables_3c_.presetCount_c_; i++) {
                struct Struct_ov015_0218bb14* preset = func_ov015_0218bb14(&scene->menuTables_3c_, i);
                InitTextMenuEntry_0202949c((char*)&scene->pMenuEntries_344_[i]);
                func_020294cc(&scene->pMenuEntries_344_[i], preset->pName_0_);
                AddTextMenuEntry_0202a944((Struct_0202a944_2*)&scene->textMenu_2c4_, (Struct_0202a944*)&scene->pMenuEntries_344_[i]);
            }
        } else {
            struct Struct_ov015_02192700_5* menuEntry;

            entryIndex = 0;
            menuEntry = FindViewerMenuEntry_ov015_02193160(scene, scene->menuPage_1a4_, &entryIndex);
            while (menuEntry != 0) {
                entryIndex++;
                i++;
                menuEntry = FindViewerMenuEntry_ov015_02193160(scene, scene->menuPage_1a4_, &entryIndex);
            }
            scene->pMenuEntries_344_ = (struct Struct_ov015_02192700*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, i * sizeof(struct Struct_ov015_02192700));
            i = 0;
            entryIndex = 0;
            menuEntry = FindViewerMenuEntry_ov015_02193160(scene, scene->menuPage_1a4_, &entryIndex);
            while (menuEntry != 0) {
                InitTextMenuEntry_0202949c((char*)&scene->pMenuEntries_344_[i]);
                if (scene->menuPage_1a4_ == 6) {
                    struct Struct_ov015_02192700_6* monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)scene->monsterTable_64_, menuEntry->entryId_8_);
                    if (monsterData != 0) {
                        __clear(monsterText, 0x100);
                        sprintf(monsterText, gMonsterEntryFormat_ov015_02194508, monsterData->pModelName_4_ + 1, monsterData->pName_0_);
                        func_020294cc(&scene->pMenuEntries_344_[i], monsterText);
                    } else if ((unsigned short)menuEntry->entryId_8_ == 0) {
                        func_020294cc(&scene->pMenuEntries_344_[i], menuEntry->pLabel_0_);
                    } else {
                        func_020294cc(&scene->pMenuEntries_344_[i], gNoDataText_ov015_0219450f);
                    }
                } else if (func_ov015_02190d08(scene) != 0) {
                    struct Struct_ov002_0215a658* item = FindItemData_020dedd0((ItemTable_0201099c_10*)scene->itemTable_4c_, menuEntry->entryId_8_);
                    if (item != 0) {
                        if (item->pName_4_ != 0) {
                            func_020294cc(&scene->pMenuEntries_344_[i], item->pName_4_);
                        } else {
                            func_020294cc(&scene->pMenuEntries_344_[i], menuEntry->pLabel_0_);
                        }
                    } else {
                        func_020294cc(&scene->pMenuEntries_344_[i], menuEntry->pLabel_0_);
                    }
                } else if (scene->menuPage_1a4_ == 38) {
                    unsigned char isChecked;

                    __clear(infoText, 0x80);
                    isChecked = 0;
                    switch (i) {
                    case 0:
                        isChecked = scene->infoToggles_19c_[0];
                        break;
                    case 1:
                        isChecked = scene->infoToggles_19c_[1];
                        break;
                    case 2:
                        isChecked = scene->infoToggles_19c_[2];
                        break;
                    case 3:
                        isChecked = scene->infoToggles_19c_[3];
                        break;
                    case 4:
                        isChecked = scene->infoToggles_19c_[4];
                        break;
                    }
                    if (isChecked != 0) {
                        sprintf(infoText, gCheckedMenuItemPrefix_ov015_02194517);
                    } else {
                        sprintf(infoText, gUncheckedMenuItemPrefix_ov015_0219451b);
                    }
                    strcat(infoText, menuEntry->pLabel_0_);
                    func_020294cc(&scene->pMenuEntries_344_[i], infoText);
                } else {
                    func_020294cc(&scene->pMenuEntries_344_[i], menuEntry->pLabel_0_);
                }
                AddTextMenuEntry_0202a944((Struct_0202a944_2*)&scene->textMenu_2c4_, (Struct_0202a944*)&scene->pMenuEntries_344_[i]);
                i++;
                entryIndex++;
                menuEntry = FindViewerMenuEntry_ov015_02193160(scene, scene->menuPage_1a4_, &entryIndex);
            }
        }
        func_ov015_0219313c((Struct_ov015_02192700_9*)&scene->textMenu_2c4_, 0, i - 1);
        func_ov015_02193150((Struct_ov015_02192700_10*)&scene->textMenu_2c4_, scene->pageCursorRows_268_[scene->menuPage_1a4_]);
        func_0202a6c4(&scene->textMenu_2c4_);
        OpenTextMenu_0202a8cc((char*)&scene->textMenu_2c4_, 1);
    } else {
        struct Struct_ov015_02192700_7* countedPackage;
        struct Struct_ov015_02192700_7* animationPackage;

        func_020294cc(&scene->textMenu_2c4_, gMotionMenuLabel_ov015_0219451f);
        i = 0;
        for (countedPackage = func_ov015_0218f344(scene->pCurrentModel_30_); countedPackage != 0; countedPackage = countedPackage->pNext_28_) {
            struct BCFG* countedBCFG = (struct BCFG*)countedPackage->bcfgData_4_;
            if (countedBCFG != 0) {
                i += countedBCFG->GetNumAnimations();
            }
        }
        scene->pMenuEntries_344_ = (struct Struct_ov015_02192700*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, i * sizeof(struct Struct_ov015_02192700));
        animationPackage = func_ov015_0218f344(scene->pCurrentModel_30_);
        entryIndex = 0;
        for (; animationPackage != 0; animationPackage = animationPackage->pNext_28_) {
            struct BCFG* bcfg = (struct BCFG*)animationPackage->bcfgData_4_;
            if (bcfg != 0) {
                int animationCount = bcfg->GetNumAnimations();
                for (int j = 0; j < animationCount; j++) {
                    const char* animationName = (const char*)bcfg->GetAnimationRecord(j);
                    if (animationName != 0) {
                        InitTextMenuEntry_0202949c((char*)&scene->pMenuEntries_344_[entryIndex]);
                        func_020294cc(&scene->pMenuEntries_344_[entryIndex], animationName);
                        AddTextMenuEntry_0202a944((Struct_0202a944_2*)&scene->textMenu_2c4_, (Struct_0202a944*)&scene->pMenuEntries_344_[entryIndex++]);
                    }
                }
            }
        }
        func_ov015_0219313c((Struct_ov015_02192700_9*)&scene->textMenu_2c4_, 0, i - 1);
        func_ov015_02193150((Struct_ov015_02192700_10*)&scene->textMenu_2c4_, 0);
        func_0202a6c4(&scene->textMenu_2c4_);
        OpenTextMenu_0202a8cc((char*)&scene->textMenu_2c4_, 1);
    }

    int visibleRowCount = scene->textMenu_2c4_.visibleRowCount_62_;
    float visibleFraction = (float)visibleRowCount / (float)i;
    if (visibleFraction > 1.0f) {
        visibleFraction = 1.0f;
    }
    scene->scrollBarHeight_348_ = (int)(156.0f * visibleFraction);
    int hiddenRowCount = i - visibleRowCount;
    scene->scrollBarStep_34c_ = (float)(156 - scene->scrollBarHeight_348_) / (float)hiddenRowCount;
    if (scene->scrollBarHeight_348_ < 4) {
        scene->scrollBarStep_34c_ -= (float)(4 - scene->scrollBarHeight_348_) / (float)hiddenRowCount;
        scene->scrollBarHeight_348_ = 4;
    }
    scene->isRedrawNeeded_350_ = 1;
}
