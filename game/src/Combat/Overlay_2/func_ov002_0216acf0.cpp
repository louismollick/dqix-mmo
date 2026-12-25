#include <globaldefs.h>
#include "std_library_functions.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define RG(u, j) (j)
#define K(u, j) (j)
#else
#define RG(u, j) (u)
#define K(u, j) (u)
#endif

struct GameState;
struct GameObject;
struct Struct_ov002_0216acf0_4;

extern "C" GameState* _ZN9GameState11GetInstanceEv(void);
extern "C" unsigned int _ZNK9GameState21GetEffectiveDeltaTimeEv(GameState* arg0);
extern "C" int _ZNK9GameState12GetTickCountEv(GameState* arg0);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" Struct_ov002_0216acf0_4* func_0202ae18(void);
extern "C" char* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void _ZN8Vector3iaSERKS_(int* arg0, const void* arg1);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(Struct_ov002_0216acf0_4* wireless, int protagonistObjectIndex);
extern "C" int func_ov002_0216c628(unsigned char*, int);
extern "C" void RebuildMemberListWindows_ov002_0215b6c0(char* menu);
extern "C" void RemoveItemFromHolder_ov002_0215a7b4(char* menu, int holderIndex, int itemId, int heldItemIndex, int isConsumableOnly);
extern "C" void BuildItemUseMessage_ov002_02159900(char* menu, char* request, int isEffectApplied);
extern "C" void func_ov002_0215a0a4(char* arg0, char* arg1, int arg2);
struct Struct_ov002_02157d40_7;
extern "C" void PlaySoundEffect_0205eaa0(Struct_ov002_02157d40_7*, int, int);
extern "C" void InitFieldActionRequest_ov002_02157ce0(char* request);
struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(Struct_ov002_0215624c_11*, unsigned char, unsigned char);
extern "C" void StartMenuMessage_ov002_02161174(char* arg0);
extern "C" void SetItemTransferRequestState_ov002_0216bfd4(char* menu, int requestState);
extern "C" int IsCancelPressed_ov002_02161b48(char* menu, int isTouchCancelAllowed);
extern "C" void SendItemTransferMessage_ov017_021d0198(int messageKind, int giverMemberIndex, int receiverMemberIndex, int itemId);
struct Struct_ov002_02164748;
extern "C" int IsEntryTouchedAgain_0205da38(struct Struct_ov002_02164748* windowManager, int arg1);
extern "C" void func_ov002_0216c28c(char* arg0, int arg1);
struct Struct_ov002_0216acf0;
extern "C" void func_020444bc(Struct_ov002_0216acf0*);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);
extern "C" void RequestPartyMemberPanelRedraw_ov017_0218b5f8(int memberIndex);
struct Struct_ov002_0216acf0_2;
extern "C" char* GetLastOpenedTextWindow_0205d888(Struct_ov002_0216acf0_2*);
extern "C" void ReturnToMenuWindow_ov002_02156ff0(unsigned char*, int);
extern "C" int CountItemsInHolder_ov002_02157108(void*, int);
struct Struct_ov002_02164748_2;
extern "C" void SetCursorTextWindow_0205dee8(Struct_ov002_02164748_2*, int);
struct Struct_ov002_02155960_2;
extern "C" void SetTextWindowPalette_0205deb4(Struct_ov002_02155960_2*, int, int);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char* menu);
extern "C" void CloseItemInfoPanel_ov023_021dca88(char* panel);
extern "C" void SetCursorIndex_0205d7a0(char* windowManager, int index);
extern "C" void BuildItemListWindowText_ov002_0215c988(char* arg0, void* arg1, int arg2);
struct Struct_ov002_0215bba8_3;
#if defined(jpn)
extern "C" void SetTextWindowText_0205d5d0(Struct_ov002_0215bba8_3*, int, int, int);
#define TAE_LAST(x)
#else
extern "C" void SetTextWindowText_0205d5d0(Struct_ov002_0215bba8_3*, int, int, int, unsigned char);
#define TAE_LAST(x) , x
#endif
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char* menu, int windowId, int hasCursorMark);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void ResetMessageWindow_02043204(char* window);
struct Struct_ov002_0216acf0_3;
extern "C" void CloseTextWindows_0205d6a0(Struct_ov002_0216acf0_3*, int);
extern "C" char* FindTextWindow_0205d81c(Struct_ov002_02155960_2*, int);

