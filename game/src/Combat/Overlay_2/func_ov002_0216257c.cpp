#include "GameState/GameState.h"
#include <globaldefs.h>
#include <Resource/ResourceNodeInsertion.h>
#include "Input/Input.h"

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
extern "C" int GetResources_0200fb8c(int *gameState);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenEquipMemberListWindow_ov002_0215c2c8(void *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" void GetZone3D_02012fe4(void);
extern "C" void SaveBMDJEntryVisibility_02017c58(void);
extern "C" char gSoundEffectManager_02108760[];

static inline int inline_ov002_0216257c(char *arg0, int arg1) {
    return *(int *) (arg0 + arg1 * 4 + 0x1000 + RG(0xc54, 0xb18));
}
static inline int inline_ov002_0216257c_2(int arg0) {
    return (arg0 >= 0 && arg0 <= 3) ? 1 : 0;
}

// USA: UpdateEquipMemberListWindow_ov002_0216257c
extern "C" ARM void UpdateEquipMemberListWindow_ov002_0216257c(char *menu) {
    int step = *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88));
    if (step == 0) {
        *(short *) (menu + RG(0x1b00, 0x1a00) + RG(0xe2, 0xaa))        = 0;
        *(signed char *) (menu + 0x1000 + RG(0xc20, 0xae8)) = inline_ov002_0216257c(menu, *(short *) (menu + RG(0x1b00, 0x1a00) + RG(0xe2, 0xaa)));
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + RG(0x2c8, 0) + RG(0xc00, 0xe20)), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenEquipMemberListWindow_ov002_0215c2c8(menu);
        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) |= 4;
        *(short *) (menu + RG(0x1b00, 0x1a00) + RG(0xe2, 0xaa)) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + RG(0x2c8, 0) + RG(0xc00, 0xe20)));
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + RG(0x2c8, 0) + RG(0xc00, 0xe20)), 0x14);
        if ((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) {
            *(signed char *) (menu + 0x1000 + RG(0xc20, 0xae8)) =
                *(signed char *) (menu + *(short *) (menu + RG(0x1b00, 0x1a00) + RG(0xe2, 0xaa)) + RG(0x1c00, 0x1b00) + RG(0x6e, 0x32));
            int memberIndex = *(signed char *) (menu + RG(0x1c00, 0x1a00) + RG(0x20, 0xe8));
            if (!inline_ov002_0216257c_2(memberIndex)) return;
            *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            OpenEquipMenu_ov017_021a120c((GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance()), 3, memberIndex);
            *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x2b, 0x2e);
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) = 0;
            GetZone3D_02012fe4();
            SaveBMDJEntryVisibility_02017c58();
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + RG(0x1b00, 0x1a00) + RG(0xe2, 0xaa)) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        }
    }
}
