#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define REGION_VALUE(j, u) (j)
#else
#define REGION_VALUE(j, u) (u)
#endif

struct Struct_ov002_02168d54_2;
struct Struct_ov002_02168d54_3;
struct Struct_ov002_02168d54_4;
struct Struct_ov002_02168d54_5;
struct Struct_ov002_02168d54_6;
struct Struct_ov002_02168d54_7;
struct Struct_ov002_02168d54_8;
struct Struct_ov002_02168d54_9;
struct Struct_ov002_0215624c_11;

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void InitSkillPointAllocation_ov002_021682c0(char* menu);
void SetSubBrightness(GameResources* resources, int brightness, int duration);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void SuspendMapDisplay_020dc2bc(void);
extern "C" void ClearSkillTable_0209a338(Struct_ov002_02168d54_2* table);
extern "C" void BuildSkillTable_0209a470(Struct_ov002_02168d54_3* table, SafeAllocator* allocator, Struct_ov002_02168d54_4* scriptData, int scriptSize);
int IsSubBrightnessTransitionActive(GameResources* resources);
extern "C" int LoadSkillEntriesPanel_ov013_021870f0(char* panel);
extern "C" void InitSkillPointAllocationWindows_ov013_02184360(char* allocationWindows, int battleUI);
extern "C" void CreateSkillPointAllocationWindowsAllocators_ov013_02184cf0(char* allocationWindows, SafeAllocator* allocator);
extern "C" int GetMemberListEntry_ov002_021574d4(void* menu, int listIndex);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void SetSkillPointAllocationMember_ov013_02184b4c(char* allocationWindows, GameObject* member);
extern "C" void UpdateSkillPointAllocationScreen_ov002_02168354(char* menu);
extern "C" void SetSkillEntriesPanelSkill_ov013_0218782c(char* panel, int memberIndex, int skillRow);
extern "C" void UpdateSkillEntriesPanel_ov013_021870c0(void* panel);
extern "C" void ShowLearnedSkillMessage_ov002_021685bc(char* menu);
extern "C" void UpdateLearnedSkillMessage_ov002_0216885c(char* menu);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void ResetSelectionScript_0209fe9c(char* script);
extern "C" void LoadSelectionScript_0209fee4(Struct_ov002_02168d54_7* script, SafeAllocator* allocator, int scriptData, int scriptSize);
extern "C" void QueueSelectionScriptEntry_0209ff64(Struct_ov002_02168d54_5* script, int entryId);
extern "C" void UpdateSelectionScript_0209ff6c(Struct_ov002_02168d54_6* script);
extern "C" int IsSelectionScriptIdle_ov002_02168c00(unsigned char* script);
extern "C" void DestroySkillEntriesPanel_ov013_02186fa0(char* panel);
extern "C" void AwardScriptAccolades_ov002_021688f8(char* menu);
extern "C" void DestroyStringList_020727ec(Struct_ov002_02168d54_8* stringList);
extern "C" void ClearNounTable_020e5280(void* nounTable);
extern "C" void InitAccoladeDisplay_ov023_021eb138(char* display, int kind);
extern "C" void AllocateAccoladeDisplayBuffers_ov023_021eb080(char* display, SafeAllocator* allocator);
extern "C" void SetAccoladeDisplayEntries_ov023_021eb564(char* display, int entries, int entryCount);
extern "C" void DestroyAccoladeDisplay_ov023_021eb26c(void* display);
extern "C" void ColorEffect_ConfigureAlphaBlend(int control, unsigned int pixel1Source, unsigned int pixel2Source, unsigned int pixel1Alpha, unsigned int pixel2Alpha);
extern "C" void ClearGlobalFlags_020466f4(Struct_ov002_02168d54_9* globalFlags, unsigned int mask);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void func_ov002_0215a938(char* arg0);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char* menu);
extern "C" void SetNextTextWindowBGLayer_0205de24(Struct_ov002_0215624c_11* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void OpenSkillPointsWindows_ov002_02160274(char* menu);

extern char gSkillTablePath_ov002_0216d350;
extern char gSkillAccoladeScriptPath_ov002_0216d368;

// USA: UpdateSkillPointAllocation_ov002_02168d54; JPN: func_ov002_021695d8
#if defined(jpn)
extern "C" ARM void func_ov002_021695d8(char* arg0) {
#else
extern "C" ARM void UpdateSkillPointAllocation_ov002_02168d54(char* arg0) {
#endif
    GameState* gameState = GameState::GetInstance();
    GameResources* resources = (GameResources*)GetResources_0200fb8c((int*)gameState);
    BackgroundLoader* loader = BackgroundLoader::GetInstance();

    if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0) {
        arg0[REGION_VALUE(0x228a, 0x2456)] = 1;
        LoadOverlay_020a1940(OVERLAY_ID(13));
        InitSkillPointAllocation_ov002_021682c0(arg0);
        SetSubBrightness(resources, -0x10, 0xf);
        *(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)) = loader->QueueLoadFile(&gSkillTablePath_ov002_0216d350, NULL);
#if !defined(jpn)
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 1);
        SuspendMapDisplay_020dc2bc();
#endif
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 1) {
        if (*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)) >= 0) {
            if (loader->GetTaskStatus(*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458))) != 0) {
                void* skillFile;
                unsigned int skillFileSize;
                loader->GetLoadedFileByID(*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)), &skillFile, &skillFileSize);
                ClearSkillTable_0209a338((Struct_ov002_02168d54_2*)(arg0 + REGION_VALUE(0x2274, 0x243c)));
                BuildSkillTable_0209a470((Struct_ov002_02168d54_3*)(arg0 + REGION_VALUE(0x2274, 0x243c)), (SafeAllocator*)(arg0 + REGION_VALUE(0x7b4, 0x850)), (Struct_ov002_02168d54_4*)skillFile, skillFileSize);
                loader->RemoveTask(*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)));
                *(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)) = -1;
            }
        } else if (!IsSubBrightnessTransitionActive(resources)) {
#if defined(jpn)
            SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 1);
            SuspendMapDisplay_020dc2bc();
