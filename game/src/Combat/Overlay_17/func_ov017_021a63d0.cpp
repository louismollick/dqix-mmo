#include <globaldefs.h>

#include "Combat/BattleSkillEligibility.h"
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020daf90 func_020dc998
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);

extern "C" int GetGestureDirection_02039750(void* object);
extern "C" int GetMessageWindow_020421a0();
extern "C" void* func_020daf90(void);
extern "C" int IsQueueEmpty_02046b08(void** queue);

struct Struct_02015a2c_2;
extern "C" int func_02015a2c(struct Struct_02015a2c_2* arg0);

extern "C" int func_020db2d4(void* arg0);

struct Struct_ov017_021a5ad0;
extern "C" void func_ov017_021a5ad0(struct Struct_ov017_021a5ad0* arg0, int arg1, int arg2);
extern "C" void func_ov017_021a5b08(struct Struct_ov017_021a5ad0* arg0, int arg1);

struct Struct_02000c9c_8;
extern "C" unsigned char func_0200fb08(struct Struct_02000c9c_8* arg0);

struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
extern "C" void FillBGUnderTextWindows_0205da88(void*, int, int, int);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);

extern unsigned short data_ov017_021d6a9e[5];

// USA: DrawPutMapAwayButton_ov017_021a63d0
#if defined(jpn)
static const int OFF_41c0 = 0x3fa0;
static const int OFF_41b4 = 0x3f94;
static const int OFF_4080 = 0x3e60;
static const int OFF_36fc = 0x34ec;
static const int OFF_998 = 0x868;
static const int OFF_4094 = 0x3e74;
static const int OFF_41b8 = 0x3f98;
static const int OFF_4090 = 0x3e70;
static const int OFF_41c4 = 0x3fa4;
#else
static const int OFF_41c0 = 0x41c0;
static const int OFF_41b4 = 0x41b4;
static const int OFF_4080 = 0x4080;
static const int OFF_36fc = 0x36fc;
static const int OFF_998 = 0x998;
static const int OFF_4094 = 0x4094;
static const int OFF_41b8 = 0x41b8;
static const int OFF_4090 = 0x4090;
static const int OFF_41c4 = 0x41c4;
#endif

extern "C" ARM void DrawPutMapAwayButton_ov017_021a63d0(unsigned char* gameResources) {
 #if !defined(jpn)
    short iconLeftEdges[5];
 #endif

    if (*(int*)(gameResources + OFF_41c0) == 0) return;
    if (*(int*)(gameResources + OFF_41b4) == 0) return;

    void* wireless = func_0202ae18();
    int gestureDirection = GetGestureDirection_02039750(GameState::GetInstance()->GetProtagonist());
    int messageWindow = GetMessageWindow_020421a0();
    void* zone = GetZone3D_02012fe4();
    void* loadingIndicator = func_020daf90();

    if (GameState::GetInstance()->GetGrottoStruct()->unknown_0[0] == 0) return;

    int isGestureMenuActive = *(int*)(gameResources + OFF_4080);
    if (isGestureMenuActive != 0) return;
    if (gestureDirection != -1) return;

    if (!IsQueueEmpty_02046b08(*(void***)(gameResources + OFF_36fc))) return;
    if (IsLocalWirelessGuest_0202c540(wireless)) return;

    if (IsInGrotto_020117f0(GameState::GetInstance()) != 0) return;
    if (*(int*)((char*)messageWindow + OFF_998) != 0) return;
    if (func_02015a2c((struct Struct_02015a2c_2*)zone)) return;
    if (func_020db2d4(loadingIndicator)) return;

    func_ov017_021a5ad0((struct Struct_ov017_021a5ad0*)(gameResources + OFF_4094), 2, 0x800);

 #if !defined(jpn)
    {
        unsigned short* destination = (unsigned short*)iconLeftEdges;
        unsigned short* source = data_ov017_021d6a9e;
        int remainingCount = 5;
        do {
            unsigned short* destinationEntry = destination++;
            unsigned short copiedEdge = *source++;
            *destinationEntry = copiedEdge;
        } while (--remainingCount);
    }

    unsigned char language = func_0200fb08((struct Struct_02000c9c_8*)GameState::GetInstance());

 #endif

    if (*(int*)(gameResources + OFF_41b8) >= 3) {
        void* windowManager = *(void**)(gameResources + OFF_4090);
        ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)windowManager);
        DrawTextWindows_0205d228((TextWindowManager_0205d228*)windowManager);
        FillBGUnderTextWindows_0205da88(windowManager, 1, 2, 1);
        FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)windowManager);
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)windowManager);

        unsigned char* spriteSet = *(unsigned char**)(gameResources + OFF_41c4);
        int metatiles = *(int*)(spriteSet + 0x40);
        unsigned char* iconMetatile = 0;
        if (metatiles != 0) {
            if (*(unsigned short*)(spriteSet + 0x4e) > 6) {
                iconMetatile = (unsigned char*)metatiles + 0xf0;
            }
        }

        if (iconMetatile) {
#if defined(jpn)
            int iconX = 0xb7000;
#else
            int iconX = (iconLeftEdges[language - 1] + 7) << 12;
#endif
            *(int*)(iconMetatile + 0x14) = iconX;
            *(int*)(iconMetatile + 0x18) = 0xab000;
            iconMetatile[0x22] = 0x7e;
            iconMetatile[0x26] = 0;
            *(int*)(iconMetatile + 0xc) = 0x1000;
            *(int*)(iconMetatile + 0x10) = 0x1000;
            void* drawnSpriteSet = *(void**)(gameResources + OFF_41c4);
            ((OBJSpriteSet*)(drawnSpriteSet))->DrawMetatile((OBJSpriteSet::Metatile*)(iconMetatile));
        }
    }

    func_ov017_021a5b08((struct Struct_ov017_021a5ad0*)(gameResources + OFF_4094), 2);
}
