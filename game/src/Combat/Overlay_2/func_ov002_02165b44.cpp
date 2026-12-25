#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Matrix.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205dee8;
struct Struct_020a83b0;
struct PartyMember_02048350_2;
struct Struct_ov002_02165b44 {
    char *unknown_0_;
    int unknown_4_;
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 2;
    unsigned int usableContexts_9_2_ : 2;
    unsigned int unknown_9_4_ : 20;
};
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8 *windowManager, int windowId);
extern "C" void ReturnToMenuWindow_ov002_02156ff0(unsigned char *menu, int windowId);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState *gameState);
extern "C" GameObject *GetGameObjectByIndex_0200ff94(GameState *gameState, int index);
extern "C" int func_0206dfb0(int arg0, unsigned char *arg1, int arg2);
extern "C" char *FindTeleportDestinationByListIndex_020a83b0(struct Struct_020a83b0 *destinationList, int listIndex);
extern "C" char *FindActionData_02079e2c(char *actionTables, int actionId);
extern "C" void SpendMP_02048350(struct PartyMember_02048350_2 *member, int mpCost);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void *GetZoneEntry_0200fd0c(GameState *gameState);
extern "C" void VectorizedMemset(void *arg0, int arg1, unsigned int arg2);
extern "C" void *SetZoneEntry_0200fcfc(void *gameState, const void *zoneEntry);
extern "C" void QueueTeleportTask_ov017_021acd30(char *gameResources, unsigned char arg1, unsigned char arg2, unsigned char isCeilingHit);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char *task, int isFullReset);
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2 *queue, struct QueueNode_0201bdac *node);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenTeleportDestinationListWindow_ov002_0215f170(char *menu);
extern "C" void UpdatePageArrowTouch_ov002_02161b98(char *menu);
extern "C" void RemoveItemFromHolder_ov002_0215a7b4(char *menu, int holderIndex, short itemId, int heldItemIndex, int isConsumableOnly);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" char *func_0205ec34(void);
extern "C" char *GetZone3D_02012fe4(void);
extern "C" int *func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(int *wireless);
extern "C" void CloseItemInfoPanel_ov023_021dca88(char *panel);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void QueueShipPositionPacket_ov017_021d1a18(int shipZoneId, int shipFeatureId, int isShipAtSea, int arg3);
extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateTeleportDestinationListWindow_ov002_02165b44
extern "C" ARM void UpdateTeleportDestinationListWindow_ov002_02165b44(char *menu) {
#if defined(jpn)
    int var0 = *(int *) (menu + 0x1a88);
    if (var0 == 0) {
        *(short *) (menu + 0x1ac4) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0xe20), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenTeleportDestinationListWindow_ov002_0215f170(menu);
        *(int *) (menu + 0x1a88) += 1;
    } else if (var0 == 1) {
        *(unsigned int *) (menu + 0x22ac) |= 4;
        UpdatePageArrowTouch_ov002_02161b98(menu);
        *(short *) (menu + 0x1ac4) = GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xe20));
        int var1                            = g_keyManager.TestKeysPressed(0x601);
        int var2 = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xe20), 0x14);
        if ((var1 | var2) ? 1 : 0) {
            GameState *var3 = GameState::GetInstance();
            int var4        = *(signed char *) (menu + 0x1ae8);
            if (var4 == 4) var4 = GetOwnPartyLeaderObjectIndex_020100b0(var3);
            GameObject *var5 = GetGameObjectByIndex_0200ff94(var3, var4);
            if (var5 == NULL) return;
            *(unsigned char *) (menu + 0xed8) = *(int *) (menu + 0x1a80);
            *(unsigned int *) (menu + 0x22ac) &= ~4;
            if (**(int **) ((char *) var5 + 0x130) & 1) {
                *(short *) (menu + 0x1af0) = -1;
                *(short *) (menu + 0x1af2) = -1;
                *(int *) (menu + 0x1a80)  = 0x12;
                return;
            }
            *(int *) (menu + 0x1a88) = 0;
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            int var6    = (int) func_0205ec34();
            char *var7 = GetZone3D_02012fe4();
            int var8    = 0;
            if (!func_0206dfb0(var6, (unsigned char *) ((char *) var6 + 0x8c), 0x113a)) {
                char *var9 = *(char **) (var7 + 8);
                if (var9 != NULL) var8 = (unsigned int) (*(unsigned char *) (var9 + 0xe) << 30) >> 30;
            }
            *(short *) (menu + 0x1af0) = 0x232d;
            if (var8 == 2) {
                char *var10 = FindTeleportDestinationByListIndex_020a83b0(*(struct Struct_020a83b0 **) (menu + 0x22a4),
                                                    *(short *) (menu + 0x1ac4));
                if (var10 != NULL) {
                    int *var11                          = func_0202ae18();
                    *(short *) (menu + 0x1af2) = -1;
                    *(int *) (menu + 0x1a80)  = 0x29;
                    *(int *) (menu + 0x1a84)  = 0x2e;
                    if (*(short *) (menu + 0x1aea) == 0x5603) {
                        *(short *) (menu + 0x1af0)          = 0x7972;
                        *(short *) (menu + 0x1af2)          = -1;
                        *(short *) (menu + 0x22b8)          = -1;
                        *(unsigned char *) (menu + 0x22ba) = 0;
                        if (*(unsigned int *) (menu + 0x22ac) & 1) CloseItemInfoPanel_ov023_021dca88(menu + 0x38);
                        RemoveItemFromHolder_ov002_0215a7b4(menu, *(signed char *) (menu + 0x1ae8), *(short *) (menu + 0x1aea),
                                            *(short *) (menu + 0x1ab0), 0);
                    } else {
                        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 0x64, 0);
                        char *var12 = FindActionData_02079e2c((char*)GetActionTables_020797dc(), 0xca);
                        SpendMP_02048350(
                            (struct PartyMember_02048350_2 *) GetGameObjectByIndex_0200ff94(var3, *(signed char *) (menu + 0x1ae8)),
                            ((struct Struct_ov002_02165b44 *) var12)->mpCost_8_0_);
                        if (IsLocalWirelessOn_0202b7d8(var11)) QueuePartyMemberStatusPacket_ov017_021c9e00(*(signed char *) (menu + 0x1ae8), 0, 0, 1);
                    }
                    unsigned char *var13 = (unsigned char *) GetZoneEntry_0200fd0c(var3);
                    VectorizedMemset(var13, 0, 0x70);
                    var13[4]                       = 1;
                    var13[8]                       = 1;
                    var13[9]                       = 1;
                    *(signed char *) (var13 + 0xb) = -1;
                    *(int *) (var13 + 0x20)        = -1;
                    *(int *) (var13 + 0x24)        = -1;
                    *(int *) (var13 + 0x28)        = -1;
                    *(int *) (var13 + 0x2c)        = -1;
                    *(short *) (var13 + 0x1e)      = -1;
                    var13[0xc]                     = 0;
                    *(short *) (var13 + 0x6c)      = -1;
                    var13[2]                       = 0;
                    var13[4]                       = 0;
                    var13[5]                       = 1;
                    *(unsigned short *) var13      = *(unsigned short *) (var10 + 8);
                    *(Vector3i *) (var13 + 0x10)   = *(Vector3i *) (var10 + 0xc);
                    *(short *) (var13 + 0x1c)      = *(short *) (var10 + 0xa);
                    var13[7]                       = 1;
                    var13[0x63]                    = 0;
                    SetZoneEntry_0200fcfc(var3, var13);
                    if (IsNotLocalWirelessGuest_0202c508(var11) && func_0206dfb0(var6, (unsigned char *) ((char *) var6 + 0x8c), 0x2b)) {
                        *(unsigned short *) (var7 + 0x27c6) = *(unsigned short *) (var10 + 0x1a);
                        *(unsigned short *) (var7 + 0x27c4) = *(unsigned short *) (var10 + 0x1c);
                        Vector3i *var14                               = (Vector3i *) (var7 + 0x27b4);
                        Vector3i var15                                  = *var14;
                        var15.x                                         = *(int *) (var10 + 0x20);
                        var15.z                                         = *(int *) (var10 + 0x24);
                        *var14                                        = var15;
                        QueueShipPositionPacket_ov017_021d1a18(*(short *) (var10 + 0x1a), *(short *) (var10 + 0x1c), 0, 0);
                    }
                    char *var16 = (char *) GetGameResources();
                    QueueTeleportTask_ov017_021acd30(var16, 0, 0, 0);
                    struct Queue_0201bdac_2 *var17;
                    unsigned char *var18 = *(unsigned char **) (var16 + 0x34fc);
                    var17                  = *(struct Queue_0201bdac_2 **) (var16 + 0x34ec);
                    ResetZoneLoadTask_ov017_0219e310(var18, 0);
                    AppendToQueue_020469b4(var17, (struct QueueNode_0201bdac *) var18);
                    return;
                }
                var8 = 0;
            } else if (var8 == 1) {
                *(short *) (menu + 0x1af2) = -1;
                *(int *) (menu + 0x1a80)  = 0x29;
                *(int *) (menu + 0x1a84)  = 0x2e;
                if (*(short *) (menu + 0x1aea) == 0x5603) {
                    *(short *) (menu + 0x1af0)          = 0x7972;
                    *(short *) (menu + 0x1af2)          = -1;
                    *(short *) (menu + 0x22b8)          = -1;
                    *(unsigned char *) (menu + 0x22ba) = 0;
                    if (*(unsigned int *) (menu + 0x22ac) & 1) CloseItemInfoPanel_ov023_021dca88(menu + 0x38);
                } else {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 0x64, 0);
                }
                QueueTeleportTask_ov017_021acd30((char *) GetGameResources(), 0, 0, 1);
                return;
            }
            if (var8 == 0) {
                if (*(short *) (menu + 0x1aea) == 0x5603) {
                    *(short *) (menu + 0x1ac4)          = -1;
                    *(short *) (menu + 0x1af0)          = 0x7936;
                    *(short *) (menu + 0x1af2)          = -1;
                    *(short *) (menu + 0x22b8)          = 0x7919;
                    *(unsigned char *) (menu + 0x22ba) = 1;
                    *(int *) (menu + 0x1a80)           = 0x29;
                    *(int *) (menu + 0x1a84)           = 5;
                } else {
                    *(short *) (menu + 0x22b8)          = 0x2338;
                    *(unsigned char *) (menu + 0x22ba) = 1;
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 0x64, 0);
                    *(int *) (menu + 0x1a80) = 0x29;
                    *(int *) (menu + 0x1a84) = 0x12;
                }
            }
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + 0x1ac4) = -1;
            if (*(short *) (menu + 0x1aea) == 0x5603) {
                *(short *) (menu + 0x1aea) = -1;
                ReturnToMenuWindow_ov002_02156ff0((unsigned char *) menu, 5);
            } else {
                *(short *) (menu + 0x1aee) = -1;
                ReturnToMenuWindow_ov002_02156ff0((unsigned char *) menu, 0x14);
                *(int *) (menu + 0x1a80) = 0x12;
                SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) (menu + 0xe20), 0x12);
                SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x12, 0);
                ConfigureMenuCursors_ov002_02161cf0(menu);
                RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1a80) & 0xff, 0);
                *(int *) (menu + 0x1a88) = 1;
            }
        }
    }