#endif
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 2) {
        if (LoadSkillEntriesPanel_ov013_021870f0(arg0 + REGION_VALUE(0x1bc8, 0x1d04))) {
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 3) {
        SetSubBrightness(resources, 0, 0xf);
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 4) {
        if (!IsSubBrightnessTransitionActive(resources)) {
            ((SafeAllocator*)(arg0 + REGION_VALUE(0x78c, 0x828)))->Reset();
            InitSkillPointAllocationWindows_ov013_02184360(arg0 + REGION_VALUE(0x1c20, 0x1d70), 0);
            CreateSkillPointAllocationWindowsAllocators_ov013_02184cf0(arg0 + REGION_VALUE(0x1c20, 0x1d70), (SafeAllocator*)(arg0 + REGION_VALUE(0x78c, 0x828)));
            *(int*)(arg0 + REGION_VALUE(0x1c38, 0x1d88)) = *(int*)(arg0 + REGION_VALUE(0x19c0, 0x1a68));
            *(short*)(arg0 + REGION_VALUE(0x1c3c, 0x1d8c)) = 0;
            GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, GetMemberListEntry_ov002_021574d4(arg0, *(short*)(arg0 + REGION_VALUE(0x1ad0, 0x1c08))));
            if (member) {
                SetSkillPointAllocationMember_ov013_02184b4c(arg0 + REGION_VALUE(0x1c20, 0x1d70), member);
            }
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 5) {
        UpdateSkillPointAllocationScreen_ov002_02168354(arg0);
#if !defined(jpn)
        int skillRow = *(int*)(arg0 + 0x23cc);
        int memberIndex = GetMemberListEntry_ov002_021574d4(arg0, *(short*)(arg0 + REGION_VALUE(0x1ad0, 0x1c08)));
        SetSkillEntriesPanelSkill_ov013_0218782c(arg0 + REGION_VALUE(0x1bc8, 0x1d04), (signed char)memberIndex, (unsigned char)skillRow);
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
#endif
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 6) {
#if !defined(jpn)
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
#endif
        ShowLearnedSkillMessage_ov002_021685bc(arg0);
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 7) {
#if !defined(jpn)
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
#endif
        UpdateLearnedSkillMessage_ov002_0216885c(arg0);
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 8) {
#if !defined(jpn)
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
#endif
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        if (*(int*)(messageWindow + REGION_VALUE(0x868, 0x998)) != 0) {
            messageWindow[REGION_VALUE(0x17de, 0x19ae)] = 0;
            if (*(int*)(messageWindow + REGION_VALUE(0x870, 0x9a0)) != 3) {
                return;
            }
            if (!g_keyManager.TestKeysPressed(0x203) && !g_touchInput.IsPressed()) {
                return;
            }
        }
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSetForSize_02094b3c(fontLoader, 0xc);
        CancelFontLoad_02094ab0(fontLoader);
        arg0[REGION_VALUE(0x2288, 0x2454)] = 0;
        arg0[REGION_VALUE(0x2289, 0x2455)] = 0;
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        SetSubBrightness(resources, -0x10, 0xf);
        arg0[REGION_VALUE(0x228a, 0x2456)] = 0;
        PushSubOverlay_020a1ef0(1);
        arg0[REGION_VALUE(0x22a2, 0x2472)] = 1;
        arg0[REGION_VALUE(0x1afb, 0x1c33)] = 1;
        arg0[REGION_VALUE(0x22bf, 0x248f)] = 1;
        *(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)) = loader->QueueLoadFile(&gSkillAccoladeScriptPath_ov002_0216d368, NULL);
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 9) {
#if !defined(jpn)
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
#endif
        if (loader->GetTaskStatus(*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458))) != 0) {
            void* scriptFile;
            unsigned int scriptFileSize;
            loader->GetLoadedFileByID(*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)), &scriptFile, &scriptFileSize);
            ((SafeAllocator*)(arg0 + REGION_VALUE(0x78c, 0x828)))->Reset();
            *(char**)(arg0 + REGION_VALUE(0x2290, 0x2460)) = (char*)((SafeAllocator*)(arg0 + REGION_VALUE(0x78c, 0x828)))->Allocate(0xd0);
            ResetSelectionScript_0209fe9c(*(char**)(arg0 + REGION_VALUE(0x2290, 0x2460)));
            LoadSelectionScript_0209fee4(*(Struct_ov002_02168d54_7**)(arg0 + REGION_VALUE(0x2290, 0x2460)), (SafeAllocator*)(arg0 + REGION_VALUE(0x78c, 0x828)), (int)scriptFile, scriptFileSize);
            loader->RemoveTask(*(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)));
            *(int*)(arg0 + REGION_VALUE(0x228c, 0x2458)) = -1;
            QueueSelectionScriptEntry_0209ff64(*(Struct_ov002_02168d54_5**)(arg0 + REGION_VALUE(0x2290, 0x2460)), 100);
            do {
                UpdateSelectionScript_0209ff6c(*(Struct_ov002_02168d54_6**)(arg0 + REGION_VALUE(0x2290, 0x2460)));
            } while (!IsSelectionScriptIdle_ov002_02168c00(*(unsigned char**)(arg0 + REGION_VALUE(0x2290, 0x2460))));
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0xa) {
#if !defined(jpn)
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
#endif
        if (!IsSubBrightnessTransitionActive(resources)) {
            DestroySkillEntriesPanel_ov013_02186fa0(arg0 + REGION_VALUE(0x1bc8, 0x1d04));
            ((SafeAllocator*)(arg0 + REGION_VALUE(0x7b4, 0x850)))->Reset();
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0xb) {
        AwardScriptAccolades_ov002_021688f8(arg0);
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0xc) {
#if !defined(jpn)
        if (*(Struct_ov002_02168d54_8**)(arg0 + 0x2448) != NULL) {
            DestroyStringList_020727ec(*(Struct_ov002_02168d54_8**)(arg0 + 0x2448));
        }
        *(void**)(arg0 + 0x2448) = NULL;
        if (*(void**)(arg0 + 0x244c) != NULL) {
            ClearNounTable_020e5280(*(void**)(arg0 + 0x244c));
        }
        *(void**)(arg0 + 0x244c) = NULL;
#endif
        ((SafeAllocator*)(arg0 + REGION_VALUE(0x7c8, 0x864)))->Reset();
        *(char**)(arg0 + REGION_VALUE(0x2298, 0x2468)) = (char*)((SafeAllocator*)(arg0 + REGION_VALUE(0x7c8, 0x864)))->Allocate(0x44c);
        InitAccoladeDisplay_ov023_021eb138(*(char**)(arg0 + REGION_VALUE(0x2298, 0x2468)), 7);
        AllocateAccoladeDisplayBuffers_ov023_021eb080(*(char**)(arg0 + REGION_VALUE(0x2298, 0x2468)), (SafeAllocator*)(arg0 + REGION_VALUE(0x7c8, 0x864)));
        SetAccoladeDisplayEntries_ov023_021eb564(*(char**)(arg0 + REGION_VALUE(0x2298, 0x2468)), *(int*)(arg0 + REGION_VALUE(0x229c, 0x246c)), *(unsigned char*)(arg0 + REGION_VALUE(0x22a0, 0x2470)));
        char* accoladeDisplay = *(char**)(arg0 + REGION_VALUE(0x2298, 0x2468));
        if (*(unsigned char*)(arg0 + REGION_VALUE(0x22a1, 0x2471)) != 0) {
            *(unsigned short*)(accoladeDisplay + 0x438) |= 0x400;
        } else {
            *(unsigned short*)(accoladeDisplay + 0x438) &= ~0x400;
        }
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0xd) {
        if (*(unsigned short*)(*(char**)(arg0 + REGION_VALUE(0x2298, 0x2468)) + 0x438) & 4) {
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0xe) {
        arg0[REGION_VALUE(0x22a2, 0x2472)] = 0;
        DestroyAccoladeDisplay_ov023_021eb26c(*(void**)(arg0 + REGION_VALUE(0x2298, 0x2468)));
        ((SafeAllocator*)(arg0 + REGION_VALUE(0x78c, 0x828)))->Reset();
        ((SafeAllocator*)(arg0 + REGION_VALUE(0x7c8, 0x864)))->Reset();
        *(void**)(arg0 + REGION_VALUE(0x2298, 0x2468)) = NULL;
        *(int*)(arg0 + REGION_VALUE(0x229c, 0x246c)) = 0;
        arg0[REGION_VALUE(0x22a0, 0x2470)] = 0;
        arg0[REGION_VALUE(0x22a1, 0x2471)] = 0;
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0xf) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestSingleFontLoad_02094b30(fontLoader, 100, 0);
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 0x10) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) {
            *(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) = 100;
            ColorEffect_ConfigureAlphaBlend(0x04000050, 2, 1, 10, 6);
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 100) {
        ClearGlobalFlags_020466f4((Struct_ov002_02168d54_9*)func_020d6c00(), 1);
        PopSubOverlay_020a1f4c(1);
        arg0[REGION_VALUE(0x1afb, 0x1c33)] = 0;
        arg0[REGION_VALUE(0x22bf, 0x248f)] = 0;
        RestartMapDisplay_020dc2d0(0);
        *(int*)(arg0 + REGION_VALUE(0x22ac, 0x247c)) |= 2;
        arg0[REGION_VALUE(0x22aa, 0x247a)] = 0;
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 101) {
        if (!(*(int*)(arg0 + REGION_VALUE(0x22ac, 0x247c)) & 2)) {
            (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
        }
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 102) {
        (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)))++;
    } else if (*(int*)(arg0 + REGION_VALUE(0x1a88, 0x1bc0)) == 103) {
        func_ov002_0215a938(arg0);
        *(int*)(arg0 + REGION_VALUE(0x1a80, 0x1bb8)) = REGION_VALUE(0x20, 0x1f);
        ConfigureMenuCursors_ov002_02161cf0(arg0);
        SetNextTextWindowBGLayer_0205de24((Struct_ov002_0215624c_11*)(arg0 + REGION_VALUE(0xe20, 0xec8)), 0, 2);
        OpenSkillPointsWindows_ov002_02160274(arg0);
    }
}
