#include "GameState/GameState.h"
#include <globaldefs.h>
#include <Resource/ResourceNodeInsertion.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void OpenGoldWindow_ov002_0215bf34(char *menuBytes);
extern "C" int GetResources_0200fb8c(int *gameState);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" int func_0206dfb0(int arg0, unsigned char *arg1, int arg2);
extern "C" char *func_0205ec34(void);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenMainMenuWindow_ov002_0215c0f8(void *menu);
extern "C" void LoadPartyColorContrastColors_ov002_02161a8c(int arg0);
extern "C" void QueueBattleRecordsTask_ov017_021c05f4(int gameResources, int isOpenedFromField, int listId, int isSelectPressRequired);
extern "C" void CloseItemInfoPanel_ov023_021dca88(void *panel);
extern "C" void GetZone3D_02012fe4(void);
extern "C" void SaveBMDJEntryVisibility_02017c58(void);
extern "C" char gSoundEffectManager_02108760[];

static inline int inline_ov002_021622ec(char *arg0) {
    return (g_keyManager.TestKeysPressed(0x601) |
            IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(arg0 + RG(0x2c8, 0) + RG(0xc00, 0xe20)), 0x14)) ? 1 : 0;
}

// USA: UpdateMainMenuWindow_ov002_021622ec
extern "C" ARM void UpdateMainMenuWindow_ov002_021622ec(char *arg0) {
    int var0 = *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88));
    if (var0 == 0) {
        *(unsigned char *) (arg0 + 0x1000 + RG(0xc2f, 0xaf7)) = 0;
        *(short *) (arg0 + RG(0x1b00, 0x1a00) + RG(0xe0, 0xa8))          = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (arg0 + RG(0x2c8, 0) + RG(0xc00, 0xe20)), 0, 2);
        OpenGoldWindow_ov002_0215bf34(arg0);
        ConfigureMenuCursors_ov002_02161cf0(arg0);
        OpenMainMenuWindow_ov002_0215c0f8(arg0);
        *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) += 1;
    } else if (var0 == 1) {
        *(unsigned int *) (arg0 + 0x2000 + RG(0x47c, 0x2ac)) |= 4;
        short var1 = *(short *) (arg0 + RG(0x1b00, 0x1a00) + RG(0xe0, 0xa8));
        *(short *) (arg0 + RG(0x1b00, 0x1a00) + RG(0xe0, 0xa8)) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (arg0 + RG(0x2c8, 0) + RG(0xc00, 0xe20)));
        if (var1 != *(short *) (arg0 + RG(0x1b00, 0x1a00) + RG(0xe0, 0xa8))) return;
        if (inline_ov002_021622ec(arg0) || *(unsigned char *) (arg0 + 0x1000 + RG(0xc2f, 0xaf7)) == 1) {
            GameState *var2                              = GameState::GetInstance();
            int var3                                      = GetResources_0200fb8c((int *) var2);
            *(unsigned char *) (arg0 + 0x1000 + RG(0xc2f, 0xaf7)) = 0;
            switch (*(short *) (arg0 + RG(0x1b00, 0x1a00) + RG(0xe0, 0xa8))) {
                case 0:
                    *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = 3;
                    *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                    break;
                case 1:
                    if (*(signed char *) (arg0 + RG(0x1c00, 0x1b00) + RG(0x73, 0x37)) != 1) {
                        *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = 2;
                        *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                    } else {
                        OpenEquipMenu_ov017_021a120c((GameResources*)var3, 3, GetProtagonistObjectIndex_020100a8(var2));
                        *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x2b, 0x2e);
                        *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                        GetZone3D_02012fe4();
                        SaveBMDJEntryVisibility_02017c58();
                    }
                    break;
                case 2:
                    *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80))  = RG(0xe, 0xf);
                    *(short *) (arg0 + RG(0x1b00, 0x1a00) + RG(0xf6, 0xbe)) = 0;
                    *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88))  = 0;
                    break;
                case 3:
                    if (!(*(unsigned int *) (arg0 + 0x2000 + RG(0x47c, 0x2ac)) & 0x20)) return;
                    *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x10, 0x11);
                    *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                    break;
                case 4: {
                    char *var4 = func_0205ec34();
                    if (!func_0206dfb0((int) var4, (unsigned char *) var4 + 0x8c, 0x119a)) return;
                    QueueBattleRecordsTask_ov017_021c05f4(var3, 1, 0, 0);
                    *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x2b, 0x2e);
                    *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                    break;
                }
                case 5:
                    LoadPartyColorContrastColors_ov002_02161a8c(var3);
                    *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x15, 0x16);
                    *(int *) (arg0 + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                    break;
            }
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
        } else if (IsCancelPressed_ov002_02161b48(arg0, 1)) {
            *(unsigned char *) (arg0 + 0x1000 + RG(0xc2f, 0xaf7)) = 0;
            if (*(unsigned int *) (arg0 + 0x2000 + RG(0x47c, 0x2ac)) & 1) {
                CloseItemInfoPanel_ov023_021dca88(arg0 + RG(0x50, 0x38));
            }
            *(int *) (arg0 + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x2b, 0x2e);
        }
    }
}
