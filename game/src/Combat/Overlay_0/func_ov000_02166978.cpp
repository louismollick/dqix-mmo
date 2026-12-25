#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#if defined(jpn)
enum { Enum_ov000_02166978_22289 = 0x5901, Enum_ov000_02166978_14176 = 0x371c, Enum_ov000_02166978_21076 = 0x5310, Enum_ov000_02166978_22008 = 0x57e8 };
#else
enum { Enum_ov000_02166978_22289 = 0x5711, Enum_ov000_02166978_14176 = 0x3760, Enum_ov000_02166978_21076 = 0x5254, Enum_ov000_02166978_22008 = 0x55f8 };
#endif
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Graphics.h"
#include "Resource/GameResources.h"

extern "C" void UpdateLidSleep_02012de8(void);
extern "C" void InitBattleUI_ov000_021723a8(void* battleUI, void* allocator);
extern "C" void func_ov000_02172128(void* arg0, void* arg1);
extern "C" int LoadBattleUI_ov000_021729ac(void* battleUI);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);

// USA: LoadBattleSceneUI_ov000_02166978
extern "C" ARM void LoadBattleSceneUI_ov000_02166978(unsigned char* battleScene) {
    char* gameResources = (char*)GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    *(signed char*)(battleScene + Enum_ov000_02166978_22289) = 0;
    for (;;) {
        signed char step = *(signed char*)(battleScene + Enum_ov000_02166978_22289);
        if (step == 0) {
            FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
            ClearLoadedFontSets_02094b40(fontLoader);
            RequestFontLoad_02094b34(fontLoader, 0x65, 500, 0, 0);
            *(signed char*)(battleScene + Enum_ov000_02166978_22289) = 1;
        } else if (step == 1) {
            if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
                *(signed char*)(battleScene + Enum_ov000_02166978_22289) = -1;
                break;
            }
        }
        backgroundLoader->RemoveAllLocks();
        UpdateLidSleep_02012de8();
    }
    InitBattleUI_ov000_021723a8(battleScene + Enum_ov000_02166978_14176, gameResources + 0x128);
    func_ov000_02172128(battleScene + Enum_ov000_02166978_14176, battleScene + 0x1c);
    *(unsigned char**)(battleScene + Enum_ov000_02166978_21076) = battleScene + 0x30;
    while (LoadBattleUI_ov000_021729ac(battleScene + Enum_ov000_02166978_14176) == 0) {
        backgroundLoader->RemoveAllLocks();
        UpdateLidSleep_02012de8();
    }
    DISPCNT = (DISPCNT & ~0x1f00) | 0x1100;
    *(int*)(battleScene + Enum_ov000_02166978_22008) = 1;
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x20);
}