#else
    int step = *(int *) (menu + 0x1000 + 0xbc0);
    if (step == 0) {
        *(short *) (menu + 0x1b00 + 0xfc) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0x2c8 + 0xc00), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenTeleportDestinationListWindow_ov002_0215f170(menu);
        *(int *) (menu + 0x1000 + 0xbc0) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x2000 + 0x47c) |= 4;
        UpdatePageArrowTouch_ov002_02161b98(menu);
        *(short *) (menu + 0x1b00 + 0xfc) = GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0x2c8 + 0xc00));
        int isConfirmKeyPressed                            = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0x2c8 + 0xc00), 0x14);
        if ((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) {
            GameState *gameState = GameState::GetInstance();
            int memberIndex        = *(signed char *) (menu + 0x1c00 + 0x20);
            if (memberIndex == 4) memberIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
            GameObject *member = GetGameObjectByIndex_0200ff94(gameState, memberIndex);
            if (member == NULL) return;
            *(unsigned char *) (menu + 0xf80) = *(int *) (menu + 0x1000 + 0xbb8);
            *(unsigned int *) (menu + 0x2000 + 0x47c) &= ~4;
            if (**(int **) ((char *) member + 0x130) & 1) {
                *(short *) (menu + 0x1c00 + 0x28) = -1;
                *(short *) (menu + 0x1c00 + 0x2a) = -1;
                *(int *) (menu + 0x1000 + 0xbb8)  = 0x11;
                return;
            }
            *(int *) (menu + 0x1000 + 0xbc0) = 0;
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            int flagManager    = (int) func_0205ec34();
            char *zone = GetZone3D_02012fe4();
            int teleportKind    = 0;
            if (!func_0206dfb0(flagManager, (unsigned char *) ((char *) flagManager + 0x8c), 0x113a)) {
                char *currentMap = *(char **) (zone + 8);
                if (currentMap != NULL) teleportKind = (unsigned int) (*(unsigned char *) (currentMap + 0xe) << 30) >> 30;
            }
            *(short *) (menu + 0x1c00 + 0x28) = 0x232d;
            if (teleportKind == 2) {
                char *destination = FindTeleportDestinationByListIndex_020a83b0(*(struct Struct_020a83b0 **) (menu + 0x2000 + 0x474),
                                                    *(short *) (menu + 0x1b00 + 0xfc));
                if (destination != NULL) {
                    int *wireless                          = func_0202ae18();
                    *(short *) (menu + 0x1c00 + 0x2a) = -1;
                    *(int *) (menu + 0x1000 + 0xbb8)  = 0x26;
                    *(int *) (menu + 0x1000 + 0xbbc)  = 0x2b;
                    if (*(short *) (menu + 0x1c00 + 0x22) == 0x5603) {
                        *(short *) (menu + 0x1c00 + 0x28)          = 0x7972;
                        *(short *) (menu + 0x1c00 + 0x2a)          = -1;
                        *(short *) (menu + 0x2400 + 0x88)          = -1;
                        *(unsigned char *) (menu + 0x2000 + 0x48a) = 0;
                        if (*(unsigned int *) (menu + 0x2000 + 0x47c) & 1) CloseItemInfoPanel_ov023_021dca88(menu + 0x50);
                        RemoveItemFromHolder_ov002_0215a7b4(menu, *(signed char *) (menu + 0x1c00 + 0x20), *(short *) (menu + 0x1c00 + 0x22),
                                            *(short *) (menu + 0x1b00 + 0xe8), 0);
                    } else {
                        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 0x64, 0);
                        char *actionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), 0xca);
                        SpendMP_02048350(
                            (struct PartyMember_02048350_2 *) GetGameObjectByIndex_0200ff94(gameState, *(signed char *) (menu + 0x1c00 + 0x20)),
                            ((struct Struct_ov002_02165b44 *) actionData)->mpCost_8_0_);
                        if (IsLocalWirelessOn_0202b7d8(wireless)) QueuePartyMemberStatusPacket_ov017_021c9e00(*(signed char *) (menu + 0x1c00 + 0x20), 0, 0, 1);
                    }
                    unsigned char *zoneEntry = (unsigned char *) GetZoneEntry_0200fd0c(gameState);
                    VectorizedMemset(zoneEntry, 0, 0x70);
                    zoneEntry[4]                       = 1;
                    zoneEntry[8]                       = 1;
                    zoneEntry[9]                       = 1;
                    *(signed char *) (zoneEntry + 0xb) = -1;
                    *(int *) (zoneEntry + 0x20)        = -1;
                    *(int *) (zoneEntry + 0x24)        = -1;
                    *(int *) (zoneEntry + 0x28)        = -1;
                    *(int *) (zoneEntry + 0x2c)        = -1;
                    *(short *) (zoneEntry + 0x1e)      = -1;
                    zoneEntry[0xc]                     = 0;
                    *(short *) (zoneEntry + 0x6c)      = -1;
                    zoneEntry[2]                       = 0;
                    zoneEntry[4]                       = 0;
                    zoneEntry[5]                       = 1;
                    *(unsigned short *) zoneEntry      = *(unsigned short *) (destination + 8);
                    *(Vector3i *) (zoneEntry + 0x10)   = *(Vector3i *) (destination + 0xc);
                    *(short *) (zoneEntry + 0x1c)      = *(short *) (destination + 0xa);
                    zoneEntry[7]                       = 1;
                    zoneEntry[0x63]                    = 0;
                    SetZoneEntry_0200fcfc(gameState, zoneEntry);
                    if (IsNotLocalWirelessGuest_0202c508(wireless) && func_0206dfb0(flagManager, (unsigned char *) ((char *) flagManager + 0x8c), 0x2b)) {
                        *(unsigned short *) (zone + 0x2700 + 0x86) = *(unsigned short *) (destination + 0x1a);
                        *(unsigned short *) (zone + 0x2700 + 0x84) = *(unsigned short *) (destination + 0x1c);
                        Vector3i *shipPosition                               = (Vector3i *) (zone + 0x374 + 0x2400);
                        Vector3i newShipPosition                                  = *shipPosition;
                        newShipPosition.x                                         = *(int *) (destination + 0x20);
                        newShipPosition.z                                         = *(int *) (destination + 0x24);
                        *shipPosition                                        = newShipPosition;
                        QueueShipPositionPacket_ov017_021d1a18(*(short *) (destination + 0x1a), *(short *) (destination + 0x1c), 0, 0);
                    }
                    char *gameResources = (char *) GetGameResources();
                    QueueTeleportTask_ov017_021acd30(gameResources, 0, 0, 0);
                    struct Queue_0201bdac_2 *queue;
                    unsigned char *zoneLoadTask = *(unsigned char **) (gameResources + 0x3000 + 0x70c);
                    queue                  = *(struct Queue_0201bdac_2 **) (gameResources + 0x3000 + 0x6fc);
                    ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
                    AppendToQueue_020469b4(queue, (struct QueueNode_0201bdac *) zoneLoadTask);
                    return;
                }
                teleportKind = 0;
            } else if (teleportKind == 1) {
                *(short *) (menu + 0x1c00 + 0x2a) = -1;
                *(int *) (menu + 0x1000 + 0xbb8)  = 0x26;
                *(int *) (menu + 0x1000 + 0xbbc)  = 0x2b;
                if (*(short *) (menu + 0x1c00 + 0x22) == 0x5603) {
                    *(short *) (menu + 0x1c00 + 0x28)          = 0x7972;
                    *(short *) (menu + 0x1c00 + 0x2a)          = -1;
                    *(short *) (menu + 0x2400 + 0x88)          = -1;
                    *(unsigned char *) (menu + 0x2000 + 0x48a) = 0;
                    if (*(unsigned int *) (menu + 0x2000 + 0x47c) & 1) CloseItemInfoPanel_ov023_021dca88(menu + 0x50);
                } else {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 0x64, 0);
                }
                QueueTeleportTask_ov017_021acd30((char *) GetGameResources(), 0, 0, 1);
                return;
            }
            if (teleportKind == 0) {
                if (*(short *) (menu + 0x1c00 + 0x22) == 0x5603) {
                    *(short *) (menu + 0x1b00 + 0xfc)          = -1;
                    *(short *) (menu + 0x1c00 + 0x28)          = 0x7936;
                    *(short *) (menu + 0x1c00 + 0x2a)          = -1;
                    *(short *) (menu + 0x2400 + 0x88)          = 0x7919;
                    *(unsigned char *) (menu + 0x2000 + 0x48a) = 1;
                    *(int *) (menu + 0x1000 + 0xbb8)           = 0x26;
                    *(int *) (menu + 0x1000 + 0xbbc)           = 5;
                } else {
                    *(short *) (menu + 0x2400 + 0x88)          = 0x2338;
                    *(unsigned char *) (menu + 0x2000 + 0x48a) = 1;
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 0x64, 0);
                    *(int *) (menu + 0x1000 + 0xbb8) = 0x26;
                    *(int *) (menu + 0x1000 + 0xbbc) = 0x11;
                }
            }
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + 0x1b00 + 0xfc) = -1;
            if (*(short *) (menu + 0x1c00 + 0x22) == 0x5603) {
                *(short *) (menu + 0x1c00 + 0x22) = -1;
                ReturnToMenuWindow_ov002_02156ff0((unsigned char *) menu, 5);
            } else {
                *(short *) (menu + 0x1c00 + 0x26) = -1;
                ReturnToMenuWindow_ov002_02156ff0((unsigned char *) menu, 0x13);
                *(int *) (menu + 0x1000 + 0xbb8) = 0x11;
                SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) (menu + 0x2c8 + 0xc00), 0x11);
                SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 0x11, 0);
                ConfigureMenuCursors_ov002_02161cf0(menu);
                RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + 0xbb8) & 0xff, 0);
                *(int *) (menu + 0x1000 + 0xbc0) = 1;
            }
        }
    }
#endif
}