struct Struct_020fdcb0_2 {
    int currHP_0_;
    int currMP_4_;
    int maxHP_8_;
    int maxMP_c_;
    int unknown_10_[2];
    int statusFlags_18_;
    int unknown_1c_;
};

struct Struct_ov002_0216acf0_5 {
    unsigned char result_0_;
    unsigned char unknown_1_;
    unsigned short amount_2_;
    unsigned char isReplyPending_4_;
    unsigned char unknown_5_;
};

extern Struct_020fdcb0_2 gPartyStatsCache_020fdcb0[];
extern char gSoundEffectManager_02108760;

#define U8(o) (*(unsigned char*)(menu + (o)))
#define S8(o) (*(signed char*)(menu + (o)))
#define S16(o) (*(short*)(menu + (o)))
#define S32(o) (*(int*)(menu + (o)))

static inline int inline_ov002_0216acf0(int arg0, int arg1) { return (arg0 | arg1) != 0; }

static inline int inline_ov002_0216acf0_2(char* arg0) { return *(int*)(arg0 + RG(0x998, 0x868)) == 0; }

// USA: UpdateMenuMessage_ov002_0216acf0
extern "C" ARM void UpdateMenuMessage_ov002_0216acf0(char* menu) {
    if (U8(RG(0x1cc5, 0x1b89)) != 0) {
        U8(RG(0x1cc5, 0x1b89)) = 0;
        return;
    }

    GameState* gameState = _ZN9GameState11GetInstanceEv();
    char* messageWindow = GetMessageWindow_020421a0();
    Struct_ov002_0216acf0_4* wireless = func_0202ae18();

    int hpSum = 0;
    int mpSum = 0;
    int statusFlagsSum = 0;
    for (int i = 0; i < 4; i++) {
        Struct_020fdcb0_2* stats = &gPartyStatsCache_020fdcb0[i];
        if (stats->currHP_0_ >= 0) hpSum += stats->currHP_0_;
        if (stats->currMP_4_ >= 0) mpSum += stats->currMP_4_;
        if (stats->maxHP_8_ >= 0) hpSum += stats->maxHP_8_;
        if (stats->maxMP_c_ >= 0) mpSum += stats->maxMP_c_;
        statusFlagsSum += stats->statusFlags_18_;
    }
    if (!(S16(RG(0x2548, 0x2370)) == hpSum && S16(RG(0x254a, 0x2372)) == mpSum && S32(RG(0x254c, 0x2374)) == statusFlagsSum)) {
        if (S32(RG(0x1bc0, 0x1a88)) != 0) {
            RebuildMemberListWindows_ov002_0215b6c0(menu);
        }
    }
    S16(RG(0x2548, 0x2370)) = hpSum;
    S16(RG(0x254a, 0x2372)) = mpSum;
    S32(RG(0x254c, 0x2374)) = statusFlagsSum;

    if (U8(RG(0x2522, 0x2352)) != 0 && S32(RG(0x1bc0, 0x1a88)) != 0) {
        if (S32(RG(0x1bc0, 0x1a88)) != 0) {
            S32(RG(0x2530, 0x2360)) = S32(RG(0x2530, 0x2360)) + _ZNK9GameState21GetEffectiveDeltaTimeEv(gameState);
            if (S32(RG(0x2530, 0x2360)) > 10000) {
                S32(RG(0x2530, 0x2360)) = 10000;
            }
        }
        char* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, S8(RG(0x1c21, 0x1ae9)));
        if (partyMemberBase != 0) {
            int position[3];
            _ZN8Vector3iaSERKS_(position, partyMemberBase + 0x44);
            if (position[0] != S32(RG(0x2524, 0x2354)) || position[1] != S32(RG(0x2528, 0x2358)) || position[2] != S32(RG(0x252c, 0x235c)) || U8(RG(0x2523, 0x2353)) != 0) {
                *(unsigned int*)(partyMemberBase + RG(0x18c, 0x180)) &= ~1;
                U8(RG(0x2523, 0x2353)) = 1;
            }
        }
    }

    *(unsigned char*)(messageWindow + RG(0x19ae, 0x17de)) = 0;

    int step = S32(RG(0x1bc0, 0x1a88));
    if (step == 0) {
        if (U8(RG(0x1c7a, 0x1b3e)) == 0 || U8(RG(0x1c7b, 0x1b3f)) == 10) {
            goto reset;
        }
        int tickCount = _ZNK9GameState12GetTickCountEv(_ZN9GameState11GetInstanceEv());
        if (tickCount == 0) tickCount = 1;
        if (U8(RG(0x1c7b, 0x1b3f)) == 0x14) {
            int hasDisconnectedPlayer = 0;
            for (int i = 0; i < U8(RG(0x1ccb, 0x1b8f)); i++) {
                if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, *(signed char*)(menu + i + RG(0x1ccc, 0x1b90)))) {
                    hasDisconnectedPlayer = 1;
                    break;
                }
            }
            if (func_ov002_0216c628((unsigned char*)menu, tickCount) == 0 || hasDisconnectedPlayer != 0) {
                Struct_ov002_0216acf0_5* effectResults = (Struct_ov002_0216acf0_5*)(menu + RG(0xcd0 + 0x1000, 0x1b94));
                Struct_ov002_0216acf0_5* addedEffectResults = (Struct_ov002_0216acf0_5*)(menu + RG(0xe8 + 0x1c00, 0x1bac));
                for (int i = 0; i < U8(RG(0x1ccb, 0x1b8f)); i++) {
                    if (effectResults[i].isReplyPending_4_ != 0 || addedEffectResults[i].isReplyPending_4_ != 0) {
                        effectResults[i].result_0_ = 0;
                        effectResults[i].amount_2_ = 0;
                        addedEffectResults[i].result_0_ = 0;
                        addedEffectResults[i].amount_2_ = 0;
                    }
                }
                U8(RG(0x1c7b, 0x1b3f)) = 0x15;
            }
        }
        if (U8(RG(0x1c7b, 0x1b3f)) == 0x15) {
            Struct_ov002_0216acf0_5* effectResults = (Struct_ov002_0216acf0_5*)(menu + RG(0xcd0 + 0x1000, 0x1b94));
            Struct_ov002_0216acf0_5* addedEffectResults = (Struct_ov002_0216acf0_5*)(menu + RG(0xe8 + 0x1c00, 0x1bac));
            int isEffectApplied = 0;
            for (int i = 0; i < U8(RG(0x1ccb, 0x1b8f)); i++) {
                if (effectResults[i].result_0_ == 3 || addedEffectResults[i].result_0_ == 3) {
                    isEffectApplied = 1;
                }
            }
            if (U8(RG(0x1cc6, 0x1b8a)) != 0) {
                if (isEffectApplied != 0) {
                    RemoveItemFromHolder_ov002_0215a7b4(menu, S8(RG(0x1c20, 0x1ae8)), S16(RG(0x1c22, 0x1aea)), S16(RG(0x1be8, 0x1ab0)), 1);
                }
                BuildItemUseMessage_ov002_02159900(menu, menu + RG(0xc8 + 0x1c00, 0x1b8c), isEffectApplied);
                if (S32(RG(0x1d00, 0x1bc4)) != 0) {
                    S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
                    S32(RG(0x1bbc, 0x1a84)) = K(0x2b, 0x2e);
                } else {
                    S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
                    S32(RG(0x1bbc, 0x1a84)) = 5;
                }
            }
            if (U8(RG(0x1cc7, 0x1b8b)) != 0) {
                func_ov002_0215a0a4(menu, menu + RG(0xc8 + 0x1c00, 0x1b8c), isEffectApplied);
                PlaySoundEffect_0205eaa0((Struct_ov002_02157d40_7*)&gSoundEffectManager_02108760, 100, 0);
                if (S32(RG(0x1d00, 0x1bc4)) != 0) {
                    S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
                    S32(RG(0x1bbc, 0x1a84)) = K(0x2b, 0x2e);
                } else {
                    S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
                    S32(RG(0x1bbc, 0x1a84)) = K(0x11, 0x12);
                }
            }
            InitFieldActionRequest_ov002_02157ce0(menu + RG(0xc8 + 0x1c00, 0x1b8c));
            U8(RG(0x1c7a, 0x1b3e)) = 0;
            U8(RG(0x1c7b, 0x1b3f)) = 0;
        }
        return;
        {
        reset:
            S32(RG(0x247c, 0x22ac)) &= ~4;
            S16(RG(0x1c16, 0x1ade)) = 0;
            S16(RG(0x1c18, 0x1ae0)) = 0;
            SetNextTextWindowBGLayer_0205de24((Struct_ov002_0215624c_11*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 0, 3);
            StartMenuMessage_ov002_02161174(menu);
            S32(RG(0x247c, 0x22ac)) &= ~4;
            S32(RG(0x1bc0, 0x1a88)) = 1;
            return;
        }
        return;
    }

    if (step == 1) {
        if (U8(RG(0x1c2e, 0x1af6)) != 0) {
            S32(RG(0x1bb8, 0x1a80)) = K(0x25, 0x28);
            S32(RG(0x1bc0, 0x1a88)) = 0;
            return;
        }
        if (S32(RG(0x1bbc, 0x1a84)) == K(0x24, 0x27)) {
            S32(RG(0x1bb8, 0x1a80)) = S32(RG(0x1bbc, 0x1a84));
            S32(RG(0x1bc0, 0x1a88)) = 2;
            if (U8(RG(0x1cc2, 0x1b86)) != 0) {
                S32(RG(0x1bc0, 0x1a88)) = 3;
            }
            return;
        }
        if (U8(RG(0x1c30, 0x1af8)) != 0) {
            int tickCount = _ZNK9GameState12GetTickCountEv(_ZN9GameState11GetInstanceEv());
            if (tickCount == 0) tickCount = 1;
            if (func_ov002_0216c628((unsigned char*)menu, tickCount) != 0) {
                return;
            }
            switch (U8(RG(0x1c79, 0x1b3d))) {
            case 1:
                SetItemTransferRequestState_ov002_0216bfd4(menu, 6);
                break;
            case 2:
                if (*(int*)(messageWindow + RG(0x9a0, 0x870)) == 3) {
                    if (IsCancelPressed_ov002_02161b48(menu, 0) != 0 || g_touchInput.pressed_ != 0) {
                        SetItemTransferRequestState_ov002_0216bfd4(menu, 3);
                    }
                }
                break;
            case 8:
                if (U8(RG(0x1c78, 0x1b3c)) == 0) {
                    RemoveItemFromHolder_ov002_0215a7b4(menu, S8(RG(0x1c20, 0x1ae8)), S16(RG(0x1c22, 0x1aea)), S16(RG(0x1be8, 0x1ab0)), 0);
                } else {
                    RemoveItemFromHolder_ov002_0215a7b4(menu, 4, S16(RG(0x1c22, 0x1aea)), S16(RG(0x1be8, 0x1ab0)), 0);
                }
                SendItemTransferMessage_ov017_021d0198(3, S8(RG(0x1c20, 0x1ae8)), S8(RG(0x1c21, 0x1ae9)), S16(RG(0x1c22, 0x1aea)));
                SetItemTransferRequestState_ov002_0216bfd4(menu, 9);
                break;
            }
            return;
        }
        if (U8(RG(0x1c7a, 0x1b3e)) != 0) {
            int tickCount = _ZNK9GameState12GetTickCountEv(_ZN9GameState11GetInstanceEv());
            if (tickCount == 0) tickCount = 1;
            int isInputPressed = 0;
            int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
            if (inline_ov002_0216acf0(isConfirmKeyPressed, IsEntryTouchedAgain_0205da38((struct Struct_ov002_02164748*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 0x14)) ||
                IsCancelPressed_ov002_02161b48(menu, 1) != 0 ||
                g_keyManager.TestKeysPressed(0xf0) != 0 || g_touchInput.pressed_ != 0) {
                isInputPressed = 1;
            }
            switch (U8(RG(0x1c7b, 0x1b3f))) {
            case 10:
                if (func_ov002_0216c628((unsigned char*)menu, tickCount) == 0) {
                    func_ov002_0216c28c(menu, 0xc);
                }
                break;
            case 11:
                if (isInputPressed != 0) {
                    U8(RG(0x1c7a, 0x1b3e)) = 0;
                    U8(RG(0x1c7b, 0x1b3f)) = 0;
                    S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
                    S32(RG(0x1bbc, 0x1a84)) = K(0x11, 0x12);
                    U8(RG(0x248a, 0x22ba)) = 0;
                }
                break;
            case 12:
                if (isInputPressed != 0) {
                    U8(RG(0x1c7a, 0x1b3e)) = 0;
                    U8(RG(0x1c7b, 0x1b3f)) = 0;
                    S16(RG(0x1c28, 0x1af0)) = 0x232b;
                    S16(RG(0x1c2a, 0x1af2)) = -1;
                    S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
                    S32(RG(0x1bbc, 0x1a84)) = K(0x11, 0x12);
                    U8(RG(0x248a, 0x22ba)) = 0;
                    S32(RG(0x1bc0, 0x1a88)) = 0;
                }
                break;
            }
            return;
        }
        if (U8(RG(0x2522, 0x2352)) != 0 && *(int*)(messageWindow + RG(0x9a0, 0x870)) != 3) {
            char* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, S8(RG(0x1c21, 0x1ae9)));
            if (partyMemberBase != 0) {
                int position[3];
                _ZN8Vector3iaSERKS_(position, partyMemberBase + 0x44);
                if (position[0] != S32(RG(0x2524, 0x2354)) || position[1] != S32(RG(0x2528, 0x2358)) || position[2] != S32(RG(0x252c, 0x235c)) || U8(RG(0x2523, 0x2353)) != 0) {
                    *(unsigned int*)(partyMemberBase + RG(0x18c, 0x180)) &= ~1;
                    U8(RG(0x2523, 0x2353)) = 1;
                    if (*(int*)(messageWindow + RG(0x9a0, 0x870)) == 2 && S32(RG(0x2530, 0x2360)) >= 1000) {
                        func_020444bc((Struct_ov002_0216acf0*)messageWindow);
                        PlaySoundEffect_0205eaa0((Struct_ov002_02157d40_7*)&gSoundEffectManager_02108760, 1, 0);
                        U8(RG(0x2522, 0x2352)) = 0;
                        U8(RG(0x2523, 0x2353)) = 0;
                        memset(menu + RG(0x124 + 0x2400, 0x2354), 0, 0xc);
                        S32(RG(0x2530, 0x2360)) = 0;
                    }
                    return;
                }
            }
        }
        if (U8(RG(0x1c31, 0x1af9)) != 0) {
            if (!inline_ov002_0216acf0_2(messageWindow)) {
                return;
            }
            func_ov016_0218b5c0(1, -1);
            RequestPartyMemberPanelRedraw_ov017_0218b5f8(-1);
            U8(RG(0x1c31, 0x1af9)) = 0;
            char* textWindow = GetLastOpenedTextWindow_0205d888((Struct_ov002_0216acf0_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)));
            if (textWindow != 0) {
                int windowId = S32(RG(0x1bbc, 0x1a84));
                if (windowId != *(unsigned char*)(textWindow + 0xc4) && windowId != K(0x26, 0x29) && windowId != K(0x10, 0x11) && windowId != K(0x11, 0x12)) {
                    ReturnToMenuWindow_ov002_02156ff0((unsigned char*)menu, windowId);
                }
            }
            S32(RG(0x1bb8, 0x1a80)) = S32(RG(0x1bbc, 0x1a84));
            S32(RG(0x1bc0, 0x1a88)) = 1;
            if (S32(RG(0x1bb8, 0x1a80)) == 5) {
                if (U8(RG(0x2478, 0x22a8)) != 0) {
                    int itemCount = CountItemsInHolder_ov002_02157108(menu, S8(RG(0x1c20, 0x1ae8)));
                    if (itemCount == 0) {
                        S16(RG(0x1c22, 0x1aea)) = -1;
                        S16(RG(0x1be8, 0x1ab0)) = -1;
                        S32(RG(0x1bb8, 0x1a80)) = 4;
                        S32(RG(0x1bc0, 0x1a88)) = 1;
                        SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 4);
                        SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 4, 0);
                        ConfigureMenuCursors_ov002_02161cf0(menu);
                        if (S32(RG(0x247c, 0x22ac)) & 1) {
                            CloseItemInfoPanel_ov023_021dca88(menu + RG(0x50, 0x38));
                        }
                        return;
                    }
                    if (S16(RG(0x1be8, 0x1ab0)) >= itemCount) {
                        S16(RG(0x1be8, 0x1ab0)) = itemCount - 1;
                        SetCursorIndex_0205d7a0(menu + RG(0x2c8 + 0xc00, 0xe20), S16(RG(0x1be8, 0x1ab0)));
                    }
                    memset(*(void**)(menu + RG(0x1bd0, 0x1a98)), 0, RG(0x960, 0x800));
                    BuildItemListWindowText_ov002_0215c988(menu, *(void**)(menu + RG(0x1bd0, 0x1a98)), 0);
                    SetTextWindowText_0205d5d0((Struct_ov002_0215bba8_3*)(menu + RG(0x2c8 + 0xc00, 0xe20)), (unsigned char)S32(RG(0x1bb8, 0x1a80)), (int)(*(void**)(menu + RG(0x1bd0, 0x1a98))), 1 TAE_LAST(0));
                    U8(RG(0x2478, 0x22a8)) = 0;
                }
            } else if (S32(RG(0x1bb8, 0x1a80)) == K(0x11, 0x12)) {
                if (S16(RG(0x1c26, 0x1aee)) == 0x22 || S16(RG(0x1c26, 0x1aee)) == 0x310) {
                    ConfigureMenuCursors_ov002_02161cf0(menu);
                }
            } else if (S32(RG(0x247c, 0x22ac)) & 1) {
                CloseItemInfoPanel_ov023_021dca88(menu + RG(0x50, 0x38));
            }
        }
        if (*(int*)(messageWindow + RG(0x9a0, 0x870)) != 3) {
            return;
        }
        U8(RG(0x2522, 0x2352)) = 0;
        U8(RG(0x2523, 0x2353)) = 0;
        memset(menu + RG(0x124 + 0x2400, 0x2354), 0, 0xc);
        S32(RG(0x2530, 0x2360)) = 0;
        if (U8(RG(0x248a, 0x22ba)) != 0) {
            ReturnToMenuWindow_ov002_02156ff0((unsigned char*)menu, K(0x26, 0x29));
            RebuildMenuWindowText_ov002_0215b9a4(menu, S32(RG(0x1bb8, 0x1a80)) & 0xff, 1);
            S32(RG(0x1bb8, 0x1a80)) = K(0x26, 0x29);
            S16(RG(0x1c28, 0x1af0)) = S16(RG(0x2488, 0x22b8));
            S16(RG(0x2488, 0x22b8)) = -1;
            U8(RG(0x248a, 0x22ba)) = 0;
            S32(RG(0x1bc0, 0x1a88)) = 0;
            if (S16(RG(0x1c28, 0x1af0)) == 0x7532 || S16(RG(0x1c28, 0x1af0)) == 0x7531) {
                LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0x75, 0x75);
                PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);
            }
            return;
        }
        if (S32(RG(0x1bbc, 0x1a84)) == K(0x17, 0x18)) {
            if (S8(RG(0x1caf, 0x1b73)) == 4) {
                U8(RG(0x1cae, 0x1b72)) = 5;
                U8(RG(0x1caf, 0x1b73)) = 0;
            }
            S32(RG(0x1bb8, 0x1a80)) = S32(RG(0x1bbc, 0x1a84));
            S32(RG(0x1bc0, 0x1a88)) = 0;
        } else {
            ResetMessageWindow_02043204(messageWindow);
            func_ov016_0218b5c0(1, -1);
            RequestPartyMemberPanelRedraw_ov017_0218b5f8(-1);
            if (S8(RG(0x1caf, 0x1b73)) == 4) {
                U8(RG(0x1cae, 0x1b72)) = 5;
                U8(RG(0x1caf, 0x1b73)) = 0;
            }
            if (S16(RG(0x1c28, 0x1af0)) == 0x7530) {
                LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0x75, 0x75);
                PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);
            }
            char* textWindow = GetLastOpenedTextWindow_0205d888((Struct_ov002_0216acf0_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)));
            if (U8(RG(0x2521, 0x2351)) != 0) {
                S32(RG(0x1bb8, 0x1a80)) = S32(RG(0x1bbc, 0x1a84));
                SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 4);
                SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 4, 0);
                ConfigureMenuCursors_ov002_02161cf0(menu);
                U8(RG(0x2521, 0x2351)) = 0;
            } else if (textWindow != 0) {
                int windowId = S32(RG(0x1bbc, 0x1a84));
                if (windowId != *(unsigned char*)(textWindow + 0xc4) && windowId != K(0x26, 0x29) && windowId != K(0x10, 0x11) && windowId != K(0x11, 0x12) &&
                    windowId != K(9, 0xa) && windowId != K(0xb, 0xc)) {
                    ReturnToMenuWindow_ov002_02156ff0((unsigned char*)menu, windowId);
                }
            }
            S32(RG(0x1bb8, 0x1a80)) = S32(RG(0x1bbc, 0x1a84));
            S32(RG(0x1bc0, 0x1a88)) = 1;
        }
        if (U8(RG(0x248c, 0x22bc)) != 0) {
            CloseTextWindows_0205d6a0((Struct_ov002_0216acf0_3*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 1);
            S32(RG(0x1bb8, 0x1a80)) = K(0x2b, 0x2e);
            return;
        }
        int currentWindowId = S32(RG(0x1bb8, 0x1a80));
        if (currentWindowId == K(0xb, 0xc)) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, currentWindowId & 0xff, 0);
            SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0xb, 0xc), 0);
            SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0xb, 0xc));
            ConfigureMenuCursors_ov002_02161cf0(menu);
        } else if (currentWindowId == 3) {
            short cursorIndex = S16(RG(0x1be4, 0x1aac));
            ConfigureMenuCursors_ov002_02161cf0(menu);
            S16(RG(0x1be4, 0x1aac)) = cursorIndex;
            RebuildMenuWindowText_ov002_0215b9a4(menu, S32(RG(0x1bb8, 0x1a80)) & 0xff, 0);
        } else if (currentWindowId == K(0x10, 0x11)) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, currentWindowId & 0xff, 0);
            S32(RG(0x247c, 0x22ac)) |= 4;
            SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0x11, 0x12), 1);
            SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0x10, 0x11));
            SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0x10, 0x11), 0);
            S32(RG(0x1bc0, 0x1a88)) = 1;
            ConfigureMenuCursors_ov002_02161cf0(menu);
        } else if (currentWindowId == K(0x15, 0x16)) {
            short cursorIndex = S16(RG(0x1bfe, 0x1ac6));
            ConfigureMenuCursors_ov002_02161cf0(menu);
            S16(RG(0x1bfe, 0x1ac6)) = cursorIndex;
            RebuildMenuWindowText_ov002_0215b9a4(menu, S32(RG(0x1bb8, 0x1a80)) & 0xff, 0);
        } else if (currentWindowId == K(0x11, 0x12)) {
            if (FindTextWindow_0205d81c((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(7, 8)) != 0 || S16(RG(0x1bfc, 0x1ac4)) >= 0) {
                ReturnToMenuWindow_ov002_02156ff0((unsigned char*)menu, K(0x13, 0x14));
                SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0x11, 0x12));
                SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(0x11, 0x12), 0);
                S32(RG(0x1bc0, 0x1a88)) = 1;
                S32(RG(0x1bb8, 0x1a80)) = K(0x11, 0x12);
                if (S16(RG(0x1bfc, 0x1ac4)) >= 0) {
                    S16(RG(0x1bfc, 0x1ac4)) = -1;
                    S16(RG(0x1c26, 0x1aee)) = -1;
                    ConfigureMenuCursors_ov002_02161cf0(menu);
                    RebuildMenuWindowText_ov002_0215b9a4(menu, S32(RG(0x1bb8, 0x1a80)) & 0xff, 0);
                }
            }
            ConfigureMenuCursors_ov002_02161cf0(menu);
        } else if (currentWindowId == K(9, 0xa)) {
            ConfigureMenuCursors_ov002_02161cf0(menu);
            SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(9, 0xa), 0);
            SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), K(9, 0xa));
            S32(RG(0x1bc8, 0x1a90)) = 1;
            S32(RG(0x1bcc, 0x1a94)) = 1;
            RebuildMenuWindowText_ov002_0215b9a4(menu, S32(RG(0x1bb8, 0x1a80)) & 0xff, 0);
        }
        if (S32(RG(0x1bb8, 0x1a80)) == 5) {
            if (U8(RG(0x2478, 0x22a8)) != 0) {
                int itemCount = CountItemsInHolder_ov002_02157108(menu, S8(RG(0x1c20, 0x1ae8)));
                if (itemCount == 0) {
                    S16(RG(0x1c22, 0x1aea)) = -1;
                    S16(RG(0x1be8, 0x1ab0)) = -1;
                    S32(RG(0x1bb8, 0x1a80)) = 4;
                    S32(RG(0x1bc0, 0x1a88)) = 1;
                    SetCursorTextWindow_0205dee8((Struct_ov002_02164748_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 4);
                    SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 4, 0);
                    ConfigureMenuCursors_ov002_02161cf0(menu);
                    if (S32(RG(0x247c, 0x22ac)) & 1) {
                        CloseItemInfoPanel_ov023_021dca88(menu + RG(0x50, 0x38));
                    }
                    return;
                }
                if (S16(RG(0x1be8, 0x1ab0)) >= itemCount) {
                    S16(RG(0x1be8, 0x1ab0)) = itemCount - 1;
                    SetCursorIndex_0205d7a0(menu + RG(0x2c8 + 0xc00, 0xe20), S16(RG(0x1be8, 0x1ab0)));
                }
                memset(*(void**)(menu + RG(0x1bd0, 0x1a98)), 0, RG(0x960, 0x800));
                BuildItemListWindowText_ov002_0215c988(menu, *(void**)(menu + RG(0x1bd0, 0x1a98)), 0);
                SetTextWindowText_0205d5d0((Struct_ov002_0215bba8_3*)(menu + RG(0x2c8 + 0xc00, 0xe20)), (unsigned char)S32(RG(0x1bb8, 0x1a80)), (int)(*(void**)(menu + RG(0x1bd0, 0x1a98))), 1 TAE_LAST(0));
                U8(RG(0x2478, 0x22a8)) = 0;
            }
        } else if (S32(RG(0x1bb8, 0x1a80)) != K(9, 0xa)) {
            if (S32(RG(0x247c, 0x22ac)) & 1) {
                CloseItemInfoPanel_ov023_021dca88(menu + RG(0x50, 0x38));
            }
        }
        return;
    }

    if (step == 3) {
        S32(RG(0x1bb8, 0x1a80)) = S32(RG(0x1bbc, 0x1a84));
        S32(RG(0x1bc0, 0x1a88)) = 0;
    }
}
