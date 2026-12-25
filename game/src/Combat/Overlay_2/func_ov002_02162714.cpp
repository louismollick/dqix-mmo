#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct SoundEffectManager_02108760;
struct TimedMessageQueue_020d7aa0_2;

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int GetResources_0200fb8c(int *gameState);
extern "C" void *func_02053c6c(unsigned char *arg0);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int CountItemsInHolder_ov002_02157108(void *menu, int holder);
extern "C" TimedMessageQueue_020d7aa0_2 *GetTimedMessageQueue_020d7a50();
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2 *queue);
extern "C" void OpenTreasureMapMenu_020d7978(char *arg0);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenItemCategoryWindow_ov002_0215c474(char *arg0);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(char *menu);

extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateItemCategoryWindow_ov002_02162714
extern "C" ARM void UpdateItemCategoryWindow_ov002_02162714(char *menu) {
    int step = *(int *) (menu + RG(0x1bc0, 0x1a88));
    if (step == 0) {
        *(short *) (menu + RG(0x1be4, 0x1aac)) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + RG(0xec8, 0xe20)), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenItemCategoryWindow_ov002_0215c474(menu);
        (*(int *) (menu + RG(0x1bc0, 0x1a88)))++;
    } else if (step == 1) {
        *(int *) (menu + RG(0x247c, 0x22ac)) |= 4;
        short previousCursorIndex = *(short *) (menu + RG(0x1be4, 0x1aac));
        *(short *) (menu + RG(0x1be4, 0x1aac)) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + RG(0xec8, 0xe20)));
        if (previousCursorIndex != *(short *) (menu + RG(0x1be4, 0x1aac))) {
            return;
        }
        int isConfirmKeyPressed  = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain  = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + RG(0xec8, 0xe20)), 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0;
        if (isConfirmed) {
            int flags = *(int *) (menu + RG(0x247c, 0x22ac));
            if (flags & 2) return;
            if (!(flags & 0x10)) return;
            GameState *gameState = GameState::GetInstance();
            GetResources_0200fb8c((int *) gameState);
            GameObject *protagonist = gameState->GetProtagonist();
            if (protagonist != 0) {
                *(short *) ((char *) func_02053c6c((unsigned char *) protagonist) + RG(0x95a, 0x8c2)) = *(short *) (menu + RG(0x1be4, 0x1aac));
            }
            switch (*(short *) (menu + RG(0x1be4, 0x1aac))) {
                case 0:
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + RG(0x1bb8, 0x1a80)) = 4;
                    *(int *) (menu + RG(0x1bc0, 0x1a88)) = 0;
                    break;
                case 1:
                    *(unsigned char *) (menu + RG(0xf80, 0xed8)) = *(int *) (menu + RG(0x1bb8, 0x1a80));
                    *(int *) (menu + RG(0x247c, 0x22ac)) &= ~4;
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                    *(signed char *) (menu + RG(0x1c20, 0x1ae8)) = 5;
                    *(int *) (menu + RG(0x1bb8, 0x1a80))         = RG(10, 0xb);
                    *(int *) (menu + RG(0x1bc0, 0x1a88))         = 0;
                    if (CountItemsInHolder_ov002_02157108(menu, *(signed char *) (menu + RG(0x1c20, 0x1ae8))) != 0) {
                        return;
                    }
                    ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
                    *(short *) (menu + RG(0x1c28, 0x1af0)) = 0x2395;
                    *(short *) (menu + RG(0x1c2a, 0x1af2)) = -1;
                    *(int *) (menu + RG(0x1bb8, 0x1a80))   = RG(0x26, 0x29);
                    *(int *) (menu + RG(0x1bbc, 0x1a84))   = 3;
                    break;
                case 2:
                    OpenTreasureMapMenu_020d7978(menu);
                    *(int *) (menu + RG(0x1bb8, 0x1a80)) = RG(0x2b, 0x2e);
                    *(int *) (menu + RG(0x1bc0, 0x1a88)) = 0;
                    break;
            }
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + RG(0x1be4, 0x1aac)) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        }
    }
}
